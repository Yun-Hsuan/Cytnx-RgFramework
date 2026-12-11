#include <gtest/gtest.h>
#include <algorithm>
#include <vector>
#include "impl/modeling/array_eigh_operate/array_eigh_operate.hpp"

using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;
using cytnx::ssot::OpRequestSpec;

// Smoke / Recon. Eigh_internal.cpp publishes no factor buffer. Not a Cross-port.
// Stored [[2, 9], [1, 2]]. COL_MAJOR 'U' reads the 1. The product is
// [[2, 1], [1, 2]], spectrum 1 and 3. The unread 9 is not in the product.
// Eigenvector k is row k.
TEST(ArrayEighOperate, EighF64Call) {
  std::vector<double> a{2, 9, 1, 2};
  const double seen[4] = {2, 1, 1, 2};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.layout_a = cytnx::ssot::contiguous_rank2(2, 2);
  req.a = a.data();
  auto r = cytnx::modeling::eigh_owned(req, true);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  const auto* w = static_cast<const double*>(r.w.buffer.data);
  const auto* v = static_cast<const double*>(r.v.buffer.data);
  std::vector<double> ws{w[0], w[1]};
  std::sort(ws.begin(), ws.end());
  EXPECT_NEAR(ws[0], 1.0, 1e-8);
  EXPECT_NEAR(ws[1], 3.0, 1e-8);
  for (int row = 0; row < 2; ++row) {
    for (int col = 0; col < 2; ++col) {
      double acc = 0.0;
      for (int t = 0; t < 2; ++t) acc += w[t] * v[t * 2 + row] * v[t * 2 + col];
      EXPECT_NEAR(acc, seen[row * 2 + col], 1e-8);
    }
  }
}
