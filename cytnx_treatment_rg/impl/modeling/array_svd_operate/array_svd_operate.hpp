#pragma once
#include <memory>
#include <vector>
#include <cstdint>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {
struct SvdOwnedResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView u;
  ssot::DenseBufferView s;
  ssot::DenseBufferView vt;
  std::shared_ptr<void> keep_alive;
};
SvdOwnedResult svd_owned(const ssot::OpRequestSpec& req, bool economy = true);
SvdOwnedResult svd_truncate_owned(const ssot::OpRequestSpec& req, double tol);
}}  // namespace cytnx::modeling
