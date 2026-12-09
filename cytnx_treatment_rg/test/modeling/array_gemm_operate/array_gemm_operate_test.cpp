#include <gtest/gtest.h>
#include <complex>
#include <vector>
#include "impl/modeling/array_gemm_operate/array_gemm_operate.hpp"

using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::LayoutDesc;
using cytnx::ssot::OpRequestSpec;

TEST(ArrayGemmOperate, DoubleAlphaTwoBetaZero) {
  std::vector<double> a{1.0, 2.0, 3.0, 4.0};
  std::vector<double> b{5.0, 6.0, 7.0, 8.0};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.dtype_b = Dtype::Float64;
  req.layout_a = LayoutDesc{2, 2, true};
  req.layout_b = LayoutDesc{2, 2, true};
  req.a = a.data();
  req.b = b.data();
  auto r = cytnx::modeling::gemm_owned(req, 2.0, 0.0);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* c = static_cast<double*>(r.view.buffer.data);
  EXPECT_DOUBLE_EQ(c[0], 38.0);
  EXPECT_DOUBLE_EQ(c[1], 44.0);
  EXPECT_DOUBLE_EQ(c[2], 86.0);
  EXPECT_DOUBLE_EQ(c[3], 100.0);
}

TEST(ArrayGemmOperate, RejectComplex) {
  std::vector<std::complex<double>> a(4, {1.0, 0.0});
  std::vector<std::complex<double>> b(4, {1.0, 0.0});
  OpRequestSpec req{};
  req.dtype_a = Dtype::Complex128;
  req.dtype_b = Dtype::Complex128;
  req.layout_a = LayoutDesc{2, 2, true};
  req.layout_b = LayoutDesc{2, 2, true};
  req.a = a.data();
  req.b = b.data();
  auto r = cytnx::modeling::gemm_owned(req, 1.0, 0.0);
  EXPECT_EQ(r.code, ErrorCode::Dtype);
}
