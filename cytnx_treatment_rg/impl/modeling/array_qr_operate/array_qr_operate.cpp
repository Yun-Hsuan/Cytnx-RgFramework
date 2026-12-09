#include "impl/modeling/array_qr_operate/array_qr_operate.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include <algorithm>
#include <cstdint>
namespace cytnx { namespace modeling {
namespace {
struct Hold {
  std::shared_ptr<void> cold;
  std::vector<std::uint8_t> extra;
};
std::size_t nbytes(ssot::Dtype dt) {
  switch (dt) {
    case ssot::Dtype::Float32: return 4;
    case ssot::Dtype::Float64: return 8;
    case ssot::Dtype::Complex64: return 8;
    case ssot::Dtype::Complex128: return 16;
    default: return 0;
  }
}
}  // namespace
QrOwnedResult qr_owned(const ssot::OpRequestSpec& req_in) {
  QrOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  ssot::OpRequestSpec req = req_in;
  if (!req.a || req.layout_a.rows == 0 || req.layout_a.cols == 0) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }
  if (req.dtype_a != ssot::Dtype::Float32 && req.dtype_a != ssot::Dtype::Float64 &&
      req.dtype_a != ssot::Dtype::Complex64 &&
      req.dtype_a != ssot::Dtype::Complex128) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  const std::size_t m = req.layout_a.rows;
  const std::size_t n = req.layout_a.cols;
  const std::size_t k = std::min(m, n);
  req.dtype_b = req.dtype_a;
  req.dtype_out = req.dtype_a;
  req.layout_b = req.layout_a;
  req.b = req.a;
  req.layout_out.rows = m;
  req.layout_out.cols = k;
  req.layout_out.row_major = true;
  ssot::ColdPlanResult cold{};
  out.code = conn_modeling_planner::adapt_forward_cold(req, &cold, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  auto hold = std::make_shared<Hold>();
  hold->cold = out.keep_alive;
  hold->extra.resize(k * n * nbytes(req.dtype_a));
  out.keep_alive = hold;
  cold.schedule.op_kind = ssot::OpKind::Qr;
  cold.schedule.vendor_kind = ssot::VendorKind::OpenBlas;
  cold.schedule.use_blas = true;
  cold.schedule.exec_dtype = req.dtype_out;
  cold.schedule.decomp.r = hold->extra.data();
  cold.schedule.decomp.layout_r.rows = k;
  cold.schedule.decomp.layout_r.cols = n;
  cold.schedule.decomp.layout_r.row_major = true;
  out.q.dtype = req.dtype_out;
  out.q.layout = cold.req.layout_out;
  out.q.buffer = ssot::BufferHandle{cold.lease.id, cold.lease.data, cold.lease.nbytes};
  out.r.dtype = req.dtype_out;
  out.r.layout = cold.schedule.decomp.layout_r;
  out.r.buffer = ssot::BufferHandle{0, hold->extra.data(), hold->extra.size()};
  out.code = conn_modeling_backend::adapt_forward_hot(cold.req, cold.lease, cold.schedule);
  return out;
}
}}  // namespace cytnx::modeling
