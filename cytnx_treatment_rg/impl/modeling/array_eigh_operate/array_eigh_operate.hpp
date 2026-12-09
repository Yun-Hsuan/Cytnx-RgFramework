#pragma once
#include <memory>
#include <vector>
#include <cstdint>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {
struct EighOwnedResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView w;
  ssot::DenseBufferView v;
  std::shared_ptr<void> keep_alive;
};
EighOwnedResult eigh_owned(const ssot::OpRequestSpec& req, bool compute_v = true);
}}  // namespace cytnx::modeling
