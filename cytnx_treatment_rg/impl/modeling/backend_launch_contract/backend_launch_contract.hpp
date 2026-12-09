#pragma once
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {
struct BackendLaunchPort {
  virtual ~BackendLaunchPort() = default;
  virtual ssot::ErrorCode launch(const ssot::PlanHandle& handle,
                                 const ssot::OpRequestSpec& req,
                                 const ssot::ArenaLease& lease) = 0;
};
}}  // namespace cytnx::modeling
