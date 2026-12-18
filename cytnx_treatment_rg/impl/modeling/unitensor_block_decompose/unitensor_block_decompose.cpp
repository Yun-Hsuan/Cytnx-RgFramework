#include "impl/modeling/unitensor_block_decompose/unitensor_block_decompose.hpp"
#include "impl/modeling/array_svd_operate/array_svd_operate.hpp"
#include "impl/modeling/array_eigh_operate/array_eigh_operate.hpp"
#include "impl/modeling/array_sv_truncate/array_sv_truncate.hpp"
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include <vector>
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"

namespace cytnx {
namespace modeling {
namespace unitensor_block_decompose {
namespace {

DecomposeSvdResult svd_fail(ssot::ErrorCode code) {
  DecomposeSvdResult out{};
  out.code = code;
  return out;
}

DecomposeEighResult eigh_fail(ssot::ErrorCode code) {
  DecomposeEighResult out{};
  out.code = code;
  return out;
}

bool require_dense_f64_matrix(const ssot::TensorMeta& in, const void* data,
                              std::uint64_t nbytes, bool square,
                              ssot::ErrorCode* code, std::uint64_t* rows,
                              std::uint64_t* cols) {
  if (in.dtype != ssot::Dtype::Float64) {
    *code = ssot::ErrorCode::Dtype;
    return false;
  }
  if (!data || in.n_bonds != 2) {
    *code = ssot::ErrorCode::Invalid;
    return false;
  }
  *rows = in.bonds[0].dim;
  *cols = in.bonds[1].dim;
  if (*rows == 0 || *cols == 0) {
    *code = ssot::ErrorCode::Extent;
    return false;
  }
  if (square && *rows != *cols) {
    *code = ssot::ErrorCode::Extent;
    return false;
  }
  if (nbytes != (*rows) * (*cols) * sizeof(double)) {
    *code = ssot::ErrorCode::Extent;
    return false;
  }
  *code = ssot::ErrorCode::Ok;
  return true;
}

ssot::TensorMeta meta_matrix(std::uint64_t r, std::uint64_t c) {
  ssot::TensorMeta m{};
  m.dtype = ssot::Dtype::Float64;
  m.n_bonds = 2;
  m.n_labels = 0;
  m.rowrank = 1;
  m.is_diag = false;
  m.bonds[0] = {ssot::BondDir::Regular, ssot::SymmetryKind::None, r, false};
  m.bonds[1] = {ssot::BondDir::Regular, ssot::SymmetryKind::None, c, false};
  return m;
}

ssot::TensorMeta meta_vector(std::uint64_t n) {
  ssot::TensorMeta m{};
  m.dtype = ssot::Dtype::Float64;
  m.n_bonds = 1;
  m.n_labels = 0;
  m.rowrank = 0;
  m.is_diag = false;
  m.bonds[0] = {ssot::BondDir::Regular, ssot::SymmetryKind::None, n, false};
  return m;
}

}  // namespace

DecomposeSvdResult svd_owned_ut(const ssot::TensorMeta& in, const void* data,
                                std::uint64_t nbytes, bool economy) {
  ssot::ErrorCode ec = ssot::ErrorCode::Invalid;
  std::uint64_t rows = 0;
  std::uint64_t cols = 0;
  if (!require_dense_f64_matrix(in, data, nbytes, false, &ec, &rows, &cols)) {
    return svd_fail(ec);
  }

  ssot::OpRequestSpec req{};
  req.dtype_a = ssot::Dtype::Float64;
  req.layout_a = ssot::contiguous_rank2(rows, cols);
  req.a = data;

  const SvdOwnedResult raw = svd_owned(req, economy);
  if (raw.code != ssot::ErrorCode::Ok) return svd_fail(raw.code);

  DecomposeSvdResult out{};
  out.code = ssot::ErrorCode::Ok;
  out.u = raw.u;
  out.s = raw.s;
  out.vt = raw.vt;
  out.keep_alive = raw.keep_alive;
  out.u_meta = meta_matrix(raw.u.layout.dims[0], raw.u.layout.dims[1]);
  out.s_meta = meta_vector(raw.s.layout.dims[1]);
  out.vt_meta = meta_matrix(raw.vt.layout.dims[0], raw.vt.layout.dims[1]);
  return out;
}

DecomposeSvdResult svd_truncate_owned_ut(const ssot::TensorMeta& in,
                                         const void* data, std::uint64_t nbytes,
                                         std::uint64_t chi, bool economy) {
  DecomposeSvdResult full = svd_owned_ut(in, data, nbytes, economy);
  if (full.code != ssot::ErrorCode::Ok) return full;
  if (chi == 0) return svd_fail(ssot::ErrorCode::Invalid);

  auto* s_ptr = static_cast<double*>(full.s.buffer.data);
  const std::size_t n_s = full.s.layout.dims[1];
  std::uint64_t kept = 0;
  const ssot::ErrorCode tc = sv_keep_chi(s_ptr, n_s, chi, &kept);
  if (tc != ssot::ErrorCode::Ok) return svd_fail(tc);
  if (kept == 0) return svd_fail(ssot::ErrorCode::Invalid);

  const std::uint64_t m = full.u.layout.dims[0];
  const std::uint64_t k = full.u.layout.dims[1];
  const std::uint64_t n = full.vt.layout.dims[1];
  if (k != n_s || full.vt.layout.dims[0] != k) return svd_fail(ssot::ErrorCode::Extent);

  struct Hold {
    std::shared_ptr<void> parent;
    std::shared_ptr<void> arena;
  };
  auto hold = std::make_shared<Hold>();
  hold->parent = full.keep_alive;
  ssot::ArenaLease lease{};
  const std::uint64_t alloc_nbytes = (m * kept + kept + kept * n) * sizeof(double);
  {
    const ssot::ErrorCode aec =
        conn_modeling_planner::allocate_owned(alloc_nbytes, false, &lease, &hold->arena);
    if (aec != ssot::ErrorCode::Ok) return svd_fail(aec);
  }

  const auto* u_src = static_cast<const double*>(full.u.buffer.data);
  const auto* vt_src = static_cast<const double*>(full.vt.buffer.data);
  double* u_dst = static_cast<double*>(lease.data);
  double* s_dst = u_dst + static_cast<std::size_t>(m * kept);
  double* vt_dst = s_dst + static_cast<std::size_t>(kept);

  for (std::uint64_t c = 0; c < kept; ++c) {
    for (std::uint64_t r = 0; r < m; ++r) {
      u_dst[r * kept + c] = u_src[r * k + c];
    }
  }
  for (std::uint64_t i = 0; i < kept; ++i) s_dst[i] = s_ptr[i];
  for (std::uint64_t r = 0; r < kept; ++r) {
    for (std::uint64_t c = 0; c < n; ++c) {
      vt_dst[r * n + c] = vt_src[r * n + c];
    }
  }

  DecomposeSvdResult out{};
  out.code = ssot::ErrorCode::Ok;
  out.keep_alive = hold;
  out.u_meta = meta_matrix(m, kept);
  out.s_meta = meta_vector(kept);
  out.s_meta.is_diag = true;
  out.vt_meta = meta_matrix(kept, n);
  out.u = ssot::DenseBufferView{
      ssot::Dtype::Float64, ssot::contiguous_rank2(m, kept),
      ssot::BufferHandle{lease.id, u_dst, m * kept * sizeof(double)}};
  out.s = ssot::DenseBufferView{
      ssot::Dtype::Float64, ssot::contiguous_rank2(1, kept),
      ssot::BufferHandle{lease.id, s_dst, kept * sizeof(double)}};
  out.vt = ssot::DenseBufferView{
      ssot::Dtype::Float64, ssot::contiguous_rank2(kept, n),
      ssot::BufferHandle{lease.id, vt_dst, kept * n * sizeof(double)}};
  return out;
}

DecomposeEighResult eigh_owned_ut(const ssot::TensorMeta& in, const void* data,
                                  std::uint64_t nbytes, bool compute_v) {
  ssot::ErrorCode ec = ssot::ErrorCode::Invalid;
  std::uint64_t rows = 0;
  std::uint64_t cols = 0;
  if (!require_dense_f64_matrix(in, data, nbytes, true, &ec, &rows, &cols)) {
    return eigh_fail(ec);
  }

  ssot::OpRequestSpec req{};
  req.dtype_a = ssot::Dtype::Float64;
  req.layout_a = ssot::contiguous_rank2(rows, cols);
  req.a = data;

  const EighOwnedResult raw = eigh_owned(req, compute_v);
  if (raw.code != ssot::ErrorCode::Ok) return eigh_fail(raw.code);

  DecomposeEighResult out{};
  out.code = ssot::ErrorCode::Ok;
  out.w = raw.w;
  out.v = raw.v;
  out.keep_alive = raw.keep_alive;
  out.w_meta = meta_vector(raw.w.layout.dims[1]);
  if (compute_v) {
    out.v_meta = meta_matrix(raw.v.layout.dims[0], raw.v.layout.dims[1]);
  }
  return out;
}

}  // namespace unitensor_block_decompose
}  // namespace modeling
}  // namespace cytnx
