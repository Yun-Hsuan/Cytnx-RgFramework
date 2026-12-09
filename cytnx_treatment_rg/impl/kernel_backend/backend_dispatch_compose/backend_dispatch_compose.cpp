#include "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp"
#include "impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.hpp"
#include "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode dispatch_bind(const ssot::OpRequestSpec& req,
                              ssot::KernelScheduleSpec* sched) {
  return bind_schedule(req, sched, nullptr);
}
ssot::ErrorCode dispatch_execute(const ssot::OpRequestSpec& req,
                                 const ssot::ArenaLease& lease,
                                 const ssot::KernelScheduleSpec* cold_sched) {
  ssot::KernelScheduleSpec sched{};
  const ssot::ErrorCode bc = bind_schedule(req, &sched, cold_sched);
  if (bc != ssot::ErrorCode::Ok) return bc;
  return execute(sched, req, lease);
}
}}  // namespace cytnx::kernel
