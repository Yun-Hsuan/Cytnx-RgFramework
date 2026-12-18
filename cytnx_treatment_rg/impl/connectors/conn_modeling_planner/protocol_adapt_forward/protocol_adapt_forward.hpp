#pragma once
#include <cstdint>
#include <memory>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace conn_modeling_planner {

ssot::ErrorCode adapt_forward_cold(const ssot::OpRequestSpec& req,
                                   ssot::ColdPlanResult* out,
                                   std::shared_ptr<void>* keep_alive_out);

// Scratch bytes from an existing cold keep_alive WorkspacePool (factor tails).
void* acquire_scratch(const std::shared_ptr<void>& keep_alive, std::uint64_t nbytes);

// Allocate an owned ArenaLease for modeling results (no kernel schedule).
ssot::ErrorCode allocate_owned(std::uint64_t nbytes, bool zero_fill,
                               ssot::ArenaLease* lease,
                               std::shared_ptr<void>* keep_alive_out);

}}  // namespace cytnx::conn_modeling_planner
