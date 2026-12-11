#include <gtest/gtest.h>
#include <cmath>
#include <cstdint>
#include <vector>
#include "impl/modeling/array_exph_operate/array_exph_operate.hpp"

using cytnx::modeling::exph_owned;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;
using cytnx::ssot::OpRequestSpec;

// ExpH_test.cpp ExpHTest, real part of the ComplexDouble fixture, dt = 0.05.
// Treatment path is Float64. The diagonal std::exp case is not this oracle.
TEST(ArrayExphOperate, ExpHTestReal) {
  std::vector<double> H{-2, 0, 0, -1, 0, 0, -1, 0, 0, -1, 0, 0, -1, 0, 0, 2};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.layout_a = cytnx::ssot::contiguous_rank2(4, 4);
  req.a = H.data();
  auto r = exph_owned(req, -0.05);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* p = static_cast<double*>(r.view.buffer.data);
  ASSERT_NE(p, nullptr);
  const double exp[16] = {1.10646, 0, 0, 5.01042e-2, 0, 1.00125, 5.00208e-2, 0,
                          0, 5.00208e-2, 1.00125, 0, 5.01042e-2, 0, 0, 9.06048e-1};
  for (int i = 0; i < 16; ++i) EXPECT_NEAR(p[i], exp[i], 1e-5);
}

// Cross-Port E1d: path not widened
TEST(ArrayExphOperate, CasePortE1dDtype) {
  std::vector<double> H{1.0, 0.0, 0.0, 2.0};
  const RankNLayout lh = cytnx::ssot::contiguous_rank2(2, 2);
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float32;
  req.layout_a = lh;
  req.a = H.data();
  req.out = nullptr;
  EXPECT_EQ(exph_owned(req, -0.1).code, ErrorCode::Dtype);
}
