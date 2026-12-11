#include <gtest/gtest.h>
#include <complex>
#include <vector>
#include "impl/modeling/array_gemm_operate/array_gemm_operate.hpp"

using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;
using cytnx::ssot::OpRequestSpec;

// Baseline GemmIntegerFloorsToDouble is alpha 1, product {19, 22, 43, 50}.
// Alpha 2 is not that case and does not clear GEMM.
TEST(ArrayGemmOperate, DoubleAlphaOneBetaZero) {
  std::vector<double> a{1.0, 2.0, 3.0, 4.0};
  std::vector<double> b{5.0, 6.0, 7.0, 8.0};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.dtype_b = Dtype::Float64;
  req.layout_a = cytnx::ssot::contiguous_rank2(2, 2);
  req.layout_b = cytnx::ssot::contiguous_rank2(2, 2);
  req.a = a.data();
  req.b = b.data();
  auto r = cytnx::modeling::gemm_owned(req, 1.0, 0.0);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* c = static_cast<double*>(r.view.buffer.data);
  EXPECT_DOUBLE_EQ(c[0], 19.0);
  EXPECT_DOUBLE_EQ(c[1], 22.0);
  EXPECT_DOUBLE_EQ(c[2], 43.0);
  EXPECT_DOUBLE_EQ(c[3], 50.0);
}

TEST(ArrayGemmOperate, RejectComplex) {
  std::vector<std::complex<double>> a(4, {1.0, 0.0});
  std::vector<std::complex<double>> b(4, {1.0, 0.0});
  OpRequestSpec req{};
  req.dtype_a = Dtype::Complex128;
  req.dtype_b = Dtype::Complex128;
  req.layout_a = cytnx::ssot::contiguous_rank2(2, 2);
  req.layout_b = cytnx::ssot::contiguous_rank2(2, 2);
  req.a = a.data();
  req.b = b.data();
  auto r = cytnx::modeling::gemm_owned(req, 1.0, 0.0);
  EXPECT_EQ(r.code, ErrorCode::Dtype);
}
