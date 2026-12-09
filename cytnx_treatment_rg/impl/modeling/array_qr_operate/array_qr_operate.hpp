#pragma once
#include <memory>
#include <vector>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {
struct QrOwnedResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView q;
  ssot::DenseBufferView r;
  std::shared_ptr<void> keep_alive;
};
QrOwnedResult qr_owned(const ssot::OpRequestSpec& req);
}}  // namespace cytnx::modeling
