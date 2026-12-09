#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp"

namespace cytnx { namespace conn_modeling_planner {

ssot::ErrorCode adapt_forward_cold(const ssot::OpRequestSpec& req,
                                   ssot::ColdPlanResult* out,
                                   std::shared_ptr<void>* keep_alive_out) {
  return planner::run_cold(req, out, keep_alive_out);
}

}}  // namespace cytnx::conn_modeling_planner
