#pragma once
#include <memory>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"

namespace cytnx {
namespace modeling {

struct ExpHOwnedResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView view;
  std::shared_ptr<void> keep_alive;
};

// Hermitian dense square. Body: PORT array.eigh.operate; scale eigvals by `a`; reconstruct.
ExpHOwnedResult exph_owned(const ssot::OpRequestSpec& req, double a);

}  // namespace modeling
}  // namespace cytnx
