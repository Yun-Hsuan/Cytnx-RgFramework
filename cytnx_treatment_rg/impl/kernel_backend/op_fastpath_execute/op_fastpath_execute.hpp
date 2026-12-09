#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode execute(const ssot::KernelScheduleSpec& sched,
                        const ssot::OpRequestSpec& req,
                        const ssot::ArenaLease& lease);
}}  // namespace cytnx::kernel
