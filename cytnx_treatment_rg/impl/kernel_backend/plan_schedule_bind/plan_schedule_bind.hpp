#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode bind_schedule(const ssot::OpRequestSpec& req,
                              ssot::KernelScheduleSpec* out);
}}  // namespace cytnx::kernel
