#pragma once
#include <cstdint>
#include <memory>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace conn_presentation_memory {

struct AllocResult {
  ssot::ErrorCode code = ssot::ErrorCode::Invalid;
  ssot::ArenaLease lease{};
  std::shared_ptr<void> keep_alive;
};

// Opaque keep_alive hides memory-plane workspace from presentation consumers.
std::shared_ptr<void> create_workspace();

ssot::ErrorCode adapt_forward_materialize(
    const ssot::MemoryArenaPlan& plan, const std::shared_ptr<void>& keep_alive,
    ssot::ArenaLease* lease);

ssot::ErrorCode adapt_forward_materialize_zero(
    const ssot::MemoryArenaPlan& plan, const std::shared_ptr<void>& keep_alive,
    ssot::ArenaLease* lease);

// Convenience: create workspace + materialize nbytes (optional zero-fill).
AllocResult allocate_bytes(std::uint64_t nbytes, bool zero_fill);

}}  // namespace cytnx::conn_presentation_memory
