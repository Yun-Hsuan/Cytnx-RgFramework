#include "impl/modeling/array_det_operate/array_det_operate.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"

namespace cytnx { namespace modeling {

DetOwnedResult det_owned(const ssot::OpRequestSpec& req_in) {
  DetOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  out.view = ssot::DenseBufferView{};

  ssot::OpRequestSpec req = req_in;
  if (req.dtype_a != ssot::Dtype::Float64) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  if (req.layout_a.dims[0] == 0 || req.layout_a.dims[0] != req.layout_a.dims[1]) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }
  if (!req.a) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }

  // Satisfy cold Matmul-shaped pipeline: dummy B matches A extents.
  req.dtype_b = req.dtype_a;
  req.dtype_out = ssot::Dtype::Float64;
  req.layout_b = req.layout_a;
  req.b = req.a;
  req.layout_out = cytnx::ssot::contiguous_rank2(1, 1);
  req.layout_out.row_major = true;

  ssot::ColdPlanResult cold{};
  req.has_op_kind_seed = true;
  req.op_kind_seed = ssot::OpKind::Det;
  out.code = conn_modeling_planner::adapt_forward_cold(req, &cold, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;

  cold.schedule.op_kind = ssot::OpKind::Det;
  cold.schedule.use_blas = true;
  cold.schedule.exec_dtype = ssot::Dtype::Float64;

  out.view.dtype = ssot::Dtype::Float64;
  out.view.layout = cold.req.layout_out;
  out.view.buffer = ssot::BufferHandle{cold.lease.id, cold.lease.data,
                                       cold.lease.nbytes};

  out.code = conn_modeling_backend::adapt_forward_hot(cold.req, cold.lease,
                                                     cold.schedule);
  return out;
}

}}  // namespace cytnx::modeling
