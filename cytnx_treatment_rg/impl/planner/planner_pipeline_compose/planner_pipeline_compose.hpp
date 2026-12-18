#pragma once
#include <cstdint>
#include <memory>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace planner {
ssot::ErrorCode run_cold(const ssot::OpRequestSpec& req, ssot::ColdPlanResult* out,
                         std::shared_ptr<void>* keep_alive_out);
void* acquire_scratch(const std::shared_ptr<void>& keep_alive, std::uint64_t nbytes);
}}  // namespace cytnx::planner
