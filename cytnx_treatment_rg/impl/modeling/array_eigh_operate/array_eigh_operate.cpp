#include "impl/modeling/array_eigh_operate/array_eigh_operate.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include <cstdint>
namespace cytnx { namespace modeling {
namespace {
struct Hold { std::shared_ptr<void> cold; std::uint8_t* buf = nullptr; };
std::size_t esize(ssot::Dtype dt) { return ssot::dtype_nbytes(dt); }
std::size_t wsize(ssot::Dtype dt) {
  return (dt == ssot::Dtype::Float32 || dt == ssot::Dtype::Complex64) ? 4 : 8;
}
}  // namespace
EighOwnedResult eigh_owned(const ssot::OpRequestSpec& req_in, bool compute_v) {
  EighOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  ssot::OpRequestSpec req = req_in;
  if (!req.a || req.layout_a.dims[0] == 0 || req.layout_a.dims[0] != req.layout_a.dims[1]) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }
  if (req.dtype_a != ssot::Dtype::Float32 && req.dtype_a != ssot::Dtype::Float64 &&
      req.dtype_a != ssot::Dtype::Complex64 && req.dtype_a != ssot::Dtype::Complex128) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  const std::size_t n = req.layout_a.dims[0];
  req.dtype_b = req.dtype_a; req.dtype_out = req.dtype_a;
  req.layout_b = req.layout_a; req.b = req.a; req.layout_out = req.layout_a;
  ssot::ColdPlanResult cold{};
  req.has_op_kind_seed = true;
  req.op_kind_seed = ssot::OpKind::Eigh;
  out.code = conn_modeling_planner::adapt_forward_cold(req, &cold, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  auto hold = std::make_shared<Hold>();
  hold->cold = out.keep_alive;
  const std::size_t ew = wsize(req.dtype_a);
  const std::size_t ev = esize(req.dtype_a);
  hold->buf = static_cast<std::uint8_t*>(conn_modeling_planner::acquire_scratch(hold->cold, n * ew + (compute_v ? n * n * ev : 0)));
  if (hold->buf == nullptr && (n * ew + (compute_v ? n * n * ev : 0)) > 0) { out.code = ssot::ErrorCode::Internal; return out; }
  out.keep_alive = hold;
  cold.schedule.op_kind = ssot::OpKind::Eigh;
  cold.schedule.use_blas = true;
  cold.schedule.exec_dtype = req.dtype_a;
  cold.schedule.compute_uv = compute_v;
  cold.schedule.decomp.w = hold->buf;
  cold.schedule.decomp.u = compute_v ? hold->buf + n * ew : nullptr;
  out.w = ssot::DenseBufferView{
    (req.dtype_a == ssot::Dtype::Float32 || req.dtype_a == ssot::Dtype::Complex64)
      ? ssot::Dtype::Float32 : ssot::Dtype::Float64,
    ssot::contiguous_rank2(1, n),
    ssot::BufferHandle{cold.lease.id, cold.schedule.decomp.w, n * ew}};
  if (compute_v) {
    out.v = ssot::DenseBufferView{req.dtype_a, ssot::contiguous_rank2(n, n),
      ssot::BufferHandle{cold.lease.id, cold.schedule.decomp.u, n * n * ev}};
  }
  out.code = conn_modeling_backend::adapt_forward_hot(cold.req, cold.lease, cold.schedule);
  return out;
}
}}  // namespace cytnx::modeling
