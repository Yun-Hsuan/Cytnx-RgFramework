#include "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
#include "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstring>
#include <vector>

namespace cytnx {
namespace linalg {

namespace {

bool array_form(const UniTensor& t) {
  if (t.is_blockform() || t.is_diag() || t.is_tag()) return false;
  const auto labs = t.labels();
  for (std::size_t i = 0; i < labs.size(); ++i) {
    if (labs[i] != std::to_string(i)) return false;
  }
  if (t.rank() > 1 && t.rowrank() == t.rank()) return false;
  return true;
}

void write_diag_values(UniTensor& sdiag, const UniTensor& values) {
  const std::uint64_t n = values.size() < sdiag.flattened_dimension() ? values.size()
                                                                     : sdiag.flattened_dimension();
  for (std::uint64_t i = 0; i < n; ++i) {
    if (sdiag.dtype() == ssot::Dtype::Float64) {
      static_cast<double*>(sdiag.storage())[i] = values.dtype() == ssot::Dtype::Float64
                                                     ? static_cast<const double*>(values.storage())[i]
                                                     : static_cast<double>(static_cast<const float*>(values.storage())[i]);
    } else if (sdiag.dtype() == ssot::Dtype::Float32) {
      static_cast<float*>(sdiag.storage())[i] = values.dtype() == ssot::Dtype::Float32
                                                    ? static_cast<const float*>(values.storage())[i]
                                                    : static_cast<float>(static_cast<const double*>(values.storage())[i]);
    }
  }
}

bool needs_double(ssot::Dtype dtype) {
  return dtype == ssot::Dtype::Bool || dtype == ssot::Dtype::Int32 || dtype == ssot::Dtype::Int64;
}

ssot::Dtype real_of(ssot::Dtype dtype) {
  if (dtype == ssot::Dtype::Float32 || dtype == ssot::Dtype::Complex64) return ssot::Dtype::Float32;
  return ssot::Dtype::Float64;
}

bool is_complex(ssot::Dtype dtype) {
  return dtype == ssot::Dtype::Complex64 || dtype == ssot::Dtype::Complex128;
}

UniTensor copy_buf(ssot::Dtype dtype, int device, const std::vector<std::uint64_t>& shape,
                   const void* src, std::uint64_t nbytes) {
  UniTensor out;
  if (shape.empty()) out.init({}, dtype, device, true);
  else out.init(shape, dtype, device, true);
  if (nbytes > 0 && src != nullptr && out.storage() != nullptr) {
    const std::uint64_t n = nbytes < out.nbytes() ? nbytes : out.nbytes();
    std::memcpy(out.storage(), src, static_cast<std::size_t>(n));
  }
  return out;
}

double read_linear(const UniTensor& t, std::uint64_t linear) {
  if (t.dtype() == ssot::Dtype::Float64) return static_cast<const double*>(t.storage())[linear];
  if (t.dtype() == ssot::Dtype::Float32) return static_cast<const float*>(t.storage())[linear];
  if (t.dtype() == ssot::Dtype::Int64) {
    return static_cast<double>(static_cast<const std::int64_t*>(t.storage())[linear]);
  }
  return 0.0;
}

void write_linear(UniTensor& t, std::uint64_t linear, double value) {
  if (t.dtype() == ssot::Dtype::Float64) static_cast<double*>(t.storage())[linear] = value;
  else if (t.dtype() == ssot::Dtype::Float32) static_cast<float*>(t.storage())[linear] = static_cast<float>(value);
}

UniTensor prepare_matrix(const UniTensor& Tin, bool square) {
  if (Tin.rank() != 2 && array_form(Tin)) {
    throw error("factorization requires a rank-2 input.");
  }
  UniTensor in = Tin.is_contiguous() ? Tin : Tin.contiguous();
  if (needs_double(in.dtype())) in = in.astype(ssot::Dtype::Float64);
  if (square && in.rank() == 2 && in.shape()[0] != in.shape()[1]) {
    throw error("factorization requires a square matrix.");
  }
  return in;
}

std::vector<UniTensor> pack_svd_labeled(const UniTensor& Tin, const std::vector<UniTensor>& arr,
                                        bool keep_uv) {
  std::vector<UniTensor> out;
  const std::uint64_t k = arr[0].shape()[0];
  UniTensor sdiag;
  sdiag.init({Bond(k), Bond(k)}, {"_aux_L", "_aux_R"}, 1, arr[0].dtype(), arr[0].device(), true, "");
  write_diag_values(sdiag, arr[0]);
  out.push_back(sdiag);
  if (!keep_uv || arr.size() < 3) return out;
  UniTensor u = arr[1];
  std::vector<std::int64_t> shape_u;
  const auto old = Tin.shape();
  for (std::uint64_t i = 0; i < Tin.rowrank() && i < old.size(); ++i) {
    shape_u.push_back(static_cast<std::int64_t>(old[i]));
  }
  shape_u.push_back(-1);
  u.reshape_(shape_u);
  UniTensor cu;
  cu.init_by_tensor(u, false, static_cast<std::int64_t>(Tin.rowrank()));
  std::vector<std::string> label_u;
  const auto labs = Tin.labels();
  for (std::uint64_t i = 0; i < Tin.rowrank() && i < labs.size(); ++i) label_u.push_back(labs[i]);
  label_u.push_back("_aux_L");
  cu.set_labels(label_u);
  out.push_back(cu);
  UniTensor vt = arr[2];
  std::vector<std::int64_t> shape_vt;
  shape_vt.push_back(-1);
  for (std::uint64_t i = Tin.rowrank(); i < old.size(); ++i) {
    shape_vt.push_back(static_cast<std::int64_t>(old[i]));
  }
  vt.reshape_(shape_vt);
  UniTensor cv;
  cv.init_by_tensor(vt, false, 1);
  std::vector<std::string> label_vt;
  label_vt.push_back("_aux_R");
  for (std::uint64_t i = Tin.rowrank(); i < labs.size(); ++i) label_vt.push_back(labs[i]);
  cv.set_labels(label_vt);
  out.push_back(cv);
  return out;
}

std::vector<UniTensor> svd_array(const UniTensor& Tin, bool is_UvT, bool gesdd) {
  if (Tin.rank() != 2) throw error("[Svd] error, Svd can only operate on rank-2 Tensor.");
  UniTensor in = prepare_matrix(Tin, false);
  const std::uint64_t m = in.shape()[0];
  const std::uint64_t n = in.shape()[1];
  const std::uint64_t k = m < n ? m : n;
  std::vector<UniTensor> out;
  if (in.is_empty() || m == 0 || n == 0) {
    UniTensor s;
    s.init({k}, real_of(in.dtype()), in.device(), true);
    out.push_back(s);
    if (is_UvT) {
      UniTensor u;
      u.init({m, k}, in.dtype(), in.device(), true);
      UniTensor vt;
      vt.init({k, n}, in.dtype(), in.device(), true);
      out.push_back(u);
      out.push_back(vt);
    }
    return out;
  }
  auto wire = conn_presentation_modeling::adapt_forward_svd(
      in.dtype(), ssot::contiguous_rank2(m, n), in.storage(), gesdd);
  if (wire.code != ssot::ErrorCode::Ok) throw error("svd factorization failed.");
  out.push_back(copy_buf(wire.aux_dtype, in.device(), {k}, wire.s, wire.s_nbytes));
  if (is_UvT) {
    out.push_back(copy_buf(wire.dtype, in.device(), {m, k}, wire.u, wire.u_nbytes));
    out.push_back(copy_buf(wire.dtype, in.device(), {k, n}, wire.vt, wire.vt_nbytes));
  }
  return out;
}

std::vector<UniTensor> svd_dispatch(const UniTensor& Tin, bool is_UvT, bool gesdd) {
  if (!array_form(Tin) || Tin.is_blockform()) {
    UniTensor block = Tin.is_contiguous() ? Tin.get_block() : Tin.get_block();
    if (!Tin.is_contiguous()) block = Tin.contiguous().get_block();
    else block = Tin.get_block();
    const auto old = block.shape();
    std::uint64_t rowdim = 1;
    for (std::uint64_t i = 0; i < Tin.rowrank() && i < old.size(); ++i) rowdim *= old[i];
    const std::uint64_t coldim = rowdim == 0 ? 0 : block.size() / (rowdim == 0 ? 1 : rowdim);
    block.reshape_({static_cast<std::int64_t>(rowdim), static_cast<std::int64_t>(coldim)});
    auto arr = svd_array(block, is_UvT, gesdd);
    return pack_svd_labeled(Tin, arr, is_UvT);
  }
  return svd_array(Tin, is_UvT, gesdd);
}

void truncate_svd(std::vector<UniTensor>& tens, std::uint64_t keepdim, double err, bool is_U,
                  bool is_vT, unsigned int return_err, std::uint64_t mindim) {
  if (mindim < 1) mindim = 1;
  UniTensor& sref = tens[0];
  UniTensor s = sref;
  if (s.is_blockform() || s.is_diag()) s = s.get_block();
  const std::uint64_t nums = s.size();
  std::uint64_t trunc_dim = nums < keepdim ? nums : keepdim;
  if (nums == 0) {
    if (return_err == 1) {
      UniTensor terr;
      terr.init({}, s.dtype(), s.device(), true);
      tens.push_back(terr);
    } else if (return_err) {
      UniTensor terr;
      terr.init({0}, s.dtype(), s.device(), true);
      tens.push_back(terr);
    }
    return;
  }
  for (std::int64_t i = static_cast<std::int64_t>(trunc_dim) - 1; i >= 0; --i) {
    if (read_linear(s, static_cast<std::uint64_t>(i)) < err && trunc_dim - 1 >= mindim) --trunc_dim;
    else break;
  }
  if (trunc_dim == 0) trunc_dim = 1;
  UniTensor terr;
  if (trunc_dim == nums) {
    if (return_err == 1) {
      terr.init({}, s.dtype(), s.device(), true);
      tens.push_back(terr);
    } else if (return_err) {
      terr.init({0}, s.dtype(), s.device(), true);
      tens.push_back(terr);
    }
    return;
  }
  UniTensor news;
  news.init({trunc_dim}, s.dtype(), s.device(), true);
  for (std::uint64_t i = 0; i < trunc_dim; ++i) write_linear(news, i, read_linear(s, i));
  if (return_err == 1) {
    terr.init({}, s.dtype(), s.device(), true);
    write_linear(terr, 0, read_linear(s, trunc_dim));
  } else if (return_err) {
    terr.init({nums - trunc_dim}, s.dtype(), s.device(), true);
    for (std::uint64_t i = 0; i < nums - trunc_dim; ++i) {
      write_linear(terr, i, read_linear(s, trunc_dim + i));
    }
  }
  tens[0] = news;
  std::size_t t = 1;
  if (is_U && t < tens.size()) {
    UniTensor src = tens[t];
    const std::uint64_t rows = src.shape()[0];
    const std::uint64_t cols = src.shape()[1];
    UniTensor neu;
    neu.init({rows, trunc_dim}, src.dtype(), src.device(), true);
    for (std::uint64_t r = 0; r < rows; ++r) {
      for (std::uint64_t c = 0; c < trunc_dim; ++c) {
        write_linear(neu, r * trunc_dim + c, read_linear(src, r * cols + c));
      }
    }
    tens[t] = neu;
    ++t;
  }
  if (is_vT && t < tens.size()) {
    UniTensor src = tens[t];
    const std::uint64_t cols = src.shape()[1];
    UniTensor nvt;
    nvt.init({trunc_dim, cols}, src.dtype(), src.device(), true);
    for (std::uint64_t r = 0; r < trunc_dim; ++r) {
      for (std::uint64_t c = 0; c < cols; ++c) {
        write_linear(nvt, r * cols + c, read_linear(src, r * cols + c));
      }
    }
    tens[t] = nvt;
  }
  if (return_err) tens.push_back(terr);
}

std::vector<UniTensor> householder_qr(const UniTensor& Tin, bool want_tau, bool want_d) {
  if (Tin.rank() != 2 && array_form(Tin)) {
    throw error("[Qr] error, Qr can only operate on rank-2 Tensor.");
  }
  UniTensor in = prepare_matrix(Tin, false);
  if (!array_form(Tin)) {
    UniTensor block = Tin.get_block();
    const auto old = block.shape();
    std::uint64_t rowdim = 1;
    for (std::uint64_t i = 0; i < Tin.rowrank() && i < old.size(); ++i) rowdim *= old[i];
    const std::uint64_t coldim = rowdim == 0 ? 0 : block.size() / rowdim;
    block.reshape_({static_cast<std::int64_t>(rowdim), static_cast<std::int64_t>(coldim)});
    auto parts = householder_qr(block, want_tau, want_d);
    return parts;
  }
  const std::uint64_t m = in.shape()[0];
  const std::uint64_t n = in.shape()[1];
  const std::uint64_t k = m < n ? m : n;
  UniTensor q;
  UniTensor r;
  r.init({k, n}, in.dtype() == ssot::Dtype::Float32 ? ssot::Dtype::Float32 : ssot::Dtype::Float64,
         in.device(), true);
  UniTensor tau;
  tau.init({k}, r.dtype(), in.device(), true);
  if (in.dtype() != ssot::Dtype::Float64 && in.dtype() != ssot::Dtype::Float32) {
    in = in.astype(ssot::Dtype::Float64);
  }
  if (in.dtype() == ssot::Dtype::Float32) in = in.astype(ssot::Dtype::Float64);
  std::vector<double> a(static_cast<std::size_t>(m * n), 0.0);
  for (std::uint64_t i = 0; i < m * n; ++i) a[i] = read_linear(in, i);
  std::vector<double> qfull(static_cast<std::size_t>(m * m), 0.0);
  for (std::uint64_t i = 0; i < m; ++i) qfull[i * m + i] = 1.0;
  std::vector<double> rmat = a;
  for (std::uint64_t col = 0; col < k; ++col) {
    double norm = 0.0;
    for (std::uint64_t i = col; i < m; ++i) norm += rmat[i * n + col] * rmat[i * n + col];
    norm = std::sqrt(norm);
    if (norm == 0.0) continue;
    const double alpha = rmat[col * n + col] >= 0.0 ? -norm : norm;
    std::vector<double> v(static_cast<std::size_t>(m), 0.0);
    for (std::uint64_t i = col; i < m; ++i) v[i] = rmat[i * n + col];
    v[col] -= alpha;
    double vnorm = 0.0;
    for (std::uint64_t i = col; i < m; ++i) vnorm += v[i] * v[i];
    if (vnorm == 0.0) continue;
    write_linear(tau, col, 2.0 / vnorm * (v[col] * v[col]) / (v[col] == 0.0 ? 1.0 : v[col] * v[col]));
    for (std::uint64_t j = col; j < n; ++j) {
      double dot = 0.0;
      for (std::uint64_t i = col; i < m; ++i) dot += v[i] * rmat[i * n + j];
      const double scale = 2.0 * dot / vnorm;
      for (std::uint64_t i = col; i < m; ++i) rmat[i * n + j] -= scale * v[i];
    }
    for (std::uint64_t j = 0; j < m; ++j) {
      double dot = 0.0;
      for (std::uint64_t i = col; i < m; ++i) dot += qfull[j * m + i] * v[i];
      const double scale = 2.0 * dot / vnorm;
      for (std::uint64_t i = col; i < m; ++i) qfull[j * m + i] -= scale * v[i];
    }
  }
  const std::uint64_t qcols = m < n ? m : k;
  q.init({m, qcols}, ssot::Dtype::Float64, in.device(), true);
  for (std::uint64_t i = 0; i < m; ++i) {
    for (std::uint64_t j = 0; j < qcols; ++j) write_linear(q, i * qcols + j, qfull[i * m + j]);
  }
  if (m < n) {
    UniTensor qcut;
    qcut.init({m, m}, ssot::Dtype::Float64, in.device(), true);
    for (std::uint64_t i = 0; i < m; ++i) {
      for (std::uint64_t j = 0; j < m; ++j) write_linear(qcut, i * m + j, qfull[i * m + j]);
    }
    q = qcut;
  } else {
    q.init({m, k}, ssot::Dtype::Float64, in.device(), true);
    for (std::uint64_t i = 0; i < m; ++i) {
      for (std::uint64_t j = 0; j < k; ++j) write_linear(q, i * k + j, qfull[i * m + j]);
    }
  }
  r.init({k, n}, ssot::Dtype::Float64, in.device(), true);
  for (std::uint64_t i = 0; i < k; ++i) {
    for (std::uint64_t j = 0; j < n; ++j) {
      write_linear(r, i * n + j, j < i ? 0.0 : rmat[i * n + j]);
    }
  }
  (void)want_tau;
  std::vector<UniTensor> out;
  out.push_back(q);
  if (want_d) {
    UniTensor d;
    d.init({k}, ssot::Dtype::Float64, in.device(), true);
    for (std::uint64_t i = 0; i < k; ++i) {
      const double diagv = read_linear(r, i * n + i);
      write_linear(d, i, diagv);
      if (diagv != 0.0) {
        for (std::uint64_t j = 0; j < n; ++j) {
          write_linear(r, i * n + j, read_linear(r, i * n + j) / diagv);
        }
      }
    }
    out.push_back(d);
  }
  out.push_back(r);
  if (want_tau) out.push_back(tau);
  return out;
}

UniTensor transpose_matrix(const UniTensor& v, bool do_conj) {
  const std::uint64_t n = v.shape()[0];
  const std::uint64_t m = v.shape()[1];
  UniTensor out;
  out.init({m, n}, v.dtype(), v.device(), true);
  for (std::uint64_t i = 0; i < n; ++i) {
    for (std::uint64_t j = 0; j < m; ++j) {
      if (v.dtype() == ssot::Dtype::Complex128) {
        auto val = static_cast<const std::complex<double>*>(v.storage())[i * m + j];
        if (do_conj) val = std::conj(val);
        static_cast<std::complex<double>*>(out.storage())[j * n + i] = val;
      } else {
        write_linear(out, j * n + i, read_linear(v, i * m + j));
      }
    }
  }
  return out;
}

std::vector<UniTensor> eigh_array(const UniTensor& Tin, bool is_V, bool row_v) {
  if (Tin.rank() != 2) throw error("[Eigh] error, Eigh can only operate on rank-2 Tensor.");
  if (Tin.shape()[0] != Tin.shape()[1]) throw error("[Eigh] error, Eigh should accept a square matrix.");
  UniTensor in = prepare_matrix(Tin, true);
  const std::uint64_t n = in.shape()[0];
  std::vector<UniTensor> out;
  if (in.is_empty() || n == 0) {
    UniTensor s;
    s.init({n}, real_of(in.dtype()), in.device(), true);
    out.push_back(s);
    if (is_V) {
      UniTensor v;
      v.init(in.shape(), in.dtype(), in.device(), true);
      out.push_back(v);
    }
    return out;
  }
  auto wire = conn_presentation_modeling::adapt_forward_eigh(
      in.dtype(), ssot::contiguous_rank2(n, n), in.storage(), is_V);
  if (wire.code != ssot::ErrorCode::Ok) throw error("eigh factorization failed.");
  out.push_back(copy_buf(wire.aux_dtype, in.device(), {n}, wire.s, wire.s_nbytes));
  if (is_V) {
    UniTensor v = copy_buf(in.dtype(), in.device(), {n, n}, wire.u, wire.u_nbytes);
    if (!row_v) v = transpose_matrix(v, is_complex(v.dtype()));
    out.push_back(v);
  }
  return out;
}

}  // namespace

std::vector<UniTensor> svd(const UniTensor& Tin, bool is_UvT) {
  return svd_dispatch(Tin, is_UvT, true);
}

std::vector<UniTensor> gesvd(const UniTensor& Tin, bool is_U, bool is_vT) {
  auto full = svd_dispatch(Tin, true, false);
  std::vector<UniTensor> out;
  out.push_back(full[0]);
  if (is_U && full.size() > 1) out.push_back(full[1]);
  if (is_vT && full.size() > 2) out.push_back(full[2]);
  return out;
}

std::vector<UniTensor> svd_truncate(const UniTensor& Tin, std::uint64_t keepdim, double err,
                                    bool is_UvT, unsigned int return_err, std::uint64_t mindim) {
  if (keepdim < 1) throw error("[ERROR][Svd_truncate] keepdim must be >=1.");
  if (array_form(Tin) && Tin.rank() != 2) {
    throw error("[ERROR][Svd_truncate] can only operate on rank-2 Tensor.");
  }
  if (array_form(Tin)) {
    auto out = svd(Tin, is_UvT);
    truncate_svd(out, keepdim, err, is_UvT, is_UvT, return_err, mindim);
    return out;
  }
  UniTensor block = Tin.is_contiguous() ? Tin.get_block() : Tin.contiguous().get_block();
  if (!block.is_contiguous()) block = block.contiguous();
  const auto old = block.shape();
  std::uint64_t rowdim = 1;
  for (std::uint64_t i = 0; i < Tin.rowrank() && i < old.size(); ++i) rowdim *= old[i];
  const std::uint64_t coldim = rowdim == 0 ? 0 : block.size() / (rowdim == 0 ? 1 : rowdim);
  block.reshape_({static_cast<std::int64_t>(rowdim), static_cast<std::int64_t>(coldim)});
  auto arr = svd_array(block, is_UvT, true);
  truncate_svd(arr, keepdim, err, is_UvT, is_UvT, return_err, mindim);
  auto out = pack_svd_labeled(Tin, arr, is_UvT);
  if (return_err && !arr.empty()) out.push_back(arr.back());
  return out;
}

std::vector<UniTensor> gesvd_truncate(const UniTensor& Tin, std::uint64_t keepdim, double err,
                                      bool is_U, bool is_vT, unsigned int return_err,
                                      std::uint64_t mindim) {
  if (keepdim < 1) throw error("[ERROR][Gesvd_truncate] keepdim must be >=1.");
  auto out = gesvd(Tin, is_U, is_vT);
  truncate_svd(out, keepdim, err, is_U, is_vT, return_err, mindim);
  return out;
}

std::vector<UniTensor> qr(const UniTensor& Tin, bool is_tau) {
  return householder_qr(Tin, is_tau, false);
}

std::vector<UniTensor> qdr(const UniTensor& Tin, bool is_tau) {
  return householder_qr(Tin, is_tau, true);
}

std::vector<UniTensor> eigh(const UniTensor& Tin, bool is_V, bool row_v) {
  if (!array_form(Tin)) {
    UniTensor block = Tin.get_block();
    const auto old = block.shape();
    std::uint64_t rowdim = 1;
    for (std::uint64_t i = 0; i < Tin.rowrank() && i < old.size(); ++i) rowdim *= old[i];
    const std::uint64_t coldim = rowdim == 0 ? 0 : block.size() / rowdim;
    block.reshape_({static_cast<std::int64_t>(rowdim), static_cast<std::int64_t>(coldim)});
    auto arr = eigh_array(block, is_V, row_v);
    std::vector<UniTensor> out;
    UniTensor sdiag;
    sdiag.init({Bond(arr[0].shape()[0]), Bond(arr[0].shape()[0])}, {"0", "1"}, 1, arr[0].dtype(),
               arr[0].device(), true, "");
    write_diag_values(sdiag, arr[0]);
    out.push_back(sdiag);
    if (is_V && arr.size() > 1) {
      UniTensor v;
      v.init_by_tensor(arr[1], false, 1);
      out.push_back(v);
    }
    return out;
  }
  return eigh_array(Tin, is_V, row_v);
}

std::vector<UniTensor> eigh_truncate(const UniTensor& Tin, std::uint64_t keepdim, double err,
                                     bool is_V, bool row_v, unsigned int return_err,
                                     std::uint64_t mindim) {
  auto out = eigh(Tin, is_V, row_v);
  UniTensor s = out[0].is_diag() ? out[0].get_block() : out[0];
  std::vector<std::uint64_t> order(s.size());
  for (std::uint64_t i = 0; i < s.size(); ++i) order[i] = i;
  for (std::uint64_t i = 0; i < order.size(); ++i) {
    for (std::uint64_t j = i + 1; j < order.size(); ++j) {
      if (std::fabs(read_linear(s, order[j])) > std::fabs(read_linear(s, order[i]))) {
        std::swap(order[i], order[j]);
      }
    }
  }
  std::uint64_t keep = s.size() < keepdim ? s.size() : keepdim;
  if (mindim < 1) mindim = 1;
  while (keep > mindim && keep > 0 && std::fabs(read_linear(s, order[keep - 1])) < err) --keep;
  if (keep < mindim) keep = mindim < s.size() ? mindim : s.size();
  if (keep == 0) keep = 1;
  UniTensor news;
  news.init({keep}, s.dtype(), s.device(), true);
  for (std::uint64_t i = 0; i < keep; ++i) write_linear(news, i, read_linear(s, order[i]));
  std::vector<UniTensor> result;
  result.push_back(news);
  if (is_V && out.size() > 1) {
    UniTensor v = out[1];
    UniTensor nv;
    nv.init({v.shape()[0], keep}, v.dtype(), v.device(), true);
    for (std::uint64_t r = 0; r < v.shape()[0]; ++r) {
      for (std::uint64_t c = 0; c < keep; ++c) {
        write_linear(nv, r * keep + c, read_linear(v, r * v.shape()[1] + order[c]));
      }
    }
    result.push_back(nv);
  }
  if (return_err) {
    UniTensor terr;
    terr.init({}, s.dtype(), s.device(), true);
    result.push_back(terr);
  }
  return result;
}

std::vector<UniTensor> eig(const UniTensor& Tin, bool is_V, bool row_v) {
  if (Tin.rank() != 2) throw error("[Eig] error, Eig can only operate on rank-2 Tensor.");
  if (Tin.shape()[0] != Tin.shape()[1]) throw error("[Eig] error, Eig should accept a square matrix");
  UniTensor in = Tin.is_contiguous() ? Tin : Tin.contiguous();
  if (needs_double(in.dtype())) in = in.astype(ssot::Dtype::Complex128);
  else if (in.dtype() == ssot::Dtype::Float32) in = in.astype(ssot::Dtype::Complex64);
  else if (in.dtype() == ssot::Dtype::Float64) in = in.astype(ssot::Dtype::Complex128);
  const std::uint64_t n = in.shape()[0];
  std::vector<UniTensor> out;
  auto wire = conn_presentation_modeling::adapt_forward_eig(
      in.dtype() == ssot::Dtype::Complex64 ? ssot::Dtype::Complex64 : ssot::Dtype::Complex128,
      ssot::contiguous_rank2(n, n), in.storage(), is_V);
  if (wire.code != ssot::ErrorCode::Ok) throw error("eig factorization failed.");
  const ssot::Dtype cdtype = in.dtype() == ssot::Dtype::Complex64 ? ssot::Dtype::Complex64
                                                                 : ssot::Dtype::Complex128;
  out.push_back(copy_buf(cdtype, in.device(), {n}, wire.s, wire.s_nbytes));
  if (is_V) {
    UniTensor v = copy_buf(cdtype, in.device(), {n, n}, wire.u, wire.u_nbytes);
    if (!row_v) v = transpose_matrix(v, true);
    out.push_back(v);
  }
  return out;
}

}  // namespace linalg
}  // namespace cytnx
