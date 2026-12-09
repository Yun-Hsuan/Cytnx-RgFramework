#pragma once
#include "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
namespace cytnx { namespace modeling {

// Compose two operands via existing Matmul cold/hot path (ExpH-style building block).
inline MatmulOwnedResult pair_compose(const ssot::OpRequestSpec& req) {
  return matmul_owned(req);
}

}}  // namespace cytnx::modeling
