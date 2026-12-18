#include "impl/modeling/array_qr_operate/array_qr_operate.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include <algorithm>
#include <cstdint>
namespace cytnx { namespace modeling {
namespace {
struct Hold {
  std::shared_ptr<void> cold;
  std::uint8_t* extra = nullptr;
};
std::size_t nbytes(ssot::Dtype dt) { return ssot::dtype_nbytes(dt); }
}  // namespace
QrOwnedResult qr_owned(const ssot::OpRequestSpec& req_in) {
  QrOwnedResult out{};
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
  req.dtype_b = req.dtype_a;
  req.dtype_out = req.dtype_a;
  req.layout_b = req.layout_a;
  req.b = req.a;
  req.layout_out = cytnx::ssot::contiguous_rank2(m, k);
  req.layout_out.row_major = true;
  ssot::ColdPlanResult cold{};
  req.has_op_kind_seed = true;
  req.op_kind_seed = ssot::OpKind::Qr;
  out.code = conn_modeling_planner::adapt_forward_cold(req, &cold, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  auto hold = std::make_shared<Hold>();
  hold->cold = out.keep_alive;
  hold->extra = static_cast<std::uint8_t*>(conn_modeling_planner::acquire_scratch(hold->cold, k * n * nbytes(req.dtype_a)));
  if (hold->extra == nullptr && (k * n * nbytes(req.dtype_a)) > 0) { out.code = ssot::ErrorCode::Internal; return out; }
  out.keep_alive = hold;
  cold.schedule.op_kind = ssot::OpKind::Qr;
  cold.schedule.use_blas = true;
  cold.schedule.exec_dtype = req.dtype_out;
  cold.schedule.decomp.r = hold->extra;
  cold.schedule.decomp.layout_r = cytnx::ssot::contiguous_rank2(k, n);
  cold.schedule.decomp.layout_r.row_major = true;
  out.q.dtype = req.dtype_out;
  out.q.layout = cold.req.layout_out;
  out.q.buffer = ssot::BufferHandle{cold.lease.id, cold.lease.data, cold.lease.nbytes};
  out.r.dtype = req.dtype_out;
  out.r.layout = cold.schedule.decomp.layout_r;
  out.r.buffer = ssot::BufferHandle{cold.lease.id, hold->extra, k * n * nbytes(req.dtype_a)};
  out.code = conn_modeling_backend::adapt_forward_hot(cold.req, cold.lease, cold.schedule);
  return out;
}
}}  // namespace cytnx::modeling
