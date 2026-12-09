#pragma once
#include "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
namespace cytnx { namespace modeling {
inline ssot::ErrorCode wire_matmul(const ssot::OpRequestSpec& req) {
  return matmul(req);
}
}}  // namespace cytnx::modeling
