#pragma once
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
// Cold-once lease is passed by value/DTO; no extra adapt body in Slice-2.
namespace cytnx { namespace conn_memory_backend {
inline ssot::ArenaLease adapt_forward_lease(const ssot::ArenaLease& lease) {
  return lease;
}
}}  // namespace cytnx::conn_memory_backend
