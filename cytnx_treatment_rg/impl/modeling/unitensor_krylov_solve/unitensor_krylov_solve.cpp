#include "impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include <cmath>
#include <cstring>
#include <limits>
#include <vector>
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"

namespace cytnx {
namespace modeling {
namespace {

double dot_f64(const double* a, const double* b, std::uint64_t n) {
  double s = 0.0;
  for (std::uint64_t i = 0; i < n; ++i) s += a[i] * b[i];
  return s;
}

double norm_f64(const double* a, std::uint64_t n) {
  return std::sqrt(dot_f64(a, a, n));
}

void axpy_f64(double* y, double a, const double* x, std::uint64_t n) {
  for (std::uint64_t i = 0; i < n; ++i) y[i] += a * x[i];
}

void scale_f64(double* y, double a, std::uint64_t n) {
  for (std::uint64_t i = 0; i < n; ++i) y[i] *= a;
}

// Symmetric tridiagonal QL (Golub/Van Loan style) for eigenvalues only.
// d[0..m-1] diagonal; e[0..m-2] off-diagonal. Overwrites d with eigvals.
void tridiag_ql_eigvals(std::vector<double>& d, std::vector<double>& e, int m) {
  if (m <= 0) return;
  e.resize(static_cast<std::size_t>(m));
  e[static_cast<std::size_t>(m - 1)] = 0.0;
  for (int l = 0; l < m; ++l) {
    int iter = 0;
    for (;;) {
      int m_idx = l;
      for (; m_idx < m - 1; ++m_idx) {
        const double dd = std::fabs(d[static_cast<std::size_t>(m_idx)]) +
                          std::fabs(d[static_cast<std::size_t>(m_idx + 1)]);
        if (std::fabs(e[static_cast<std::size_t>(m_idx)]) + dd == dd) break;
      }
      if (m_idx == l) break;
      if (++iter > 64) break;
      double g =
          (d[static_cast<std::size_t>(l + 1)] - d[static_cast<std::size_t>(l)]) /
          (2.0 * e[static_cast<std::size_t>(l)]);
      double r = std::sqrt(g * g + 1.0);
      g = d[static_cast<std::size_t>(m_idx)] - d[static_cast<std::size_t>(l)] +
          e[static_cast<std::size_t>(l)] / (g + (g >= 0.0 ? r : -r));
      double s = 1.0;
      double c = 1.0;
      double p = 0.0;
      for (int i = m_idx - 1; i >= l; --i) {
        const double f = s * e[static_cast<std::size_t>(i)];
        const double b = c * e[static_cast<std::size_t>(i)];
        r = std::sqrt(f * f + g * g);
        e[static_cast<std::size_t>(i + 1)] = r;
        if (r == 0.0) {
          d[static_cast<std::size_t>(i + 1)] -= p;
          e[static_cast<std::size_t>(m_idx)] = 0.0;
          break;
        }
        s = f / r;
        c = g / r;
        g = d[static_cast<std::size_t>(i + 1)] - p;
        r = (d[static_cast<std::size_t>(i)] - g) * s + 2.0 * c * b;
        p = s * r;
        d[static_cast<std::size_t>(i + 1)] = g + p;
        g = c * r - b;
      }
      if (r == 0.0 && m_idx > l) continue;
      d[static_cast<std::size_t>(l)] -= p;
      e[static_cast<std::size_t>(l)] = g;
      e[static_cast<std::size_t>(m_idx)] = 0.0;
    }
  }
}

double tridiag_min_eig(const std::vector<double>& alpha,
                       const std::vector<double>& beta, int m) {
  std::vector<double> d(alpha.begin(), alpha.begin() + m);
  std::vector<double> e(static_cast<std::size_t>(m), 0.0);
  for (int i = 0; i < m - 1; ++i) e[static_cast<std::size_t>(i)] = beta[static_cast<std::size_t>(i)];
  tridiag_ql_eigvals(d, e, m);
  double emin = d[0];
  for (int i = 1; i < m; ++i) {
    if (d[static_cast<std::size_t>(i)] < emin) emin = d[static_cast<std::size_t>(i)];
  }
  return emin;
}

// Inverse iteration on T for eigenvector nearest target (small m).
void tridiag_eigvec_near(const std::vector<double>& alpha,
                         const std::vector<double>& beta, int m, double target,
                         std::vector<double>& y) {
  y.assign(static_cast<std::size_t>(m), 0.0);
  y[0] = 1.0;
  for (int it = 0; it < 8; ++it) {
    std::vector<double> A(static_cast<std::size_t>(m * m), 0.0);
    std::vector<double> rhs = y;
    for (int i = 0; i < m; ++i) {
      A[static_cast<std::size_t>(i * m + i)] =
          alpha[static_cast<std::size_t>(i)] - target;
      if (i + 1 < m) {
        A[static_cast<std::size_t>(i * m + i + 1)] = beta[static_cast<std::size_t>(i)];
        A[static_cast<std::size_t>((i + 1) * m + i)] = beta[static_cast<std::size_t>(i)];
      }
    }
    for (int k = 0; k < m; ++k) {
      int piv = k;
      double best = std::fabs(A[static_cast<std::size_t>(k * m + k)]);
      for (int r = k + 1; r < m; ++r) {
        const double v = std::fabs(A[static_cast<std::size_t>(r * m + k)]);
        if (v > best) {
          best = v;
          piv = r;
        }
      }
      if (best < 1e-30) {
        A[static_cast<std::size_t>(k * m + k)] = 1e-30;
      } else if (piv != k) {
        for (int c = k; c < m; ++c)
          std::swap(A[static_cast<std::size_t>(k * m + c)],
                    A[static_cast<std::size_t>(piv * m + c)]);
        std::swap(rhs[static_cast<std::size_t>(k)],
                  rhs[static_cast<std::size_t>(piv)]);
      }
      for (int r = k + 1; r < m; ++r) {
        const double f = A[static_cast<std::size_t>(r * m + k)] /
                         A[static_cast<std::size_t>(k * m + k)];
        for (int c = k; c < m; ++c)
          A[static_cast<std::size_t>(r * m + c)] -=
              f * A[static_cast<std::size_t>(k * m + c)];
        rhs[static_cast<std::size_t>(r)] -= f * rhs[static_cast<std::size_t>(k)];
      }
    }
    for (int i = m - 1; i >= 0; --i) {
      double s = rhs[static_cast<std::size_t>(i)];
      for (int c = i + 1; c < m; ++c)
        s -= A[static_cast<std::size_t>(i * m + c)] *
             y[static_cast<std::size_t>(c)];
      y[static_cast<std::size_t>(i)] =
          s / A[static_cast<std::size_t>(i * m + i)];
    }
    const double yn = norm_f64(y.data(), static_cast<std::uint64_t>(m));
    if (yn > 0.0) scale_f64(y.data(), 1.0 / yn, static_cast<std::uint64_t>(m));
  }
}

// Real symmetric exp(H * tau) = U * diag(exp(lambda * tau)) * U^T.
// Same step as baseline ExpM on a real symmetric Krylov matrix.
void sym_expm_tau(const std::vector<double>& h, int m, double tau,
                  std::vector<double>& bout) {
  bout.assign(static_cast<std::size_t>(m * m), 0.0);
  if (m <= 0) return;
  std::vector<double> a = h;
  std::vector<double> u(static_cast<std::size_t>(m * m), 0.0);
  for (int i = 0; i < m; ++i) u[static_cast<std::size_t>(i * m + i)] = 1.0;
  for (int sweep = 0; sweep < 64; ++sweep) {
    double off = 0.0;
    for (int p = 0; p < m; ++p) {
      for (int q = p + 1; q < m; ++q) {
        const double apq = a[static_cast<std::size_t>(p * m + q)];
        off += apq * apq;
        if (apq == 0.0) continue;
        const double app = a[static_cast<std::size_t>(p * m + p)];
        const double aqq = a[static_cast<std::size_t>(q * m + q)];
        const double tau_j = (aqq - app) / (2.0 * apq);
        const double t = (tau_j >= 0.0 ? 1.0 : -1.0) /
                         (std::fabs(tau_j) + std::sqrt(1.0 + tau_j * tau_j));
        const double c = 1.0 / std::sqrt(1.0 + t * t);
        const double s = t * c;
        a[static_cast<std::size_t>(p * m + p)] = app - t * apq;
        a[static_cast<std::size_t>(q * m + q)] = aqq + t * apq;
        a[static_cast<std::size_t>(p * m + q)] = 0.0;
        a[static_cast<std::size_t>(q * m + p)] = 0.0;
        for (int r = 0; r < m; ++r) {
          if (r == p || r == q) continue;
          const double arp = a[static_cast<std::size_t>(r * m + p)];
          const double arq = a[static_cast<std::size_t>(r * m + q)];
          const double np = c * arp - s * arq;
          const double nq = s * arp + c * arq;
          a[static_cast<std::size_t>(r * m + p)] = np;
          a[static_cast<std::size_t>(p * m + r)] = np;
          a[static_cast<std::size_t>(r * m + q)] = nq;
          a[static_cast<std::size_t>(q * m + r)] = nq;
        }
        for (int r = 0; r < m; ++r) {
          const double urp = u[static_cast<std::size_t>(r * m + p)];
          const double urq = u[static_cast<std::size_t>(r * m + q)];
          u[static_cast<std::size_t>(r * m + p)] = c * urp - s * urq;
          u[static_cast<std::size_t>(r * m + q)] = s * urp + c * urq;
        }
      }
    }
    if (off == 0.0) break;
  }
  for (int i = 0; i < m; ++i) {
    const double el = std::exp(a[static_cast<std::size_t>(i * m + i)] * tau);
    for (int r = 0; r < m; ++r) {
      for (int c = 0; c < m; ++c) {
        bout[static_cast<std::size_t>(r * m + c)] +=
            u[static_cast<std::size_t>(r * m + i)] * el *
            u[static_cast<std::size_t>(c * m + i)];
      }
    }
  }
}

bool tridiag_ground_stev(const std::vector<double>& alpha,
                          const std::vector<double>& beta, int m, bool want,
                          double* energy, std::vector<double>* y) {
  if (m < 1 || energy == nullptr) return false;
  std::vector<double> diag(alpha.begin(), alpha.begin() + m);
  std::vector<double> sub(m == 1 ? 1 : static_cast<std::size_t>(m - 1), 0.0);
  if (m > 1) {
    for (int i = 0; i < m - 1; ++i) {
      sub[static_cast<std::size_t>(i)] = beta[static_cast<std::size_t>(i)];
    }
  } else {
    sub[0] = 0.0;
  }
  std::vector<double> z(want ? static_cast<std::size_t>(m) * static_cast<std::size_t>(m) : 1, 0.0);
  const ssot::ErrorCode rc = conn_modeling_backend::stev_tridiag_f64(
      diag.data(), sub.data(), static_cast<std::size_t>(m), z.data(), want);
  if (rc != ssot::ErrorCode::Ok) return false;
  *energy = diag[0];
  if (want && y != nullptr) y->assign(z.begin(), z.begin() + m);
  return true;
}

}  // namespace

LanczosGndResult lanczos_gnd_f64(const KrylovHop& hop, const double* tin,
                                 std::uint64_t tin_nbytes, double cvg_crit,
                                 std::uint64_t maxiter, bool is_v) {
  LanczosGndResult out{};
  out.code = ssot::ErrorCode::Invalid;
  out.E0 = 0.0;
  out.psi = ssot::DenseBufferView{};

  if (hop.matvec == nullptr || tin == nullptr) return out;
  if (hop.dtype != ssot::Dtype::Float64) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  if (hop.nx == 0 || cvg_crit <= 0.0 || maxiter < 2) return out;
  if (tin_nbytes < hop.nx * sizeof(double)) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }

  const std::uint64_t n = hop.nx;
  const std::uint64_t xbytes = n * sizeof(double);

  std::vector<double> psi0(n), psi1(n), new_psi(n);
  std::memcpy(psi1.data(), tin, static_cast<std::size_t>(xbytes));
  double nrm = norm_f64(psi1.data(), n);
  if (!(nrm > 0.0)) return out;
  scale_f64(psi1.data(), 1.0 / nrm, n);

  std::vector<std::vector<double>> krylov;
  if (is_v) krylov.push_back(psi1);

  std::vector<double> alpha_vec;
  std::vector<double> beta_vec;

  // First matvec
  LinOpMatvecResult mv = hop.matvec(hop.ctx, psi1.data(), xbytes);
  if (mv.code != ssot::ErrorCode::Ok || mv.y.buffer.data == nullptr) {
    out.code = mv.code != ssot::ErrorCode::Ok ? mv.code : ssot::ErrorCode::Internal;
    return out;
  }
  const double* yptr = static_cast<const double*>(mv.y.buffer.data);
  std::memcpy(new_psi.data(), yptr, static_cast<std::size_t>(xbytes));
  // keep matvec buffer alive across copy
  (void)mv.keep_alive;

  double alpha = dot_f64(psi1.data(), new_psi.data(), n);
  alpha_vec.push_back(alpha);
  axpy_f64(new_psi.data(), -alpha, psi1.data(), n);
  double beta = norm_f64(new_psi.data(), n);

  double E = alpha;
  double E_prev = E + 10.0 * cvg_crit + 1.0;
  bool cvg = false;

  if (beta <= 1e-15 * (std::fabs(alpha) + 1.0)) {
    cvg = true;
  } else {
    beta_vec.push_back(beta);
    psi0 = psi1;
    scale_f64(new_psi.data(), 1.0 / beta, n);
    psi1 = new_psi;
    if (is_v) krylov.push_back(psi1);
  }

  const std::uint64_t dim_cap = n < maxiter ? n : maxiter;
  for (std::uint64_t i = 1; !cvg && i < maxiter; ++i) {
    mv = hop.matvec(hop.ctx, psi1.data(), xbytes);
    if (mv.code != ssot::ErrorCode::Ok || mv.y.buffer.data == nullptr) {
      out.code = mv.code != ssot::ErrorCode::Ok ? mv.code : ssot::ErrorCode::Internal;
      return out;
    }
    yptr = static_cast<const double*>(mv.y.buffer.data);
    std::memcpy(new_psi.data(), yptr, static_cast<std::size_t>(xbytes));
    (void)mv.keep_alive;

    // new = A q_i - beta_{i-1} q_{i-1}
    axpy_f64(new_psi.data(), -beta, psi0.data(), n);
    alpha = dot_f64(psi1.data(), new_psi.data(), n);
    alpha_vec.push_back(alpha);
    axpy_f64(new_psi.data(), -alpha, psi1.data(), n);
    beta = norm_f64(new_psi.data(), n);

    const int m = static_cast<int>(alpha_vec.size());
    E_prev = E;
    if (!tridiag_ground_stev(alpha_vec, beta_vec, m, false, &E, nullptr)) {
      out.code = ssot::ErrorCode::Internal;
      return out;
    }

    if (i + 1 >= dim_cap) {
      cvg = true;
      break;
    }
    if (beta <= 1e-15 * (std::fabs(alpha) + std::fabs(E) + 1.0)) {
      cvg = true;
      break;
    }
    if (std::fabs(E - E_prev) < cvg_crit) {
      cvg = true;
      break;
    }

    beta_vec.push_back(beta);
    psi0 = psi1;
    scale_f64(new_psi.data(), 1.0 / beta, n);
    psi1 = new_psi;
    if (is_v) krylov.push_back(psi1);
  }

  if (!cvg) {
    // Still return best Ritz estimate after Maxiter (baseline warns).
    const int m = static_cast<int>(alpha_vec.size());
    if (!tridiag_ground_stev(alpha_vec, beta_vec, m, false, &E, nullptr)) {
      out.code = ssot::ErrorCode::Internal;
      return out;
    }
  } else if (alpha_vec.size() >= 1) {
    const int m = static_cast<int>(alpha_vec.size());
    if (!tridiag_ground_stev(alpha_vec, beta_vec, m, false, &E, nullptr)) {
      out.code = ssot::ErrorCode::Internal;
      return out;
    }
  }

  out.E0 = E;
  out.code = ssot::ErrorCode::Ok;

  if (is_v) {
    const int m = static_cast<int>(alpha_vec.size());
    std::vector<double> y;
    if (!tridiag_ground_stev(alpha_vec, beta_vec, m, true, &E, &y)) {
      out.code = ssot::ErrorCode::Internal;
      return out;
    }
    ssot::ArenaLease lease{};
    out.code = conn_modeling_planner::allocate_owned(xbytes, true, &lease, &out.keep_alive);
    if (out.code != ssot::ErrorCode::Ok) return out;
    auto* outp = static_cast<double*>(lease.data);
    const int kmax = static_cast<int>(krylov.size()) < m ? static_cast<int>(krylov.size()) : m;
    for (int j = 0; j < kmax; ++j) {
      for (std::uint64_t t = 0; t < n; ++t) {
        outp[static_cast<std::size_t>(t)] += y[static_cast<std::size_t>(j)] * krylov[static_cast<std::size_t>(j)][static_cast<std::size_t>(t)];
      }
    }
    const double pn = norm_f64(outp, n);
    if (pn > 0.0) scale_f64(outp, 1.0 / pn, n);
    out.psi.dtype = ssot::Dtype::Float64;
    out.psi.layout = ssot::contiguous_rank2(n, 1);
    out.psi.buffer = ssot::BufferHandle{lease.id, lease.data, xbytes};
  }

  return out;
}

KrylovVecResult lanczos_exp_f64(const KrylovHop& hop, const double* tin,
                                std::uint64_t tin_nbytes, double tau,
                                double cvg_crit, std::uint64_t maxiter) {
  KrylovVecResult out{};
  out.code = ssot::ErrorCode::Invalid;
  if (hop.matvec == nullptr || tin == nullptr) return out;
  if (hop.dtype != ssot::Dtype::Float64) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  if (hop.nx == 0 || cvg_crit <= 0.0 || maxiter < 2) return out;
  const std::uint64_t n = hop.nx;
  const std::uint64_t xbytes = n * sizeof(double);
  if (tin_nbytes < xbytes) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }

  std::vector<double> tin_orig(tin, tin + n);
  std::vector<double> v = tin_orig;
  const double nrm = norm_f64(v.data(), n);
  if (!(nrm > 0.0)) return out;
  scale_f64(v.data(), 1.0 / nrm, n);

  const std::uint64_t imp = maxiter < n ? maxiter : n;
  std::vector<double> hp(static_cast<std::size_t>(imp * imp), 0.0);
  std::vector<double> vk;
  vk.reserve(static_cast<std::size_t>(imp * n));
  std::vector<double> w(n, 0.0);
  std::vector<double> wp(n, 0.0);
  std::vector<double> v_old(n, 0.0);

  auto take = [&](const LinOpMatvecResult& mv, std::vector<double>& dst) -> bool {
    if (mv.code != ssot::ErrorCode::Ok || mv.y.buffer.data == nullptr) {
      out.code = mv.code != ssot::ErrorCode::Ok ? mv.code : ssot::ErrorCode::Internal;
      return false;
    }
    std::memcpy(dst.data(), mv.y.buffer.data, static_cast<std::size_t>(xbytes));
    return true;
  };

  LinOpMatvecResult mv = hop.matvec(hop.ctx, v.data(), xbytes);
  if (!take(mv, wp)) return out;
  double alpha = dot_f64(v.data(), wp.data(), n);
  hp[0] = alpha;
  w = wp;
  axpy_f64(w.data(), -alpha, v.data(), n);
  double beta_prev = 0.0;
  double brk_scale = std::max(std::fabs(alpha), 1.0);
  vk.insert(vk.end(), v.begin(), v.end());

  bool have_b = false;
  std::vector<double> bmat;
  int kcols = 1;

  for (std::uint64_t i = 1; i < imp; ++i) {
    const double beta = norm_f64(w.data(), n);
    const double local = std::fabs(alpha) + std::fabs(beta) + std::fabs(beta_prev);
    brk_scale = std::max(brk_scale, std::max(local, 1.0));
    const double breakdown = 100.0 * std::numeric_limits<double>::epsilon() * brk_scale *
                             std::sqrt(static_cast<double>(i));
    if (!(beta > breakdown)) break;
    v_old = v;
    v = w;
    scale_f64(v.data(), 1.0 / beta, n);
    vk.insert(vk.end(), v.begin(), v.end());
    hp[static_cast<std::size_t>(i * imp + (i - 1))] = beta;
    hp[static_cast<std::size_t>((i - 1) * imp + i)] = beta;
    mv = hop.matvec(hop.ctx, v.data(), xbytes);
    if (!take(mv, wp)) return out;
    alpha = dot_f64(v.data(), wp.data(), n);
    hp[static_cast<std::size_t>(i * imp + i)] = alpha;
    w = wp;
    axpy_f64(w.data(), -alpha, v.data(), n);
    axpy_f64(w.data(), -beta, v_old.data(), n);
    beta_prev = beta;

    kcols = static_cast<int>(i + 1);
    std::vector<double> sub(static_cast<std::size_t>(kcols * kcols), 0.0);
    for (int r = 0; r < kcols; ++r) {
      for (int c = 0; c < kcols; ++c) {
        sub[static_cast<std::size_t>(r * kcols + c)] =
            hp[static_cast<std::size_t>(r * imp + c)];
      }
    }
    sym_expm_tau(sub, kcols, tau, bmat);
    have_b = true;
    const double error = std::fabs(bmat[static_cast<std::size_t>((kcols - 1) * kcols)]);
    if (error < cvg_crit) break;
    if (i + 1 == imp) break;
  }

  if (!have_b) {
    kcols = static_cast<int>(vk.size() / n);
    std::vector<double> sub(static_cast<std::size_t>(kcols * kcols), 0.0);
    for (int r = 0; r < kcols; ++r) {
      for (int c = 0; c < kcols; ++c) {
        sub[static_cast<std::size_t>(r * kcols + c)] =
            hp[static_cast<std::size_t>(r * imp + c)];
      }
    }
    sym_expm_tau(sub, kcols, tau, bmat);
  }

  std::vector<double> vt_tin(static_cast<std::size_t>(kcols), 0.0);
  for (int b = 0; b < kcols; ++b) {
    for (std::uint64_t t = 0; t < n; ++t) {
      vt_tin[static_cast<std::size_t>(b)] +=
          vk[static_cast<std::size_t>(b * n + t)] * tin_orig[t];
    }
  }
  std::vector<double> bvt(static_cast<std::size_t>(kcols), 0.0);
  for (int a = 0; a < kcols; ++a) {
    for (int b = 0; b < kcols; ++b) {
      bvt[static_cast<std::size_t>(a)] +=
          bmat[static_cast<std::size_t>(a * kcols + b)] * vt_tin[static_cast<std::size_t>(b)];
    }
  }
  ssot::ArenaLease lease{};
  out.code = conn_modeling_planner::allocate_owned(xbytes, true, &lease, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  auto* outp = static_cast<double*>(lease.data);
  for (std::uint64_t i = 0; i < n; ++i) {
    for (int a = 0; a < kcols; ++a) {
      outp[static_cast<std::size_t>(i)] +=
          vk[static_cast<std::size_t>(a * n + i)] * bvt[static_cast<std::size_t>(a)];
    }
  }
  out.code = ssot::ErrorCode::Ok;
  out.y.dtype = ssot::Dtype::Float64;
  out.y.layout = ssot::contiguous_rank2(n, 1);
  out.y.buffer = ssot::BufferHandle{lease.id, lease.data, xbytes};
  return out;
}

ssot::ErrorCode arnoldi_exchange_f64(const KrylovHop& hop, const double* v_in,
                                     std::uint64_t nbytes, double* v_out) {
  if (hop.matvec == nullptr || v_in == nullptr || v_out == nullptr) {
    return ssot::ErrorCode::Invalid;
  }
  if (hop.dtype != ssot::Dtype::Float64) return ssot::ErrorCode::Dtype;
  if (hop.nx == 0 || nbytes < hop.nx * sizeof(double)) {
    return ssot::ErrorCode::Extent;
  }
  const std::uint64_t xbytes = hop.nx * sizeof(double);
  std::vector<double> operand(static_cast<std::size_t>(hop.nx), 0.0);
  std::memcpy(operand.data(), v_in, static_cast<std::size_t>(xbytes));
  const LinOpMatvecResult mv = hop.matvec(hop.ctx, operand.data(), xbytes);
  if (mv.code != ssot::ErrorCode::Ok || mv.y.buffer.data == nullptr) {
    return mv.code != ssot::ErrorCode::Ok ? mv.code : ssot::ErrorCode::Internal;
  }
  std::memcpy(v_out, mv.y.buffer.data, static_cast<std::size_t>(xbytes));
  return ssot::ErrorCode::Ok;
}

}  // namespace modeling
}  // namespace cytnx
