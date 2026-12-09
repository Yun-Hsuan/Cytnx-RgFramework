#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {
struct PlannerSubmitPort {
  virtual ~PlannerSubmitPort() = default;
  virtual ssot::ErrorCode submit(const ssot::OpRequestSpec& req) = 0;
};
}}  // namespace cytnx::modeling
