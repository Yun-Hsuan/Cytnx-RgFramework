#include "impl/modeling/array_lstsq_operate/array_lstsq_operate.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include <algorithm>
#include <cstdint>
namespace cytnx { namespace modeling {
namespace {
struct Hold { std::shared_ptr<void> cold; std::uint8_t* sbuf = nullptr; };
std::size_t ssize(ssot::Dtype dt) {
  return (dt == ssot::Dtype::Float32 || dt == ssot::Dtype::Complex64) ? 4 : 8;
}
}  // namespace
LstsqOwnedResult lstsq_owned(const ssot::OpRequestSpec& req_in) {
  LstsqOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  out.rank = 0;
  ssot::OpRequestSpec req = req_in;
  if (!req.a || !req.b || req.layout_a.dims[0] == 0 || req.layout_a.dims[1] == 0) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }
  if (req.dtype_a != ssot::Dtype::Float32 && req.dtype_a != ssot::Dtype::Float64 &&
      req.dtype_a != ssot::Dtype::Complex64 && req.dtype_a != ssot::Dtype::Complex128) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  const std::size_t m = req.layout_a.dims[0];
  const std::size_t n = req.layout_a.dims[1];
  const std::size_t nrhs = req.layout_b.dims[1] == 0 ? 1 : req.layout_b.dims[1];
  const std::size_t k = std::min(m, n);
  req.dtype_out = req.dtype_a;
  req.layout_out = cytnx::ssot::contiguous_rank2(n, nrhs);
  req.layout_out.row_major = true;
  ssot::ColdPlanResult cold{};
  req.has_op_kind_seed = true;
  req.op_kind_seed = ssot::OpKind::Lstsq;
  out.code = conn_modeling_planner::adapt_forward_cold(req, &cold, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  auto hold = std::make_shared<Hold>();
  hold->cold = out.keep_alive;
  hold->sbuf = static_cast<std::uint8_t*>(conn_modeling_planner::acquire_scratch(hold->cold, k * ssize(req.dtype_a)));
  if (hold->sbuf == nullptr && (k * ssize(req.dtype_a)) > 0) { out.code = ssot::ErrorCode::Internal; return out; }
  out.keep_alive = hold;
  cold.schedule.op_kind = ssot::OpKind::Lstsq;
  cold.schedule.use_blas = true;
  cold.schedule.exec_dtype = req.dtype_a;
  cold.schedule.decomp.s = hold->sbuf;
  out.x = ssot::DenseBufferView{req.dtype_a, cold.req.layout_out,
    ssot::BufferHandle{cold.lease.id, cold.lease.data, cold.lease.nbytes}};
  out.s = ssot::DenseBufferView{
    (req.dtype_a == ssot::Dtype::Float32 || req.dtype_a == ssot::Dtype::Complex64)
      ? ssot::Dtype::Float32 : ssot::Dtype::Float64,
    ssot::contiguous_rank2(1, k),
    ssot::BufferHandle{cold.lease.id, hold->sbuf, k * ssize(req.dtype_a)}};
  out.code = conn_modeling_backend::adapt_forward_hot(cold.req, cold.lease, cold.schedule);
  return out;
}
}}  // namespace cytnx::modeling
