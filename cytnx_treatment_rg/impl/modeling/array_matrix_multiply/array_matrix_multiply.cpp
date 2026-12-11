#include "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
#include "impl/modeling/dtype_promote_resolve/dtype_promote_resolve.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include <cstring>

namespace cytnx { namespace modeling {

MatmulOwnedResult matmul_owned(const ssot::OpRequestSpec& req_in) {
  MatmulOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  out.view = ssot::DenseBufferView{};

  ssot::OpRequestSpec req = req_in;
  out.code = resolve_out(req.dtype_a, req.dtype_b, &req.dtype_out);
  if (out.code != ssot::ErrorCode::Ok) return out;
  if (req.layout_a.dims[1] != req.layout_b.dims[0]) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }
  req.layout_out = cytnx::ssot::contiguous_rank2(req.layout_a.dims[0], req.layout_b.dims[1]);
  req.layout_out.row_major = true;

  ssot::ColdPlanResult cold{};
  req.has_op_kind_seed = true;
  req.op_kind_seed = ssot::OpKind::Matmul;
  out.code = conn_modeling_planner::adapt_forward_cold(req, &cold, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;

  out.view.dtype = cold.req.dtype_out;
  out.view.layout = cold.req.layout_out;
  out.view.buffer = ssot::BufferHandle{cold.lease.id, cold.lease.data,
                                       cold.lease.nbytes};

  const bool zero_ext = cold.req.layout_a.dims[0] == 0 || cold.req.layout_a.dims[1] == 0 ||
                        cold.req.layout_b.dims[0] == 0 || cold.req.layout_b.dims[1] == 0;
  if (zero_ext) {
    out.code = ssot::ErrorCode::Ok;
    return out;
  }

  out.code = conn_modeling_backend::adapt_forward_hot(cold.req, cold.lease,
                                                     cold.schedule);
  return out;
}

ssot::ErrorCode matmul(const ssot::OpRequestSpec& req_in) {
  MatmulOwnedResult owned = matmul_owned(req_in);
  if (owned.code != ssot::ErrorCode::Ok) return owned.code;
  if (req_in.out != nullptr && owned.view.buffer.data != nullptr &&
      owned.view.buffer.nbytes > 0) {
    std::memcpy(req_in.out, owned.view.buffer.data,
                static_cast<std::size_t>(owned.view.buffer.nbytes));
  }
  return owned.code;
}

}}  // namespace cytnx::modeling
