#pragma once
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
namespace cytnx { namespace planner {
inline ssot::PlanHandle get_or_build(const ssot::OpRequestSpec& req) {
  (void)req;
  return ssot::PlanHandle{1};
}
}}  // namespace cytnx::planner
