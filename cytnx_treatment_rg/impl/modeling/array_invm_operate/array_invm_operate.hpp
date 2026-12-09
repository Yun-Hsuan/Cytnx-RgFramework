#pragma once
#include <memory>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {
struct InvmOwnedResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView view;
  std::shared_ptr<void> keep_alive;
};
InvmOwnedResult invm_owned(const ssot::OpRequestSpec& req);
}}  // namespace cytnx::modeling
