#include "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
#include "impl/memory_layout/memory_layout_compose/memory_layout_compose.hpp"

namespace cytnx { namespace conn_planner_memory {
namespace {

memory::WorkspacePool* as_pool(const std::shared_ptr<void>& keep_alive) {
  return static_cast<memory::WorkspacePool*>(keep_alive.get());
}

}  // namespace

std::shared_ptr<void> create_workspace() {
  return std::static_pointer_cast<void>(std::make_shared<memory::WorkspacePool>());
}

ssot::ErrorCode adapt_forward_materialize(
    const ssot::MemoryArenaPlan& plan, const std::shared_ptr<void>& keep_alive,
    ssot::ArenaLease* lease) {
  memory::WorkspacePool* pool = as_pool(keep_alive);
  if (pool == nullptr || lease == nullptr) return ssot::ErrorCode::Internal;
  return memory::materialize(plan, *pool, lease);
}

ssot::ErrorCode adapt_forward_materialize_zero(
    const ssot::MemoryArenaPlan& plan, const std::shared_ptr<void>& keep_alive,
    ssot::ArenaLease* lease) {
  memory::WorkspacePool* pool = as_pool(keep_alive);
  if (pool == nullptr || lease == nullptr) return ssot::ErrorCode::Internal;
  return memory::materialize_zero(plan, *pool, lease);
}

void* acquire_scratch(const std::shared_ptr<void>& keep_alive,
                      std::uint64_t nbytes) {
  memory::WorkspacePool* pool = as_pool(keep_alive);
  if (pool == nullptr) return nullptr;
  return pool->acquire(nbytes);
}

}}  // namespace cytnx::conn_planner_memory
