#pragma once
#include <memory>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace conn_modeling_planner {

ssot::ErrorCode adapt_forward_cold(const ssot::OpRequestSpec& req,
                                   ssot::ColdPlanResult* out,
                                   std::shared_ptr<void>* keep_alive_out);

}}  // namespace cytnx::conn_modeling_planner
