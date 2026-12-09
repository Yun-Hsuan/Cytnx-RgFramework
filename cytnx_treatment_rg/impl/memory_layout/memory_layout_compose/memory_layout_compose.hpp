#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
namespace cytnx { namespace memory {
ssot::ErrorCode materialize(const ssot::MemoryArenaPlan& plan,
                            WorkspacePool& pool, ssot::ArenaLease* lease);
ssot::ErrorCode materialize_zero(const ssot::MemoryArenaPlan& plan,
                                 WorkspacePool& pool, ssot::ArenaLease* lease);
}}  // namespace cytnx::memory
