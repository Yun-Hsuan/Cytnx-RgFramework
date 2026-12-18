#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp"
#include <cstring>

namespace cytnx { namespace conn_modeling_planner {

ssot::ErrorCode adapt_forward_cold(const ssot::OpRequestSpec& req,
                                   ssot::ColdPlanResult* out,
                                   std::shared_ptr<void>* keep_alive_out) {
  return planner::run_cold(req, out, keep_alive_out);
}

void* acquire_scratch(const std::shared_ptr<void>& keep_alive, std::uint64_t nbytes) {
  return planner::acquire_scratch(keep_alive, nbytes);
}

ssot::ErrorCode allocate_owned(std::uint64_t nbytes, bool zero_fill,
                               ssot::ArenaLease* lease,
                               std::shared_ptr<void>* keep_alive_out) {
  if (!lease || !keep_alive_out) return ssot::ErrorCode::Internal;
  ssot::OpRequestSpec req{};
  req.dtype_out = ssot::Dtype::Float64;
  req.nbytes_out = nbytes == 0 ? 1 : nbytes;
  req.has_op_kind_seed = true;
  req.op_kind_seed = ssot::OpKind::Permute;
  ssot::ColdPlanResult cold{};
  const ssot::ErrorCode ec = planner::run_cold(req, &cold, keep_alive_out);
  if (ec != ssot::ErrorCode::Ok) return ec;
  *lease = cold.lease;
  if (nbytes == 0) {
    lease->nbytes = 0;
  }
  if (zero_fill && lease->data != nullptr && lease->nbytes > 0) {
    std::memset(lease->data, 0, static_cast<std::size_t>(lease->nbytes));
  }
  return ssot::ErrorCode::Ok;
}

}}  // namespace cytnx::conn_modeling_planner
