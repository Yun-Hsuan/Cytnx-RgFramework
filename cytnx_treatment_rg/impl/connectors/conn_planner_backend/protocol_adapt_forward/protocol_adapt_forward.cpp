#include "impl/connectors/conn_planner_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp"

namespace cytnx { namespace conn_planner_backend {

ssot::ErrorCode adapt_forward_bind(const ssot::OpRequestSpec& req,
                                   ssot::KernelScheduleSpec* sched) {
  return kernel::dispatch_bind(req, sched);
}

}}  // namespace cytnx::conn_planner_backend
