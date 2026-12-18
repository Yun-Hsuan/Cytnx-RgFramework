#include "impl/modeling/array_gesvd_operate/array_gesvd_operate.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"

#include <algorithm>
#include <cstdint>
namespace cytnx { namespace modeling {
namespace {
struct Hold {
  std::shared_ptr<void> cold;
  std::uint8_t* buf = nullptr;
};
std::size_t esize(ssot::Dtype dt) { return ssot::dtype_nbytes(dt); }
std::size_t ssize(ssot::Dtype dt) {
  return (dt == ssot::Dtype::Float32 || dt == ssot::Dtype::Complex64) ? 4 : 8;
}
}  // namespace
GesvdOwnedResult gesvd_owned(const ssot::OpRequestSpec& req_in, bool economy) {
  GesvdOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  ssot::OpRequestSpec req = req_in;
  if (!req.a || req.layout_a.dims[0] == 0 || req.layout_a.dims[1] == 0) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }
  if (req.dtype_a != ssot::Dtype::Float32 && req.dtype_a != ssot::Dtype::Float64 &&
      req.dtype_a != ssot::Dtype::Complex64 &&
      req.dtype_a != ssot::Dtype::Complex128) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  const std::size_t m = req.layout_a.dims[0];
  const std::size_t n = req.layout_a.dims[1];
  const std::size_t k = std::min(m, n);
  const std::size_t ucols = economy ? k : m;
  const std::size_t vrows = economy ? k : n;
  req.dtype_b = req.dtype_a;
  req.dtype_out = req.dtype_a;
  req.layout_b = req.layout_a;
  req.b = req.a;
  req.layout_out = cytnx::ssot::contiguous_rank2(1, 1);
  req.layout_out.row_major = true;
  ssot::ColdPlanResult cold{};
  req.has_op_kind_seed = true;
  req.op_kind_seed = ssot::OpKind::Gesvd;
  out.code = conn_modeling_planner::adapt_forward_cold(req, &cold, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  auto hold = std::make_shared<Hold>();
  hold->cold = out.keep_alive;
  const std::size_t eu = esize(req.dtype_a);
  const std::size_t es = ssize(req.dtype_a);
  const std::size_t off_u = 0;
  const std::size_t off_s = off_u + m * ucols * eu;
  const std::size_t off_vt = off_s + k * es;
  hold->buf = static_cast<std::uint8_t*>(conn_modeling_planner::acquire_scratch(hold->cold, off_vt + vrows * n * eu));
  if (hold->buf == nullptr && (off_vt + vrows * n * eu) > 0) { out.code = ssot::ErrorCode::Internal; return out; }
  out.keep_alive = hold;
  cold.schedule.op_kind = ssot::OpKind::Gesvd;
  cold.schedule.use_blas = true;
  cold.schedule.exec_dtype = req.dtype_a;
  cold.schedule.economy = economy;
  cold.schedule.compute_uv = true;
  cold.schedule.decomp.u = hold->buf + off_u;
  cold.schedule.decomp.s = hold->buf + off_s;
  cold.schedule.decomp.vt = hold->buf + off_vt;
  cold.schedule.decomp.layout_u = ssot::contiguous_rank2(m, ucols);
  cold.schedule.decomp.layout_s = ssot::contiguous_rank2(1, k);
  cold.schedule.decomp.layout_vt = ssot::contiguous_rank2(vrows, n);
  out.u = ssot::DenseBufferView{req.dtype_a, cold.schedule.decomp.layout_u,
    ssot::BufferHandle{cold.lease.id, cold.schedule.decomp.u, m * ucols * eu}};
  out.s = ssot::DenseBufferView{
    (req.dtype_a == ssot::Dtype::Float32 || req.dtype_a == ssot::Dtype::Complex64)
      ? ssot::Dtype::Float32 : ssot::Dtype::Float64,
    cold.schedule.decomp.layout_s,
    ssot::BufferHandle{cold.lease.id, cold.schedule.decomp.s, k * es}};
  out.vt = ssot::DenseBufferView{req.dtype_a, cold.schedule.decomp.layout_vt,
    ssot::BufferHandle{cold.lease.id, cold.schedule.decomp.vt, vrows * n * eu}};
  out.code = conn_modeling_backend::adapt_forward_hot(cold.req, cold.lease, cold.schedule);
  return out;
}

}}  // namespace cytnx::modeling
