#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace planner {
struct ColdPlanResult {
  ssot::PlanHandle handle;
  ssot::MemoryArenaPlan arena;
  ssot::KernelScheduleSpec schedule;
  ssot::OpRequestSpec req;
};
ssot::ErrorCode run_cold(const ssot::OpRequestSpec& req, ColdPlanResult* out);
}}  // namespace cytnx::planner
