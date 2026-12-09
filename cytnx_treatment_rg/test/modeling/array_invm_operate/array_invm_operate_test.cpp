#include <gtest/gtest.h>
#include <vector>
#include "impl/modeling/array_invm_operate/array_invm_operate.hpp"

using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::LayoutDesc;
using cytnx::ssot::OpRequestSpec;

TEST(ArrayInvmOperate, TwoByTwoF64) {
  // [[4,7],[2,6]] inverse [[0.6,-0.7],[-0.2,0.4]]
  std::vector<double> a{4.0, 7.0, 2.0, 6.0};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.layout_a = LayoutDesc{2, 2, true};
  req.a = a.data();
  auto r = cytnx::modeling::invm_owned(req);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* x = static_cast<double*>(r.view.buffer.data);
  EXPECT_NEAR(x[0], 0.6, 1e-12);
  EXPECT_NEAR(x[1], -0.7, 1e-12);
  EXPECT_NEAR(x[2], -0.2, 1e-12);
  EXPECT_NEAR(x[3], 0.4, 1e-12);
}

TEST(ArrayInvmOperate, SingularInvalid) {
  std::vector<double> a{1.0, 2.0, 2.0, 4.0};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.layout_a = LayoutDesc{2, 2, true};
  req.a = a.data();
  auto r = cytnx::modeling::invm_owned(req);
  EXPECT_EQ(r.code, ErrorCode::Invalid);
}
