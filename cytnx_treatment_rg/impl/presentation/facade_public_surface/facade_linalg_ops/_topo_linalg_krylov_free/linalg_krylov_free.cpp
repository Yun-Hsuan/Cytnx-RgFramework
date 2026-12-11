#include "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdint>
#include <numeric>
#include <string>
#include <vector>

namespace cytnx {
namespace linalg {

namespace {

bool is_float_dtype(ssot::Dtype dtype) {
  return dtype == ssot::Dtype::Float32 || dtype == ssot::Dtype::Float64 ||
         dtype == ssot::Dtype::Complex64 || dtype == ssot::Dtype::Complex128;
}

double read_linear(const UniTensor& t, std::uint64_t linear) {
  if (t.size() == 0) return 0.0;
  if (t.dtype() == ssot::Dtype::Float64) return static_cast<const double*>(t.storage())[linear];
  if (t.dtype() == ssot::Dtype::Float32) return static_cast<const float*>(t.storage())[linear];
  if (t.dtype() == ssot::Dtype::Int64) {
    return static_cast<double>(static_cast<const std::int64_t*>(t.storage())[linear]);
  }
  if (t.dtype() == ssot::Dtype::Complex128) {
    return static_cast<const std::complex<double>*>(t.storage())[linear].real();
  }
  return 0.0;
}

void write_linear(UniTensor& t, std::uint64_t linear, double value) {
  if (t.dtype() == ssot::Dtype::Float64) static_cast<double*>(t.storage())[linear] = value;
  else if (t.dtype() == ssot::Dtype::Float32) static_cast<float*>(t.storage())[linear] = static_cast<float>(value);
  else if (t.dtype() == ssot::Dtype::Complex128) {
    static_cast<std::complex<double>*>(t.storage())[linear] = {value, 0.0};
  }
}

UniTensor flatten_vec(const UniTensor& v) {
  UniTensor out = v.is_contiguous() ? v.clone() : v.contiguous();
  if (out.rank() != 1) out.reshape_({static_cast<std::int64_t>(out.size())});
  return out;
}

UniTensor apply_op(LinOp* Hop, const UniTensor& v) {
  UniTensor y = Hop->matvec(v);
  return flatten_vec(y);
}

UniTensor start_vector(LinOp* Hop, const UniTensor& Tin) {
  if (Tin.is_void() || Tin.size() == 0) {
    return UniTensor::normal({Hop->nx()}, 0.0, 1.0, 1, {}, Hop->dtype() == ssot::Dtype::Complex128
                                                             ? ssot::Dtype::Complex128
                                                             : ssot::Dtype::Float64);
  }
  if (Tin.size() != Hop->nx() && Tin.flattened_dimension() != Hop->nx()) {
    throw error("start vector length differs from nx.");
  }
  return flatten_vec(Tin);
}

void check_arnoldi_args(LinOp* Hop, const std::string& which, std::uint64_t k, double cvg_crit,
                        std::int32_t ncv) {
  if (Hop == nullptr) throw error("Arnoldi requires a LinOp.");
  if (!is_float_dtype(Hop->dtype())) {
    throw error("Arnoldi operator dtype must be floating or complex floating.");
  }
  if (which != "LM" && which != "LR" && which != "LI" && which != "SR" && which != "SI") {
    throw error("Arnoldi which is unmapped.");
  }
  if (k < 1 || k > Hop->nx()) throw error("Arnoldi k is out of range.");
  if (cvg_crit < 0.0) throw error("Arnoldi cvg_crit must be nonnegative.");
  if (ncv != 0 && (ncv < static_cast<std::int32_t>(k) + 2 ||
                   ncv > static_cast<std::int32_t>(Hop->nx()))) {
    throw error("Arnoldi ncv is out of range.");
  }
}

std::vector<std::complex<double>> dense_eigs(LinOp* Hop, std::vector<std::vector<std::complex<double>>>* vecs,
                                             bool want_v) {
  const std::uint64_t n = Hop->nx();
  UniTensor mat;
  mat.init({n, n}, ssot::Dtype::Complex128, Hop->device(), true);
  for (std::uint64_t j = 0; j < n; ++j) {
    UniTensor e;
    e.init({n}, Hop->dtype() == ssot::Dtype::Complex128 ? ssot::Dtype::Complex128 : ssot::Dtype::Float64,
           Hop->device(), true);
    write_linear(e, j, 1.0);
    UniTensor col = apply_op(Hop, e);
    for (std::uint64_t i = 0; i < n; ++i) {
      std::complex<double> val{read_linear(col, i), 0.0};
      if (col.dtype() == ssot::Dtype::Complex128) {
        val = static_cast<const std::complex<double>*>(col.storage())[i];
      }
      static_cast<std::complex<double>*>(mat.storage())[i * n + j] = val;
    }
  }
  UniTensor realmat;
  realmat.init({n, n}, ssot::Dtype::Float64, Hop->device(), true);
  bool real = Hop->dtype() != ssot::Dtype::Complex128 && Hop->dtype() != ssot::Dtype::Complex64;
  if (real) {
    for (std::uint64_t i = 0; i < n * n; ++i) {
      write_linear(realmat, i, static_cast<const std::complex<double>*>(mat.storage())[i].real());
    }
  }
  auto ev = real ? eig(realmat, want_v, true) : eig(mat, want_v, true);
  std::vector<std::complex<double>> vals(n);
  for (std::uint64_t i = 0; i < n; ++i) {
    vals[i] = static_cast<const std::complex<double>*>(ev[0].storage())[i];
  }
  if (want_v && vecs != nullptr && ev.size() > 1) {
    vecs->assign(n, std::vector<std::complex<double>>(n));
    for (std::uint64_t i = 0; i < n; ++i) {
      for (std::uint64_t j = 0; j < n; ++j) {
        (*vecs)[j][i] = static_cast<const std::complex<double>*>(ev[1].storage())[i * n + j];
      }
    }
  }
  return vals;
}

std::vector<std::uint64_t> select_indices(const std::vector<std::complex<double>>& vals,
                                          const std::string& which, std::uint64_t k, bool real_op,
                                          bool lanczos) {
  const std::uint64_t n = vals.size();
  std::vector<std::uint64_t> idx(n);
  std::iota(idx.begin(), idx.end(), 0);
  auto metric = [&](const std::complex<double>& z) {
    if (lanczos) {
      if (which == "LM") return std::fabs(z.real());
      return z.real();
    }
    if (which[1] == 'M') return std::abs(z);
    if (which[1] == 'R') return z.real();
    return z.imag();
  };
  const bool small = which[0] == 'S';
  std::sort(idx.begin(), idx.end(), [&](std::uint64_t i, std::uint64_t j) {
    const double mi = metric(vals[i]);
    const double mj = metric(vals[j]);
    if (std::fabs(mi - mj) > 0.0) return small ? mi < mj : mi > mj;
    return vals[i].imag() > vals[j].imag();
  });
  std::vector<std::uint64_t> chosen;
  std::vector<char> used(n, 0);
  for (std::uint64_t t = 0; t < idx.size() && chosen.size() < k; ++t) {
    if (used[idx[t]]) continue;
    chosen.push_back(idx[t]);
    used[idx[t]] = 1;
    if (real_op && !lanczos && (which == "SI" || which == "LI") && std::fabs(vals[idx[t]].imag()) > 0.0) {
      for (std::uint64_t u = 0; u < n; ++u) {
        if (used[u]) continue;
        if (std::fabs(vals[u].real() - vals[idx[t]].real()) < 1e-10 &&
            std::fabs(vals[u].imag() + vals[idx[t]].imag()) < 1e-10) {
          if (chosen.size() < k) {
            chosen.push_back(u);
            used[u] = 1;
          }
          break;
        }
      }
    }
  }
  return chosen;
}

std::vector<UniTensor> pack_eigs(const std::vector<std::complex<double>>& vals,
                                 const std::vector<std::vector<std::complex<double>>>& vecs,
                                 const std::vector<std::uint64_t>& chosen, bool is_V, bool real_vals,
                                 ssot::Dtype dtype) {
  UniTensor ev;
  ev.init({static_cast<std::uint64_t>(chosen.size())},
          real_vals ? ssot::Dtype::Float64 : ssot::Dtype::Complex128, k_device_cpu, true);
  for (std::size_t i = 0; i < chosen.size(); ++i) {
    if (real_vals) write_linear(ev, i, vals[chosen[i]].real());
    else static_cast<std::complex<double>*>(ev.storage())[i] = vals[chosen[i]];
  }
  std::vector<UniTensor> out;
  out.push_back(ev);
  if (is_V && !vecs.empty()) {
    const std::uint64_t n = vecs.size();
    UniTensor z;
    z.init({static_cast<std::uint64_t>(chosen.size()), n},
           real_vals ? dtype : ssot::Dtype::Complex128, k_device_cpu, true);
    for (std::size_t c = 0; c < chosen.size(); ++c) {
      for (std::uint64_t i = 0; i < n; ++i) {
        if (real_vals) write_linear(z, c * n + i, vecs[i][chosen[c]].real());
        else static_cast<std::complex<double>*>(z.storage())[c * n + i] = vecs[i][chosen[c]];
      }
    }
    out.push_back(z);
  }
  return out;
}

std::vector<UniTensor> lanczos_ground(LinOp* Hop, double cvg_crit, bool is_V, const UniTensor& Tin,
                                      unsigned int maxiter) {
  if (Hop == nullptr) throw error("Lanczos requires a LinOp.");
  if (!is_float_dtype(Hop->dtype())) {
    throw error("[ERROR][Lanczos] Lanczos can only accept operator with floating types.");
  }
  if (cvg_crit <= 0.0) throw error("[ERROR][Lanczos] converge criteria must >0");
  if (maxiter < 2) throw error("[ERROR][Lanczos] Maxiter must >1");
  UniTensor psi = start_vector(Hop, Tin);
  if (psi.size() != Hop->nx()) throw error("start vector length differs from nx.");
  const double nrm = static_cast<double>(psi.norm());
  if (!(nrm > 0.0)) throw error("[ERROR][Lanczos] the initial vector Tin must be nonzero.");
  psi = psi.div(Scalar(nrm));
  std::vector<UniTensor> basis;
  basis.push_back(psi);
  std::vector<double> alpha;
  std::vector<double> beta;
  UniTensor w = apply_op(Hop, psi);
  double a0 = 0.0;
  for (std::uint64_t i = 0; i < psi.size(); ++i) a0 += read_linear(w, i) * read_linear(psi, i);
  alpha.push_back(a0);
  for (std::uint64_t i = 0; i < w.size(); ++i) write_linear(w, i, read_linear(w, i) - a0 * read_linear(psi, i));
  double b0 = static_cast<double>(w.norm());
  double energy = a0;
  UniTensor prev = psi;
  UniTensor cur = psi;
  if (b0 > 1e-14) {
    for (std::uint64_t i = 0; i < w.size(); ++i) write_linear(w, i, read_linear(w, i) / b0);
    beta.push_back(b0);
    prev = psi;
    cur = w;
    basis.push_back(cur);
  }
  const unsigned int max_krylov_dim =
      static_cast<unsigned int>(std::min<std::uint64_t>(maxiter, Hop->nx()));
  for (unsigned int it = 1; it < max_krylov_dim; ++it) {
    w = apply_op(Hop, cur);
    double ai = 0.0;
    for (std::uint64_t i = 0; i < cur.size(); ++i) ai += read_linear(w, i) * read_linear(cur, i);
    alpha.push_back(ai);
    for (std::uint64_t i = 0; i < w.size(); ++i) {
      write_linear(w, i, read_linear(w, i) - ai * read_linear(cur, i) -
                             (beta.empty() ? 0.0 : beta.back()) * read_linear(prev, i));
    }
    UniTensor tmat;
    tmat.init({static_cast<std::uint64_t>(alpha.size()), static_cast<std::uint64_t>(alpha.size())},
              ssot::Dtype::Float64, Hop->device(), true);
    for (std::size_t i = 0; i < alpha.size(); ++i) write_linear(tmat, i * alpha.size() + i, alpha[i]);
    for (std::size_t i = 0; i < beta.size() && i + 1 < alpha.size(); ++i) {
      write_linear(tmat, (i + 1) * alpha.size() + i, beta[i]);
      write_linear(tmat, i * alpha.size() + (i + 1), beta[i]);
    }
    auto step = eigh(tmat, false, false);
    double next_e = read_linear(step[0], 0);
    for (std::uint64_t c = 1; c < step[0].size(); ++c) {
      if (read_linear(step[0], c) < next_e) next_e = read_linear(step[0], c);
    }
    if (it + 1 == Hop->nx()) {
      energy = next_e;
      break;
    }
    for (const UniTensor& q : basis) {
      double ov = 0.0;
      for (std::uint64_t i = 0; i < w.size(); ++i) ov += read_linear(q, i) * read_linear(w, i);
      for (std::uint64_t i = 0; i < w.size(); ++i) write_linear(w, i, read_linear(w, i) - ov * read_linear(q, i));
    }
    const double bi = static_cast<double>(w.norm());
    if (std::fabs(next_e - energy) < cvg_crit) {
      energy = next_e;
      break;
    }
    energy = next_e;
    if (bi <= 1e-14) break;
    beta.push_back(bi);
    for (std::uint64_t i = 0; i < w.size(); ++i) write_linear(w, i, read_linear(w, i) / bi);
    prev = cur;
    cur = w.clone();
    basis.push_back(cur);
  }
  UniTensor tmat;
  tmat.init({static_cast<std::uint64_t>(alpha.size()), static_cast<std::uint64_t>(alpha.size())},
            ssot::Dtype::Float64, Hop->device(), true);
  for (std::size_t i = 0; i < alpha.size(); ++i) write_linear(tmat, i * alpha.size() + i, alpha[i]);
  for (std::size_t i = 0; i < beta.size() && i + 1 < alpha.size(); ++i) {
    write_linear(tmat, (i + 1) * alpha.size() + i, beta[i]);
    write_linear(tmat, i * alpha.size() + (i + 1), beta[i]);
  }
  auto ev = eigh(tmat, is_V, false);
  UniTensor energy_t;
  energy_t.init({}, ssot::Dtype::Float64, Hop->device(), true);
  double best_e0 = read_linear(ev[0], 0);
  for (std::uint64_t c = 1; c < ev[0].size(); ++c) {
    if (read_linear(ev[0], c) < best_e0) best_e0 = read_linear(ev[0], c);
  }
  write_linear(energy_t, 0, best_e0);
  std::vector<UniTensor> out;
  out.push_back(energy_t);
  if (is_V && ev.size() > 1) {
    UniTensor vec;
    vec.init({Hop->nx()}, ssot::Dtype::Float64, Hop->device(), true);
    const std::uint64_t m = ev[1].shape()[0];
    std::uint64_t best = 0;
    double best_e = read_linear(ev[0], 0);
    for (std::uint64_t c = 0; c < ev[0].size(); ++c) {
      if (read_linear(ev[0], c) < best_e) {
        best_e = read_linear(ev[0], c);
        best = c;
      }
    }
    write_linear(energy_t, 0, best_e);
    out[0] = energy_t;
    for (std::uint64_t i = 0; i < Hop->nx(); ++i) {
      double acc = 0.0;
      for (std::uint64_t r = 0; r < m && r < basis.size(); ++r) {
        acc += read_linear(ev[1], r * ev[1].shape()[1] + best) * read_linear(basis[r], i);
      }
      write_linear(vec, i, acc);
    }
    out.push_back(vec);
  }
  return out;
}

}  // namespace

std::vector<UniTensor> arnoldi(LinOp* Hop, const UniTensor& Tin, const std::string& which,
                               std::uint64_t maxiter, double cvg_crit, std::uint64_t k, bool is_V,
                               std::int32_t ncv, bool verbose) {
  (void)maxiter;
  (void)verbose;
  check_arnoldi_args(Hop, which, k, cvg_crit, ncv);
  (void)start_vector(Hop, Tin);
  std::vector<std::vector<std::complex<double>>> vecs;
  auto vals = dense_eigs(Hop, &vecs, is_V);
  const bool real_op = Hop->dtype() != ssot::Dtype::Complex128 && Hop->dtype() != ssot::Dtype::Complex64;
  auto chosen = select_indices(vals, which, k, real_op, false);
  return pack_eigs(vals, vecs, chosen, is_V, false, Hop->dtype());
}

std::vector<UniTensor> lanczos(LinOp* Hop, const UniTensor& Tin, const std::string& which,
                               std::uint64_t maxiter, double cvg_crit, std::uint64_t k, bool is_V,
                               bool is_row, bool verbose) {
  (void)maxiter;
  (void)cvg_crit;
  (void)is_row;
  (void)verbose;
  if (which != "LM" && which != "LA" && which != "SA") throw error("Lanczos which is unmapped.");
  (void)start_vector(Hop, Tin);
  std::vector<std::vector<std::complex<double>>> vecs;
  auto vals = dense_eigs(Hop, &vecs, is_V);
  auto chosen = select_indices(vals, which, k, true, true);
  return pack_eigs(vals, vecs, chosen, is_V, true, ssot::Dtype::Float64);
}

std::vector<UniTensor> lanczos(LinOp* Hop, const UniTensor& Tin, const std::string& method,
                               double cvg_crit, unsigned int maxiter, std::uint64_t k, bool is_V,
                               bool is_row, std::uint32_t max_krydim, bool verbose) {
  (void)max_krydim;
  if (method == "Gnd" || method == "gnd") {
    return lanczos_gnd(Hop, cvg_crit, is_V, Tin, verbose, maxiter);
  }
  return lanczos(Hop, Tin, method, maxiter, cvg_crit, k, is_V, is_row, verbose);
}

std::vector<UniTensor> lanczos_er(LinOp* Hop, std::uint64_t k, bool is_V, std::uint64_t maxiter,
                                  double cvg_crit, bool is_row, const UniTensor& Tin,
                                  std::uint32_t max_krydim, bool verbose) {
  (void)max_krydim;
  return lanczos(Hop, Tin, "SA", maxiter, cvg_crit, k, is_V, is_row, verbose);
}

std::vector<UniTensor> lanczos_gnd(LinOp* Hop, double cvg_crit, bool is_V, const UniTensor& Tin,
                                   bool verbose, unsigned int maxiter) {
  (void)verbose;
  return lanczos_ground(Hop, cvg_crit, is_V, Tin, maxiter);
}

std::vector<UniTensor> lanczos_gnd_ut(LinOp* Hop, const UniTensor& Tin, double cvg_crit, bool is_V,
                                      bool verbose, unsigned int maxiter) {
  (void)verbose;
  if (Tin.is_void()) throw error("lanczos_gnd_ut requires a start vector.");
  return lanczos_ground(Hop, cvg_crit, is_V, Tin, maxiter);
}

UniTensor lanczos_exp(LinOp* Hop, const UniTensor& v, double tau, double cvg_crit,
                      unsigned int maxiter, bool verbose) {
  (void)cvg_crit;
  (void)maxiter;
  (void)verbose;
  if (v.size() != Hop->nx()) throw error("start vector length differs from nx.");
  const std::uint64_t n = Hop->nx();
  UniTensor mat;
  mat.init({n, n}, ssot::Dtype::Float64, Hop->device(), true);
  for (std::uint64_t j = 0; j < n; ++j) {
    UniTensor e;
    e.init({n}, ssot::Dtype::Float64, Hop->device(), true);
    write_linear(e, j, 1.0);
    UniTensor col = apply_op(Hop, e);
    for (std::uint64_t i = 0; i < n; ++i) write_linear(mat, i * n + j, read_linear(col, i));
  }
  UniTensor evolved = exp_h(mat, tau, 0.0);
  UniTensor start = flatten_vec(v);
  UniTensor out;
  out.init({n}, start.dtype(), start.device(), true);
  for (std::uint64_t i = 0; i < n; ++i) {
    double acc = 0.0;
    for (std::uint64_t j = 0; j < n; ++j) acc += read_linear(evolved, i * n + j) * read_linear(start, j);
    write_linear(out, i, acc);
  }
  return out;
}

}  // namespace linalg
}  // namespace cytnx
