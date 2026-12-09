#pragma once
#include <memory>
#include <vector>
#include <cstdint>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {
struct LstsqOwnedResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView x;
  ssot::DenseBufferView s;
  std::size_t rank;
  std::shared_ptr<void> keep_alive;
};
LstsqOwnedResult lstsq_owned(const ssot::OpRequestSpec& req);
}}  // namespace cytnx::modeling
