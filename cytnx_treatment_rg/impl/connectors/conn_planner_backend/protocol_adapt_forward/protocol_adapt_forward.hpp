#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace conn_planner_backend {

ssot::ErrorCode adapt_forward_bind(const ssot::OpRequestSpec& req,
                                   ssot::KernelScheduleSpec* sched);

}}  // namespace cytnx::conn_planner_backend
