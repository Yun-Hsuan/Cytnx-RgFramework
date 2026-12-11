#pragma once
#include <cstring>
#include "impl/memory_layout/layout_format_contract/layout_format_contract.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
#include "impl/memory_layout/arena_lease_issue/arena_lease_issue.hpp"
namespace cytnx { namespace memory {
inline ssot::ArenaLease host_allocate(WorkspacePool& pool,
                                      const ssot::RankNLayout& layout,
                                      ssot::Dtype dt, std::uint64_t id) {
  std::uint64_t nbytes = 0;
  if (nbytes_of(layout, dt, &nbytes) != ssot::ErrorCode::Ok) {
    return ssot::ArenaLease{};
  }
  return issue_lease(pool, nbytes, id);
}

// Cold zero-fill for zero-extent additive identity (no hot BLAS).
inline void zero_fill_lease(const ssot::ArenaLease& lease) {
  if (lease.data != nullptr && lease.nbytes > 0) {
    std::memset(lease.data, 0, static_cast<std::size_t>(lease.nbytes));
  }
}
}}  // namespace cytnx::memory
