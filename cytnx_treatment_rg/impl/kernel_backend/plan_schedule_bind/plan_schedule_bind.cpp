#include "impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.hpp"
namespace cytnx { namespace kernel {

ssot::ErrorCode bind_schedule(const ssot::OpRequestSpec& req,
                              ssot::KernelScheduleSpec* out,
                              const ssot::KernelScheduleSpec* cold_sched) {
  (void)req;
  if (!out || !cold_sched) return ssot::ErrorCode::Invalid;
  *out = *cold_sched;
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::kernel
