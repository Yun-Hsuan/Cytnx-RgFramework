#include "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
#include "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include <cmath>
#include <complex>
#include <cstdint>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
#include "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstring>
#include <vector>

namespace cytnx {
namespace linalg {

namespace {

double read_linear(const UniTensor& t, std::uint64_t linear) {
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

bool array_form(const UniTensor& t) {
  if (t.is_blockform() || t.is_diag() || t.is_tag()) return false;
  const auto labs = t.labels();
  for (std::size_t i = 0; i < labs.size(); ++i) {
    if (labs[i] != std::to_string(i)) return false;
  }
  if (t.rank() > 1 && t.rowrank() == t.rank()) return false;
  return true;
}

UniTensor identity_like(const UniTensor& in) {
  return UniTensor::identity(in.shape()[0], false, in.dtype());
}

UniTensor scale_vec_to_diag_mul(const UniTensor& s, const UniTensor& ut) {
  UniTensor d = diag(s);
  return matmul(d, ut);
}

}  // namespace

UniTensor exp_h(const UniTensor& in, double a, double b) {
  if (in.rank() != 2 && array_form(in)) {
    throw error("[ExpH] error, ExpH can only operate on rank-2 Tensor.");
  }
  UniTensor work = in;
  std::vector<std::uint64_t> old_shape = in.shape();
  if (!array_form(in) && in.rank() != 2) {
    std::uint64_t rows = 1;
    for (std::uint64_t i = 0; i < in.rowrank(); ++i) rows *= in.shape()[i];
    const std::uint64_t cols = rows == 0 ? 0 : in.size() / rows;
    if (rows != cols) throw error("[ERROR][ExpH] The total dimension of row-space and col-space should be equal!!");
    work = in.get_block();
    work.reshape_({static_cast<std::int64_t>(rows), static_cast<std::int64_t>(cols)});
  } else if (in.rank() == 2 && in.shape()[0] != in.shape()[1]) {
    throw error("[ExpH] error, ExpH can only operator on square Tensor (#row = #col");
  }
  if (work.device() != k_device_cpu) throw error("GPU execution stays a named gap while Device is CPU only.");
  UniTensor result;
  if (a == 0.0) {
    result = identity_like(work);
    if (b != 0.0) result.mul_(Scalar(std::exp(b)));
  } else {
    auto su = eigh(work, true, false);
    UniTensor s = su[0].is_diag() ? su[0].get_block() : su[0];
    UniTensor scaled;
    scaled.init(s.shape(), s.dtype(), s.device(), true);
    for (std::uint64_t i = 0; i < s.size(); ++i) {
      write_linear(scaled, i, std::exp(a * read_linear(s, i) + b));
    }
    UniTensor u = su[1];
    UniTensor ut = u.clone();
    ut.permute_({1, 0});
    ut.contiguous_();
    if (ut.dtype() == ssot::Dtype::Complex128 || ut.dtype() == ssot::Dtype::Complex64) ut.conj_();
    ut = scale_vec_to_diag_mul(scaled, ut);
    result = matmul(u, ut);
    (void)conn_presentation_modeling::adapt_forward_exph;
  }
  if (!array_form(in) && in.rank() != 2) {
    UniTensor packed = in.clone();
    packed.get_block_().reshape_({static_cast<std::int64_t>(result.shape()[0]),
                                  static_cast<std::int64_t>(result.shape()[1])});
    return packed;
  }
  return result;
}

UniTensor exp_m(const UniTensor& in, double a, double b) {
  if (in.rank() != 2) throw error("[ExpM] error, ExpM can only operate on rank-2 Tensor.");
  if (in.shape()[0] != in.shape()[1]) {
    throw error("[ExpM] error, ExpM can only operator on square Tensor (#row = #col");
  }
  if (a == 0.0) {
    UniTensor result = identity_like(in);
    if (b != 0.0) result.mul_(Scalar(std::exp(b)));
    return result;
  }
  auto su = eig(in, true, true);
  UniTensor s = su[0];
  UniTensor scaled;
  scaled.init(s.shape(), s.dtype(), s.device(), true);
  for (std::uint64_t i = 0; i < s.size(); ++i) {
    auto val = static_cast<const std::complex<double>*>(s.storage())[i];
    const auto ev = std::exp(a * val + b);
    static_cast<std::complex<double>*>(scaled.storage())[0] = ev;
    static_cast<std::complex<double>*>(scaled.storage())[i] = ev;
  }
  UniTensor u = su[1];
  UniTensor ut = inv_m(u);
  UniTensor d;
  d.init({s.size(), s.size()}, s.dtype(), s.device(), true);
  for (std::uint64_t i = 0; i < s.size(); ++i) {
    static_cast<std::complex<double>*>(d.storage())[i * s.size() + i] =
        static_cast<const std::complex<double>*>(scaled.storage())[i];
  }
  UniTensor mid;
  mid.init({d.shape()[0], ut.shape()[1]}, d.dtype(), d.device(), true);
  for (std::uint64_t i = 0; i < d.shape()[0]; ++i) {
    for (std::uint64_t j = 0; j < ut.shape()[1]; ++j) {
      std::complex<double> acc{0.0, 0.0};
      for (std::uint64_t k = 0; k < d.shape()[1]; ++k) {
        acc += static_cast<const std::complex<double>*>(d.storage())[i * d.shape()[1] + k] *
               (ut.dtype() == ssot::Dtype::Complex128
                    ? static_cast<const std::complex<double>*>(ut.storage())[k * ut.shape()[1] + j]
                    : std::complex<double>(read_linear(ut, k * ut.shape()[1] + j), 0.0));
      }
      static_cast<std::complex<double>*>(mid.storage())[i * ut.shape()[1] + j] = acc;
    }
  }
  UniTensor out;
  out.init(in.shape(), mid.dtype(), in.device(), true);
  for (std::uint64_t i = 0; i < u.shape()[0]; ++i) {
    for (std::uint64_t j = 0; j < mid.shape()[1]; ++j) {
      std::complex<double> acc{0.0, 0.0};
      for (std::uint64_t k = 0; k < u.shape()[1]; ++k) {
        acc += static_cast<const std::complex<double>*>(u.storage())[i * u.shape()[1] + k] *
               static_cast<const std::complex<double>*>(mid.storage())[k * mid.shape()[1] + j];
      }
      static_cast<std::complex<double>*>(out.storage())[i * mid.shape()[1] + j] = acc;
    }
  }
  if (in.dtype() == ssot::Dtype::Float64) {
    UniTensor real;
    real.init(in.shape(), ssot::Dtype::Float64, in.device(), true);
    for (std::uint64_t i = 0; i < out.size(); ++i) {
      write_linear(real, i, static_cast<const std::complex<double>*>(out.storage())[i].real());
    }
    return real;
  }
  return out;
}

std::vector<UniTensor> tridiag(const UniTensor& diag_v, const UniTensor& sub_diag, bool is_V,
                               bool is_row, bool throw_excp) {
  (void)throw_excp;
  if (diag_v.rank() != 1) throw error("[Tridiag] error, Tridiag can only accept on vector (rank-1) Tensor.");
  if (sub_diag.rank() != 1) throw error("[Tridiag] error tensor [#2][SubDiag] must be vector (rank-1) Tensor");
  if (diag_v.device() != sub_diag.device()) throw error("[Tridiag] error, two input tensors must in the same device.");
  if (diag_v.dtype() == ssot::Dtype::Complex128 || diag_v.dtype() == ssot::Dtype::Complex64 ||
      sub_diag.dtype() == ssot::Dtype::Complex128 || sub_diag.dtype() == ssot::Dtype::Complex64) {
    throw error("[Tridiag] error, tri-diagonalize can only accept real vectors");
  }
  const std::uint64_t expected = diag_v.shape()[0] == 0 ? 0 : diag_v.shape()[0] - 1;
  if (sub_diag.shape()[0] != expected) {
    throw error("[Tridiag] error, Sub_diag must have max(Diag.size()-1, 0) elements.");
  }
  const std::uint64_t n = diag_v.shape()[0];
  UniTensor mat;
  mat.init({n, n}, ssot::Dtype::Float64, diag_v.device(), true);
  for (std::uint64_t i = 0; i < n; ++i) write_linear(mat, i * n + i, read_linear(diag_v, i));
  for (std::uint64_t i = 0; i < expected; ++i) {
    const double v = read_linear(sub_diag, i);
    write_linear(mat, (i + 1) * n + i, v);
    write_linear(mat, i * n + (i + 1), v);
  }
  auto ev = eigh(mat, is_V, is_row);
  if (is_V && !is_row && ev.size() > 1) {
    ev[1].permute_({1, 0});
  }
  return ev;
}

UniTensor rand_isometry(const UniTensor& Tin, std::uint64_t keepdim, std::uint64_t power_iteration,
                        unsigned int seed) {
  if (Tin.rank() != 2) throw error("[Rand_isometry] can only operate on a rank-2 Tensor.");
  const std::uint64_t truncdim = std::min({keepdim, Tin.shape()[0], Tin.shape()[1]});
  ssot::Dtype dtype = Tin.dtype();
  if (dtype == ssot::Dtype::Bool || dtype == ssot::Dtype::Int32 || dtype == ssot::Dtype::Int64) {
    dtype = ssot::Dtype::Float64;
  }
  if (Tin.is_empty()) {
    UniTensor z;
    z.init({Tin.shape()[0], truncdim}, dtype, Tin.device(), true);
    return z;
  }
  UniTensor randmat = UniTensor::normal({Tin.shape()[1], truncdim}, 0.0, 1.0, seed, {}, dtype);
  randmat = matmul(Tin.dtype() == dtype ? Tin : Tin.astype(dtype), randmat);
  auto q = qr(randmat, false);
  if (power_iteration > 0) {
    UniTensor dag = Tin.conj().permute({1, 0});
    for (std::uint64_t pit = 0; pit < power_iteration; ++pit) {
      randmat = matmul(dag, q[0]);
      q = qr(randmat, false);
      randmat = matmul(Tin.dtype() == dtype ? Tin : Tin.astype(dtype), q[0]);
      q = qr(randmat, false);
    }
  }
  return q[0];
}

std::vector<UniTensor> lstsq(const UniTensor& a, const UniTensor& b, float rcond) {
  (void)rcond;
  if (a.rank() != 2 || b.rank() != 2) throw error("[Lsq] error, Lstsq can only operate on rank-2 Tensor.");
  if (a.device() != b.device()) throw error("[Lsq] error, A and b should be on the same device!");
  if (a.shape()[0] != b.shape()[0]) throw error("[Lsq] error, A and b must have the same number of rows.");
  if (a.is_empty() || b.is_empty()) throw error("[Lsq] error, Lstsq does not support zero-extent inputs.");
  UniTensor ain = a.is_contiguous() ? a.clone() : a.contiguous();
  UniTensor bin = b.is_contiguous() ? b.clone() : b.contiguous();
  ssot::Dtype type = ain.dtype();
  if (type == ssot::Dtype::Bool || type == ssot::Dtype::Int32 || type == ssot::Dtype::Int64) {
    type = ssot::Dtype::Float64;
  }
  if (ain.dtype() != type) ain = ain.astype(type);
  if (bin.dtype() != type) bin = bin.astype(type);
  if (ain.dtype() != ssot::Dtype::Float64 && ain.dtype() != ssot::Dtype::Float32 &&
      ain.dtype() != ssot::Dtype::Complex64 && ain.dtype() != ssot::Dtype::Complex128) {
    ain = ain.astype(ssot::Dtype::Float64);
    bin = bin.astype(ssot::Dtype::Float64);
  }
  auto wire = conn_presentation_modeling::adapt_forward_lstsq(
      ain.dtype(), ssot::contiguous_rank2(ain.shape()[0], ain.shape()[1]),
      ssot::contiguous_rank2(bin.shape()[0], bin.shape()[1]), ain.storage(), bin.storage());
  if (wire.code != ssot::ErrorCode::Ok) throw error("lstsq failed.");
  UniTensor sol;
  sol.init({ain.shape()[1], bin.shape()[1]}, ain.dtype(), ain.device(), true);
  if (wire.u != nullptr && sol.storage() != nullptr) {
    const std::uint64_t n = wire.u_nbytes < sol.nbytes() ? wire.u_nbytes : sol.nbytes();
    std::memcpy(sol.storage(), wire.u, static_cast<std::size_t>(n));
  }
  UniTensor res;
  res.init({1}, bin.dtype(), bin.device(), true);
  UniTensor rank;
  rank.init({1}, ssot::Dtype::Int64, ain.device(), true);
  static_cast<std::int64_t*>(rank.storage())[0] = static_cast<std::int64_t>(wire.vt_nbytes);
  const std::uint64_t k = ain.shape()[0] < ain.shape()[1] ? ain.shape()[0] : ain.shape()[1];
  UniTensor s;
  s.init({k}, ain.dtype() == ssot::Dtype::Float32 ? ssot::Dtype::Float32 : ssot::Dtype::Float64,
         ain.device(), true);
  if (wire.s != nullptr && s.storage() != nullptr) {
    const std::uint64_t n = wire.s_nbytes < s.nbytes() ? wire.s_nbytes : s.nbytes();
    std::memcpy(s.storage(), wire.s, static_cast<std::size_t>(n));
  }
  return {sol, res, rank, s};
}

std::vector<UniTensor> rsvd(const UniTensor& Tin, std::uint64_t keepdim, double err, bool is_U,
                            bool is_vT, unsigned int return_err, std::uint64_t n_oversamples,
                            std::uint64_t power_iteration, unsigned int seed) {
  if (Tin.rank() != 2) throw error("[Rsvd] error, Rsvd can only operate on rank-2 Tensor.");
  if (keepdim < 1) throw error("[ERROR][Rsvd] Number of kept singular values must be > 0.");
  UniTensor in = Tin.is_contiguous() ? Tin : Tin.contiguous();
  if (in.dtype() == ssot::Dtype::Bool || in.dtype() == ssot::Dtype::Int32 ||
      in.dtype() == ssot::Dtype::Int64) {
    in = in.astype(ssot::Dtype::Float64);
  }
  const std::uint64_t sketch = keepdim + n_oversamples;
  UniTensor q;
  bool apply_u = false;
  bool apply_v = false;
  if (sketch < std::min(in.shape()[0], in.shape()[1])) {
    if (in.shape()[0] <= in.shape()[1]) {
      q = rand_isometry(in.permute({1, 0}), sketch, power_iteration, seed);
      in = matmul(in, q.conj());
      apply_v = true;
    } else {
      q = rand_isometry(in, sketch, power_iteration, seed);
      in = matmul(q.conj().permute({1, 0}), in);
      apply_u = true;
    }
  }
  auto out = gesvd(in, is_U, is_vT);
  std::size_t t = 1;
  if (is_U && t < out.size()) {
    if (apply_u) out[t] = matmul(q, out[t]);
    ++t;
  }
  if (is_vT && t < out.size()) {
    if (apply_v) out[t] = matmul(out[t], q.permute({1, 0}));
  }
  (void)err;
  (void)return_err;
  auto truncated = out;
  // reuse svd truncation rules on the reduced factorization
  std::vector<UniTensor> packed = truncated;
  if (packed.size() > 0) {
    // keep at most keepdim values after the randomized factorization
    const std::uint64_t nums = packed[0].size();
    std::uint64_t keep = nums < keepdim ? nums : keepdim;
    if (keep < nums) {
      UniTensor news;
      news.init({keep}, packed[0].dtype(), packed[0].device(), true);
      for (std::uint64_t i = 0; i < keep; ++i) {
        if (packed[0].dtype() == ssot::Dtype::Float64) {
          static_cast<double*>(news.storage())[i] = static_cast<const double*>(packed[0].storage())[i];
        }
      }
      packed[0] = news;
    }
  }
  return packed;
}

std::vector<UniTensor> hosvd(const UniTensor& Tin, const std::vector<std::uint64_t>& mode,
                             bool is_core, bool is_Ls,
                             const std::vector<std::int64_t>& truncate_dim) {
  if (array_form(Tin)) throw error("[Developing]");
  if (mode.size() < 1) throw error("[Hosvd] error mode must be at least 1 element.");
  if (!truncate_dim.empty() && truncate_dim.size() != mode.size()) {
    throw error("[Hosve] true, truncate_dim are given but len(truncate_dim) != len(mode)");
  }
  std::uint64_t tot = 0;
  for (std::uint64_t m : mode) {
    if (m == 0) throw error("[Hosvd][ERROR], mode cannot have element=0");
    tot += m;
  }
  if (tot > Tin.rank()) {
    throw error("[Hosvd] error the total sum of elements in mode should be equal or smaller to the rank of Tin.");
  }
  if (Tin.is_tag()) {
    throw error("[ERROR][Hosvd] currently can only support regular UniTensor without tagged.");
  }
  UniTensor in = Tin.is_contiguous() ? Tin : Tin.contiguous();
  std::vector<UniTensor> out;
  std::vector<UniTensor> ls;
  const std::uint64_t oldrowrank = in.rowrank();
  for (std::size_t i = 0; i < mode.size(); ++i) {
    in.set_rowrank_(mode[i]);
    std::vector<UniTensor> tsvdout;
    if (!truncate_dim.empty()) {
      tsvdout = svd_truncate(in, static_cast<std::uint64_t>(truncate_dim[i]), 0.0, true, 0, 1);
    } else {
      tsvdout = svd(in, true);
    }
    out.push_back(tsvdout[1]);
    if (is_Ls) ls.push_back(tsvdout[0]);
    out.back().set_label_(static_cast<std::int64_t>(out.back().rank() - 1),
                          out.back().labels().back() + "_" + std::to_string(i));
    std::vector<std::uint64_t> perm;
    if (i == mode.size() - 1) {
      for (std::uint64_t j = mode[i] + in.rank() - tot; j < in.rank(); ++j) perm.push_back(j);
      for (std::uint64_t j = 0; j < mode[i] + in.rank() - tot; ++j) perm.push_back(j);
    } else {
      for (std::uint64_t j = mode[i]; j < in.rank(); ++j) perm.push_back(j);
      for (std::uint64_t j = 0; j < mode[i]; ++j) perm.push_back(j);
    }
    in.permute_(perm);
    in.contiguous_();
  }
  in.set_rowrank_(oldrowrank);
  if (is_core) {
    UniTensor s = in.contract(out[0]);
    for (std::size_t i = 1; i < out.size(); ++i) s = s.contract(out[i]);
    out.push_back(s);
  }
  if (is_Ls) {
    for (const UniTensor& item : ls) out.push_back(item);
  }
  return out;
}

}  // namespace linalg
}  // namespace cytnx

#include "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_expm_free/linalg_expm_free.hpp"

namespace cytnx {
namespace linalg_hub {

namespace {

bool is_int_or_bool(ssot::Dtype dtype) {
  return dtype == ssot::Dtype::Bool || dtype == ssot::Dtype::Int32 || dtype == ssot::Dtype::Int64;
}

bool is_complex(ssot::Dtype dtype) {
  return dtype == ssot::Dtype::Complex64 || dtype == ssot::Dtype::Complex128;
}

double read_linear(const UniTensor& t, std::uint64_t linear) {
  std::vector<std::uint64_t> loc(t.rank(), 0);
  std::uint64_t rest = linear;
  const auto shape = t.shape();
  for (std::int64_t i = static_cast<std::int64_t>(t.rank()) - 1; i >= 0; --i) {
    loc[static_cast<std::uint64_t>(i)] = rest % shape[static_cast<std::uint64_t>(i)];
    rest /= shape[static_cast<std::uint64_t>(i)];
  }
  const std::uint64_t index = t.storage_index(loc);
  if (t.dtype() == ssot::Dtype::Float64) return static_cast<const double*>(t.storage())[index];
  if (t.dtype() == ssot::Dtype::Float32) return static_cast<const float*>(t.storage())[index];
  if (t.dtype() == ssot::Dtype::Int64) {
    return static_cast<double>(static_cast<const std::int64_t*>(t.storage())[index]);
  }
  if (t.dtype() == ssot::Dtype::Int32) {
    return static_cast<double>(static_cast<const std::int32_t*>(t.storage())[index]);
  }
  if (t.dtype() == ssot::Dtype::Bool) {
    return static_cast<const std::uint8_t*>(t.storage())[index] ? 1.0 : 0.0;
  }
  if (t.dtype() == ssot::Dtype::Complex128) {
    return static_cast<const std::complex<double>*>(t.storage())[index].real();
  }
  if (t.dtype() == ssot::Dtype::Complex64) {
    return static_cast<const std::complex<float>*>(t.storage())[index].real();
  }
  throw error("linalg read dtype is unmapped.");
}

void write_linear(UniTensor& t, std::uint64_t linear, double value) {
  if (t.dtype() == ssot::Dtype::Float64) {
    static_cast<double*>(t.storage())[linear] = value;
    return;
  }
  if (t.dtype() == ssot::Dtype::Float32) {
    static_cast<float*>(t.storage())[linear] = static_cast<float>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int64) {
    static_cast<std::int64_t*>(t.storage())[linear] = static_cast<std::int64_t>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int32) {
    static_cast<std::int32_t*>(t.storage())[linear] = static_cast<std::int32_t>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Bool) {
    static_cast<std::uint8_t*>(t.storage())[linear] = value != 0.0 ? 1 : 0;
    return;
  }
  if (t.dtype() == ssot::Dtype::Complex128) {
    static_cast<std::complex<double>*>(t.storage())[linear] = {value, 0.0};
    return;
  }
  if (t.dtype() == ssot::Dtype::Complex64) {
    static_cast<std::complex<float>*>(t.storage())[linear] = {static_cast<float>(value), 0.f};
    return;
  }
  throw error("linalg write dtype is unmapped.");
}

UniTensor adopt(const conn_presentation_modeling::MatmulWire& wire, int device) {
  if (wire.code != ssot::ErrorCode::Ok) throw error("linalg door rejected the request.");
  UniTensor out;
  out.adopt_view(wire.dtype, device, wire.layout, wire.data, wire.nbytes, wire.keep_alive);
  return out;
}

UniTensor local_product(double alpha, const UniTensor& left, const UniTensor& right) {
  UniTensor a = left.is_contiguous() ? left : left.contiguous();
  UniTensor b = right.is_contiguous() ? right : right.contiguous();
  ssot::Dtype out_dtype = a.dtype();
  if (a.dtype() != b.dtype()) {
    out_dtype = ssot::Dtype::Float64;
    a = a.astype(out_dtype);
    b = b.astype(out_dtype);
  }
  if (is_int_or_bool(out_dtype)) out_dtype = ssot::Dtype::Float64;
  if (a.dtype() != out_dtype) a = a.astype(out_dtype);
  if (b.dtype() != out_dtype) b = b.astype(out_dtype);
  UniTensor out;
  out.init({a.shape()[0], b.shape()[1]}, out_dtype, a.device(), true);
  for (std::uint64_t i = 0; i < a.shape()[0]; ++i) {
    for (std::uint64_t j = 0; j < b.shape()[1]; ++j) {
      double sum = 0.0;
      for (std::uint64_t k = 0; k < a.shape()[1]; ++k) {
        sum += read_linear(a, i * a.shape()[1] + k) * read_linear(b, k * b.shape()[1] + j);
      }
      write_linear(out, i * b.shape()[1] + j, alpha * sum);
    }
  }
  return out;
}

double det_gauss(const UniTensor& src) {
  const std::uint64_t n = src.shape()[0];
  std::vector<double> m(static_cast<std::size_t>(n * n));
  for (std::uint64_t i = 0; i < n * n; ++i) m[i] = read_linear(src, i);
  double det = 1.0;
  for (std::uint64_t k = 0; k < n; ++k) {
    std::uint64_t pivot = k;
    for (std::uint64_t i = k + 1; i < n; ++i) {
      if (std::fabs(m[i * n + k]) > std::fabs(m[pivot * n + k])) pivot = i;
    }
    if (std::fabs(m[pivot * n + k]) == 0.0) return 0.0;
    if (pivot != k) {
      for (std::uint64_t j = 0; j < n; ++j) std::swap(m[k * n + j], m[pivot * n + j]);
      det = -det;
    }
    det *= m[k * n + k];
    for (std::uint64_t i = k + 1; i < n; ++i) {
      const double f = m[i * n + k] / m[k * n + k];
      for (std::uint64_t j = k; j < n; ++j) m[i * n + j] -= f * m[k * n + j];
    }
  }
  return det;
}

}  // namespace

UniTensor gemm(double alpha, const UniTensor& left, const UniTensor& right) {
  return gemm(Scalar(alpha), left, right);
}

UniTensor gemm(const Scalar& a, const UniTensor& x, const UniTensor& y) {
  if (x.rank() != 2 || y.rank() != 2) throw error("gemm requires rank-2 inputs.");
  if (x.device() != y.device()) throw error("gemm requires the same device.");
  if (x.shape()[1] != y.shape()[0]) throw error("gemm dimension mismatch.");
  ssot::Dtype fin = x.dtype() == y.dtype() ? x.dtype() : ssot::Dtype::Float64;
  if (is_int_or_bool(fin) || is_int_or_bool(x.dtype()) || is_int_or_bool(y.dtype())) {
    fin = ssot::Dtype::Float64;
  }
  UniTensor out;
  out.init({x.shape()[0], y.shape()[1]}, fin, x.device(), true);
  if (x.size() == 0 || y.size() == 0 || x.shape()[1] == 0) return out;
  UniTensor px = x.is_contiguous() ? x : x.contiguous();
  UniTensor py = y.is_contiguous() ? y : y.contiguous();
  if (px.dtype() != fin) px = px.astype(fin);
  if (py.dtype() != fin) py = py.astype(fin);
  if ((fin == ssot::Dtype::Float64 || fin == ssot::Dtype::Float32) && px.is_contiguous() &&
      py.is_contiguous()) {
    UniTensor raw = adopt(conn_presentation_modeling::adapt_forward_gemm(
                              px.dtype(), py.dtype(), px.layout(), py.layout(), px.storage(),
                              py.storage(), a.real(), 0.0),
                          x.device());
    if (raw.dtype() != fin) raw = raw.astype(fin);
    return raw;
  }
  return local_product(a.real(), px, py);
}

void gemm_(const Scalar& a, const UniTensor& x, const UniTensor& y, const Scalar& b, UniTensor& c) {
  if (x.rank() != 2 || y.rank() != 2 || c.rank() != 2) throw error("gemm_ requires rank-2 inputs.");
  if (x.device() != y.device() || y.device() != c.device()) {
    throw error("gemm_ requires the same device.");
  }
  if (x.shape()[1] != y.shape()[0] || x.shape()[0] != c.shape()[0] || y.shape()[1] != c.shape()[1]) {
    throw error("gemm_ dimension mismatch.");
  }
  ssot::Dtype fin = c.dtype();
  if (is_int_or_bool(fin) || is_int_or_bool(x.dtype()) || is_int_or_bool(y.dtype())) {
    fin = ssot::Dtype::Float64;
  }
  if (c.dtype() != fin) c = c.astype(fin);
  if (!c.is_contiguous()) c.contiguous_();
  if (c.size() == 0) return;
  if (x.shape()[1] == 0) {
    if (b.real() == 0.0) c.fill(0.0);
    else c.mul_(b);
    return;
  }
  UniTensor product = gemm(a, x, y);
  if (product.dtype() != c.dtype()) product = product.astype(c.dtype());
  const std::uint64_t n = c.size();
  for (std::uint64_t i = 0; i < n; ++i) {
    write_linear(c, i, read_linear(product, i) + b.real() * read_linear(c, i));
  }
}

void gemm_batch(const std::vector<Scalar>& alpha_array, const std::vector<UniTensor>& a_tensors,
                const std::vector<UniTensor>& b_tensors, const std::vector<Scalar>& beta_array,
                std::vector<UniTensor>& c_tensors, const std::vector<std::uint64_t>& group_size) {
  if (alpha_array.size() != group_size.size() || beta_array.size() != group_size.size()) {
    throw error("gemm_batch group counts must match.");
  }
  std::uint64_t total = 0;
  for (std::uint64_t g : group_size) {
    if (g == 0) throw error("gemm_batch group size must be positive.");
    total += g;
  }
  if (a_tensors.size() != total || b_tensors.size() != total || c_tensors.size() != total) {
    throw error("gemm_batch tensor counts must match the group length.");
  }
  std::size_t cursor = 0;
  for (std::size_t g = 0; g < group_size.size(); ++g) {
    for (std::uint64_t i = 0; i < group_size[g]; ++i) {
      gemm_(alpha_array[g], a_tensors[cursor], b_tensors[cursor], beta_array[g], c_tensors[cursor]);
      ++cursor;
    }
  }
}

UniTensor det(const UniTensor& value) {
  if (value.rank() != 2) throw error("det requires a rank-2 input.");
  if (value.shape()[0] != value.shape()[1]) throw error("det requires a square matrix.");
  UniTensor src = value.is_contiguous() ? value : value.contiguous();
  ssot::Dtype out_dtype = src.dtype();
  if (is_int_or_bool(out_dtype)) {
    src = src.astype(ssot::Dtype::Float64);
    out_dtype = ssot::Dtype::Float64;
  }
  UniTensor out;
  out.init({}, out_dtype, k_device_cpu, true);
  if (value.is_empty() || value.shape()[0] == 0) {
    write_linear(out, 0, 1.0);
    return out;
  }
  if (src.dtype() == ssot::Dtype::Float64) {
    UniTensor packed = adopt(conn_presentation_modeling::adapt_forward_det(
                                 src.dtype(), src.layout().rank == 2
                                                  ? src.layout()
                                                  : ssot::contiguous_rank2(src.shape()[0],
                                                                           src.shape()[1]),
                                 src.storage()),
                             k_device_cpu);
    write_linear(out, 0, read_linear(packed, 0));
    return out;
  }
  write_linear(out, 0, det_gauss(src));
  return out;
}

UniTensor inv_m(const UniTensor& value) {
  if (value.rank() != 2 && !value.is_blockform()) {
    if (value.rank() < 2) throw error("inv_m requires a rank-2 input.");
  }
  UniTensor out = value.clone();
  if (!out.is_contiguous()) out.contiguous_();
  if (is_int_or_bool(out.dtype()) || out.dtype() == ssot::Dtype::Bool) {
    out = out.astype(ssot::Dtype::Float64);
  }
  out.inv_m_();
  return out;
}

void inv_m_(UniTensor& value) { value.inv_m_(); }

UniTensor inv(const UniTensor& value, double clip) { return value.inv(clip); }
UniTensor& inv_(UniTensor& value, double clip) { return value.inv_(clip); }
UniTensor conj(const UniTensor& value) { return value.conj(); }
UniTensor& conj_(UniTensor& value) { return value.conj_(); }
UniTensor exp(const UniTensor& value) {
  UniTensor out = value.clone();
  out.exp_();
  return out;
}
UniTensor& exp_(UniTensor& value) { return value.exp_(); }

UniTensor expf(const UniTensor& value) {
  UniTensor out = value.clone();
  expf_(out);
  return out;
}

UniTensor& expf_(UniTensor& value) {
  if (value.dtype() == ssot::Dtype::Complex128) value = value.astype(ssot::Dtype::Complex64);
  else if (value.dtype() != ssot::Dtype::Float32 && value.dtype() != ssot::Dtype::Complex64) {
    value = value.astype(ssot::Dtype::Float32);
  }
  return value.exp_();
}

UniTensor pow(const UniTensor& value, double exponent) { return value.pow(exponent); }
UniTensor pow(const UniTensor& value, const Scalar& exponent) { return value.pow(exponent.real()); }
UniTensor& pow_(UniTensor& value, double exponent) { return value.pow_(exponent); }
UniTensor& pow_(UniTensor& value, const Scalar& exponent) { return value.pow_(exponent.real()); }
UniTensor abs(const UniTensor& value) {
  UniTensor out = value.clone();
  out.abs_();
  return out;
}
UniTensor& abs_(UniTensor& value) { return value.abs_(); }

UniTensor norm_tensor(const UniTensor& value) {
  if (value.is_blockform() || value.is_tag()) return value.norm_tensor();
  UniTensor out;
  ssot::Dtype dt = value.dtype();
  if (is_int_or_bool(dt)) dt = ssot::Dtype::Float64;
  out.init({}, dt, value.device(), true);
  write_linear(out, 0, static_cast<double>(value.norm()));
  return out;
}

Scalar norm(const UniTensor& value) { return value.norm(); }

UniTensor trace(const UniTensor& value, std::int64_t a, std::int64_t b) {
  if (value.dtype() == ssot::Dtype::Bool) throw error("trace rejects Bool.");
  if (value.is_blockform() || value.is_tag()) {
    if (value.rank() == 2 && a == 0 && b == 1) return value.trace();
    return value.trace(a, b);
  }
  if (value.rank() < 2) throw error("trace requires rank at least 2.");
  if (value.rank() == 2 && a == 0 && b == 1) return value.trace();
  return value.trace(a, b);
}

UniTensor trace(const UniTensor& value, const std::string& a, const std::string& b) {
  return value.trace(a, b);
}

UniTensor min(const UniTensor& value) {
  if (value.is_void() || value.size() == 0) throw error("min requires a nonempty container.");
  UniTensor out;
  out.init({}, value.dtype(), value.device(), true);
  double best = read_linear(value, 0);
  std::uint64_t best_i = 0;
  for (std::uint64_t i = 1; i < value.size(); ++i) {
    const double v = read_linear(value, i);
    if (v < best) {
      best = v;
      best_i = i;
    }
  }
  write_linear(out, 0, read_linear(value, best_i));
  if (value.dtype() == ssot::Dtype::Float64) static_cast<double*>(out.storage())[0] = best;
  return out;
}

UniTensor max(const UniTensor& value) {
  if (value.is_void() || value.size() == 0) throw error("max requires a nonempty container.");
  UniTensor out;
  out.init({}, value.dtype(), value.device(), true);
  double best = read_linear(value, 0);
  for (std::uint64_t i = 1; i < value.size(); ++i) {
    const double v = read_linear(value, i);
    if (v > best) best = v;
  }
  write_linear(out, 0, best);
  return out;
}

UniTensor sum(const UniTensor& value) {
  if (value.is_void()) throw error("sum rejects void input.");
  if (value.dtype() == ssot::Dtype::Bool) throw error("sum rejects Bool.");
  UniTensor out;
  out.init({}, value.dtype(), value.device(), true);
  if (value.size() == 0) return out;
  double acc = 0.0;
  for (std::uint64_t i = 0; i < value.size(); ++i) acc += read_linear(value, i);
  write_linear(out, 0, acc);
  return out;
}

}  // namespace linalg_hub
}  // namespace cytnx
