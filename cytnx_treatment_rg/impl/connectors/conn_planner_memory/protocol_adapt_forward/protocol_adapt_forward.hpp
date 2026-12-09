#pragma once
#include <cstdint>
#include <memory>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace conn_planner_memory {

// Opaque keep_alive hides memory-plane workspace from Domain consumers.
std::shared_ptr<void> create_workspace();

ssot::ErrorCode adapt_forward_materialize(
    const ssot::MemoryArenaPlan& plan, const std::shared_ptr<void>& keep_alive,
    ssot::ArenaLease* lease);

ssot::ErrorCode adapt_forward_materialize_zero(
    const ssot::MemoryArenaPlan& plan, const std::shared_ptr<void>& keep_alive,
    ssot::ArenaLease* lease);

void* acquire_scratch(const std::shared_ptr<void>& keep_alive,
                      std::uint64_t nbytes);

}}  // namespace cytnx::conn_planner_memory
