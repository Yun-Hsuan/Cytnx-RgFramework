#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_handler_api.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode execute(const ssot::KernelScheduleSpec& sched,
                        const ssot::OpRequestSpec& req,
                        const ssot::ArenaLease& lease);
}}  // namespace cytnx::kernel
