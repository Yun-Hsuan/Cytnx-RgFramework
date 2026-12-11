#include "impl/modeling/array_invm_operate/array_invm_operate.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"

namespace cytnx { namespace modeling {

InvmOwnedResult invm_owned(const ssot::OpRequestSpec& req_in) {
  InvmOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  out.view = ssot::DenseBufferView{};
  ssot::OpRequestSpec req = req_in;
  if (req.layout_a.dims[0] == 0 || req.layout_a.dims[0] != req.layout_a.dims[1]) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }
  if (!req.a) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  if (req.dtype_a != ssot::Dtype::Float32 && req.dtype_a != ssot::Dtype::Float64 &&
      req.dtype_a != ssot::Dtype::Complex64 &&
      req.dtype_a != ssot::Dtype::Complex128) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  req.dtype_b = req.dtype_a;
  req.dtype_out = req.dtype_a;
  req.layout_b = req.layout_a;
  req.b = req.a;
  req.layout_out = req.layout_a;
  req.layout_out.row_major = true;

  ssot::ColdPlanResult cold{};
  req.has_op_kind_seed = true;
  req.op_kind_seed = ssot::OpKind::InvM;
  out.code = conn_modeling_planner::adapt_forward_cold(req, &cold, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;

  cold.schedule.op_kind = ssot::OpKind::InvM;
  cold.schedule.use_blas = true;
  cold.schedule.exec_dtype = req.dtype_out;

  out.view.dtype = cold.req.dtype_out;
  out.view.layout = cold.req.layout_out;
  out.view.buffer = ssot::BufferHandle{cold.lease.id, cold.lease.data,
                                       cold.lease.nbytes};

  out.code = conn_modeling_backend::adapt_forward_hot(cold.req, cold.lease,
                                                     cold.schedule);
  return out;
}

}}  // namespace cytnx::modeling
