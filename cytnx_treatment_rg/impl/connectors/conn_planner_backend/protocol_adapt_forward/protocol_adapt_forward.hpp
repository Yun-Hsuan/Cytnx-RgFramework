#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp"
namespace cytnx { namespace conn_planner_backend {
inline ssot::ErrorCode adapt_forward_bind(const ssot::OpRequestSpec& req,
                                          ssot::KernelScheduleSpec* sched) {
  return kernel::dispatch_bind(req, sched);
}
}}  // namespace cytnx::conn_planner_backend
