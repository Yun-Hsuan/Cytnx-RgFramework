#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/memory_layout/memory_layout_compose/memory_layout_compose.hpp"
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
namespace cytnx { namespace conn_planner_memory {
inline ssot::ErrorCode adapt_forward_materialize(
    const ssot::MemoryArenaPlan& plan, memory::WorkspacePool& pool,
    ssot::ArenaLease* lease) {
  return memory::materialize(plan, pool, lease);
}

inline ssot::ErrorCode adapt_forward_materialize_zero(
    const ssot::MemoryArenaPlan& plan, memory::WorkspacePool& pool,
    ssot::ArenaLease* lease) {
  return memory::materialize_zero(plan, pool, lease);
}
}}  // namespace cytnx::conn_planner_memory
