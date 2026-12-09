#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp"
namespace cytnx { namespace conn_modeling_planner {
inline ssot::ErrorCode adapt_forward_cold(const ssot::OpRequestSpec& req,
                                          planner::ColdPlanResult* out) {
  return planner::run_cold(req, out);
}
}}  // namespace cytnx::conn_modeling_planner
