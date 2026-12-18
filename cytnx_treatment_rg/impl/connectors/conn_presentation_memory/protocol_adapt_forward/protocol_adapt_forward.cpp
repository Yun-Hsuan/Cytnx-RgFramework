#include "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
#include "impl/memory_layout/memory_layout_compose/memory_layout_compose.hpp"

namespace cytnx { namespace conn_presentation_memory {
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

AllocResult allocate_bytes(std::uint64_t nbytes, bool zero_fill) {
  AllocResult out{};
  out.keep_alive = create_workspace();
  ssot::MemoryArenaPlan plan{};
  plan.nbytes = nbytes;
  const ssot::ErrorCode ec = zero_fill
      ? adapt_forward_materialize_zero(plan, out.keep_alive, &out.lease)
      : adapt_forward_materialize(plan, out.keep_alive, &out.lease);
  out.code = ec;
  if (ec != ssot::ErrorCode::Ok) {
    out.keep_alive.reset();
    out.lease = ssot::ArenaLease{};
  }
  return out;
}

}}  // namespace cytnx::conn_presentation_memory
