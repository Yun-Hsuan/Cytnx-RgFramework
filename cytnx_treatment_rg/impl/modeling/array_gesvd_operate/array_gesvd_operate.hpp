#pragma once
#include <memory>
#include <vector>
#include <cstdint>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {
struct GesvdOwnedResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView u;
  ssot::DenseBufferView s;
  ssot::DenseBufferView vt;
  std::shared_ptr<void> keep_alive;
};
GesvdOwnedResult gesvd_owned(const ssot::OpRequestSpec& req, bool economy = true);
}}  // namespace cytnx::modeling
