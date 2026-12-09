#include "impl/memory_layout/memory_layout_compose/memory_layout_compose.hpp"
#include "impl/memory_layout/memory_host_allocate/memory_host_allocate.hpp"
namespace cytnx { namespace memory {
ssot::ErrorCode materialize(const ssot::MemoryArenaPlan& plan,
                            WorkspacePool& pool, ssot::ArenaLease* lease) {
  if (!lease) return ssot::ErrorCode::Invalid;
  *lease = host_allocate(pool, plan.out_layout, plan.out_dtype, 1);
  if (plan.nbytes > 0 && lease->data == nullptr) return ssot::ErrorCode::Internal;
  return ssot::ErrorCode::Ok;
}

ssot::ErrorCode materialize_zero(const ssot::MemoryArenaPlan& plan,
                                 WorkspacePool& pool, ssot::ArenaLease* lease) {
  const ssot::ErrorCode ec = materialize(plan, pool, lease);
  if (ec != ssot::ErrorCode::Ok) return ec;
  zero_fill_lease(*lease);
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::memory
