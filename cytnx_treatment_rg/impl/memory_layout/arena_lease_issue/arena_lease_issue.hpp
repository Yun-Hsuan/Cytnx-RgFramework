#pragma once
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
namespace cytnx { namespace memory {
inline ssot::ArenaLease issue_lease(WorkspacePool& pool, std::uint64_t nbytes,
                                    std::uint64_t id) {
  ssot::ArenaLease lease{};
  lease.data = pool.acquire(nbytes);
  lease.nbytes = nbytes;
  lease.id = id;
  return lease;
}
}}  // namespace cytnx::memory
