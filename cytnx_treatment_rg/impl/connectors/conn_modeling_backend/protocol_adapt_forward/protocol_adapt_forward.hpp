#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp"
namespace cytnx { namespace conn_modeling_backend {
inline ssot::ErrorCode adapt_forward_hot(const ssot::OpRequestSpec& req,
                                         const ssot::ArenaLease& lease) {
  return kernel::dispatch_execute(req, lease);
}
}}  // namespace cytnx::conn_modeling_backend
