#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp"
namespace cytnx { namespace conn_modeling_backend {
ssot::ErrorCode adapt_forward_hot(const ssot::OpRequestSpec& req,
                                  const ssot::ArenaLease& lease,
                                  const ssot::KernelScheduleSpec& cold_sched) {
  return kernel::dispatch_execute(req, lease, &cold_sched);
}
}}  // namespace cytnx::conn_modeling_backend
