#pragma once
#include <memory>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"

namespace cytnx {
namespace modeling {

// Kronecker C = Kron(A, B). Inputs via OpRequestSpec layout_a/b and buffers a/b.
// layout_out.dims[0] = layout_a.dims[0] * layout_b.dims[0]; cols analogously. Row-major.
struct KronOwnedResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView view;
  std::shared_ptr<void> keep_alive;
};

KronOwnedResult kron_owned(const ssot::OpRequestSpec& req);

}  // namespace modeling
}  // namespace cytnx
