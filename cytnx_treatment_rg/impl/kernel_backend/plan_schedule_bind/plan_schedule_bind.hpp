#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
// When cold_sched is non-null, preserve its vendor_kind (strategy closed loop).
ssot::ErrorCode bind_schedule(const ssot::OpRequestSpec& req,
                              ssot::KernelScheduleSpec* out,
                              const ssot::KernelScheduleSpec* cold_sched = nullptr);
}}  // namespace cytnx::kernel
