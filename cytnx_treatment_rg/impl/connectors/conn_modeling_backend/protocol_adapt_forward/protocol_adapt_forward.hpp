#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace conn_modeling_backend {

ssot::ErrorCode adapt_forward_hot(const ssot::OpRequestSpec& req,
                                  const ssot::ArenaLease& lease,
                                  const ssot::KernelScheduleSpec& cold_sched);

// Existing connector forward of kernel::stev_f64. Modeling does not include
// the kernel header.
ssot::ErrorCode stev_tridiag_f64(double* diag, double* sub, std::size_t k,
                                 double* z, bool want_vec);

}}  // namespace cytnx::conn_modeling_backend
