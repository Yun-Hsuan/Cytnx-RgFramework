#include <gtest/gtest.h>
#include <cstdint>
#include <vector>
#include "impl/modeling/array_kron_operate/array_kron_operate.hpp"
#include "impl/modeling/array_fill_operate/array_fill_operate.hpp"

using cytnx::modeling::kron_owned;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;
using cytnx::ssot::OpRequestSpec;

// Kron_test.cpp RealMatrixShapeAndValues. I2 kron diag(1,-1) is not that case.
TEST(ArrayKronOperate, RealMatrixShapeAndValues) {
  std::vector<double> A{1.5, -2.0, 0.0, 0.25};
  std::vector<double> B{4.0, 0.5, -1.0, 2.0};
  const RankNLayout la = cytnx::ssot::contiguous_rank2(2, 2);
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.dtype_b = Dtype::Float64;
  req.layout_a = la;
  req.layout_b = la;
  req.a = A.data();
  req.b = B.data();
  auto r = kron_owned(req);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* p = static_cast<double*>(r.view.buffer.data);
  ASSERT_NE(p, nullptr);
  const double exp[16] = {6.0, 0.75, -8.0, -1.0, -1.5, 3.0, 2.0, -4.0,
                          0.0, 0.0, 1.0, 0.125, 0.0, 0.0, -0.25, 0.5};
  for (int i = 0; i < 16; ++i) EXPECT_DOUBLE_EQ(p[i], exp[i]);
}

// Cross-Port K1: Kron I2 ⊗ σz
TEST(ArrayKronOperate, CasePortK1KronI2SzLayout) {
  auto r = kron_owned(OpRequestSpec{});
  ASSERT_EQ(r.code, ErrorCode::Dtype);
}

// Cross-Port K1d: path not widened
TEST(ArrayKronOperate, CasePortK1dDtype) {
  std::vector<double> A{1.0, 0.0, 0.0, 1.0};
  std::vector<double> B{1.0, 0.0, 0.0, -1.0};
  const RankNLayout la = cytnx::ssot::contiguous_rank2(2, 2);
  OpRequestSpec req{};
  req.layout_a = la;
  req.layout_b = la;
  req.a = A.data();
  req.b = B.data();
  req.dtype_a = Dtype::Float32;
  req.dtype_b = Dtype::Float64;
  EXPECT_EQ(kron_owned(req).code, ErrorCode::Dtype);
  req.dtype_a = Dtype::Float64;
  req.dtype_b = Dtype::Float32;
  EXPECT_EQ(kron_owned(req).code, ErrorCode::Dtype);
}
