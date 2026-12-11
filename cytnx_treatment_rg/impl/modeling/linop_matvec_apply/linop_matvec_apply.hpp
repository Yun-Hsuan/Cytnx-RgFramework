#pragma once
#include <cstdint>
#include <memory>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"

namespace cytnx {
namespace modeling {

struct LinOpMatvecResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView y;
  std::shared_ptr<void> keep_alive;
};

// Dense f64: y = A @ x with x as length-n column (layout n x 1 or flat n).
// Default path: matmul_owned with B cols == 1.
LinOpMatvecResult matvec_dense_f64(const ssot::RankNLayout& a_layout, const void* a,
                                   std::uint64_t a_nbytes, const void* x,
                                   std::uint64_t x_nbytes);

}  // namespace modeling
}  // namespace cytnx
