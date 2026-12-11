#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp"
#include "impl/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.hpp"
namespace cytnx { namespace conn_modeling_backend {
ssot::ErrorCode adapt_forward_hot(const ssot::OpRequestSpec& req,
                                  const ssot::ArenaLease& lease,
                                  const ssot::KernelScheduleSpec& cold_sched) {
  return kernel::dispatch_execute(req, lease, &cold_sched);
}
ssot::ErrorCode stev_tridiag_f64(double* diag, double* sub, std::size_t k,
                                 double* z, bool want_vec) {
  return kernel::stev_f64(diag, sub, k, z, want_vec);
}
}}  // namespace cytnx::conn_modeling_backend
