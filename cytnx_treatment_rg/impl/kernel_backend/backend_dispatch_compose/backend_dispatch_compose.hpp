#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode dispatch_execute(const ssot::OpRequestSpec& req,
                                 const ssot::ArenaLease& lease);
ssot::ErrorCode dispatch_bind(const ssot::OpRequestSpec& req,
                              ssot::KernelScheduleSpec* sched);
}}  // namespace cytnx::kernel
