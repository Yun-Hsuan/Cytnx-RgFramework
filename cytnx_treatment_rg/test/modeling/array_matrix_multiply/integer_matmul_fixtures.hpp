#pragma once
// Expected products mirrored from cytnx_baseline_snapshot
// tests/linalg_test/integer_matmul_cases.h (wide_signed / narrow_signed).
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cytnx { namespace test { namespace integer_matmul {

struct MatrixI64 {
  std::size_t rows;
  std::size_t cols;
  std::vector<std::int64_t> values;
};

struct ProductI64 {
  MatrixI64 lhs;
  MatrixI64 rhs;
  MatrixI64 product;
};

inline ProductI64 wide_signed() {
  return {{2, 3, {1, -2, 3, -4, 5, 6}},
          {3, 4, {1, 2, -3, 4, 0, -1, 2, 5, 7, 3, 1, -2}},
          {2, 4, {22, 13, -4, -12, 38, 5, 28, -3}}};
}

inline ProductI64 narrow_signed() {
  return {{3, 4, {1, -2, 3, 0, -1, 4, 2, -3, 5, 0, -6, 2}},
          {4, 2, {2, -1, 3, 4, -5, 1, 6, -2}},
          {3, 2, {-19, -6, -18, 25, 52, -15}}};
}

}}}  // namespace cytnx::test::integer_matmul
