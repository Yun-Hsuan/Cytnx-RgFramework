#include <gtest/gtest.h>
#include <vector>
#include "impl/modeling/array_invm_operate/array_invm_operate.hpp"

using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;
using cytnx::ssot::OpRequestSpec;

// Smoke / Recon. InvM_inplace_internal.cpp publishes no inverse buffer.
// Not a Cross-port. Bytes are the row-major read of the column-major inverse.
TEST(ArrayInvmOperate, TwoByTwoF64) {
  std::vector<double> a{4.0, 7.0, 2.0, 6.0};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.layout_a = cytnx::ssot::contiguous_rank2(2, 2);
  req.a = a.data();
  auto r = cytnx::modeling::invm_owned(req);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  const auto* x = static_cast<const double*>(r.view.buffer.data);
  EXPECT_NEAR(x[0], 0.6, 1e-12);
  EXPECT_NEAR(x[1], -0.7, 1e-12);
  EXPECT_NEAR(x[2], -0.2, 1e-12);
  EXPECT_NEAR(x[3], 0.4, 1e-12);
}

TEST(ArrayInvmOperate, SingularInvalid) {
  std::vector<double> a{1.0, 2.0, 2.0, 4.0};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.layout_a = cytnx::ssot::contiguous_rank2(2, 2);
  req.a = a.data();
  auto r = cytnx::modeling::invm_owned(req);
  EXPECT_EQ(r.code, ErrorCode::Invalid);
}
