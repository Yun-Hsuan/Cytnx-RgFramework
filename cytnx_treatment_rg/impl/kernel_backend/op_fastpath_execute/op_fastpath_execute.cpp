#include "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.hpp"
#include "impl/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_handler_api.hpp"

namespace cytnx {
namespace kernel {

ssot::ErrorCode execute(const ssot::KernelScheduleSpec& sched,
                        const ssot::OpRequestSpec& req,
                        const ssot::ArenaLease& lease) {
  return dispatch_fastpath(sched, req, lease);
}

}  // namespace kernel
}  // namespace cytnx
