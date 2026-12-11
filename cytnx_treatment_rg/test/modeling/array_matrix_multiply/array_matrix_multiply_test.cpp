#include <gtest/gtest.h>
#include <complex>
#include <cstdint>
#include <vector>
#include "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
#include "impl/modeling/dtype_promote_resolve/dtype_promote_resolve.hpp"
#include "test/modeling/array_matrix_multiply/integer_matmul_fixtures.hpp"

using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;
using cytnx::ssot::OpRequestSpec;
using cytnx::modeling::MatmulOwnedResult;

namespace {

OpRequestSpec MakeReq(Dtype da, Dtype db, RankNLayout la, RankNLayout lb,
                      const void* a, const void* b) {
  OpRequestSpec req{};
  req.dtype_a = da;
  req.dtype_b = db;
  req.layout_a = la;
  req.layout_b = lb;
  req.a = a;
  req.b = b;
  req.out = nullptr;
  return req;
}

}  // namespace

TEST(ArrayMatrixMultiply, IntegerMatmulSmoke) {
  std::vector<std::int64_t> a{1, 2, 3, 4};
  std::vector<std::int64_t> b{5, 6, 7, 8};
  MatmulOwnedResult r = cytnx::modeling::matmul_owned(
      MakeReq(Dtype::Int64, Dtype::Int64, cytnx::ssot::contiguous_rank2(2, 2),
              cytnx::ssot::contiguous_rank2(2, 2), a.data(), b.data()));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  ASSERT_EQ(r.view.dtype, Dtype::Int64);
  ASSERT_EQ(r.view.layout.dims[0], 2u);
  ASSERT_EQ(r.view.layout.dims[1], 2u);
  auto* c = static_cast<std::int64_t*>(r.view.buffer.data);
  ASSERT_NE(c, nullptr);
  EXPECT_EQ(c[0], 19);
  EXPECT_EQ(c[1], 22);
  EXPECT_EQ(c[2], 43);
  EXPECT_EQ(c[3], 50);
}

TEST(ArrayMatrixMultiply, IntegerWideSigned) {
  const auto p = cytnx::test::integer_matmul::wide_signed();
  MatmulOwnedResult r = cytnx::modeling::matmul_owned(
      MakeReq(Dtype::Int64, Dtype::Int64,
              cytnx::ssot::contiguous_rank2(p.lhs.rows, p.lhs.cols),
              cytnx::ssot::contiguous_rank2(p.rhs.rows, p.rhs.cols), p.lhs.values.data(),
              p.rhs.values.data()));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  ASSERT_EQ(r.view.layout.dims[0], p.product.rows);
  ASSERT_EQ(r.view.layout.dims[1], p.product.cols);
  auto* c = static_cast<std::int64_t*>(r.view.buffer.data);
  for (std::size_t i = 0; i < p.product.values.size(); ++i) {
    EXPECT_EQ(c[i], p.product.values[i]) << "index " << i;
  }
}

TEST(ArrayMatrixMultiply, IntegerNarrowSigned) {
  const auto p = cytnx::test::integer_matmul::narrow_signed();
  MatmulOwnedResult r = cytnx::modeling::matmul_owned(
      MakeReq(Dtype::Int64, Dtype::Int64,
              cytnx::ssot::contiguous_rank2(p.lhs.rows, p.lhs.cols),
              cytnx::ssot::contiguous_rank2(p.rhs.rows, p.rhs.cols), p.lhs.values.data(),
              p.rhs.values.data()));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* c = static_cast<std::int64_t*>(r.view.buffer.data);
  for (std::size_t i = 0; i < p.product.values.size(); ++i) {
    EXPECT_EQ(c[i], p.product.values[i]) << "index " << i;
  }
}

TEST(ArrayMatrixMultiply, DtypePromoteFloat32Float64Multiply) {
  EXPECT_EQ(cytnx::modeling::promote(Dtype::Float32, Dtype::Float64),
            Dtype::Float64);
  // [[1,2],[3,4]] f32 * [[5,6],[7,8]] f64 -> [[19,22],[43,50]] f64
  std::vector<float> a{1.f, 2.f, 3.f, 4.f};
  std::vector<double> b{5.0, 6.0, 7.0, 8.0};
  MatmulOwnedResult r = cytnx::modeling::matmul_owned(
      MakeReq(Dtype::Float32, Dtype::Float64, cytnx::ssot::contiguous_rank2(2, 2),
              cytnx::ssot::contiguous_rank2(2, 2), a.data(), b.data()));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  ASSERT_EQ(r.view.dtype, Dtype::Float64);
  auto* c = static_cast<double*>(r.view.buffer.data);
  EXPECT_DOUBLE_EQ(c[0], 19.0);
  EXPECT_DOUBLE_EQ(c[1], 22.0);
  EXPECT_DOUBLE_EQ(c[2], 43.0);
  EXPECT_DOUBLE_EQ(c[3], 50.0);
}

TEST(ArrayMatrixMultiply, ZeroExtentInnerDim) {
  // Baseline Zero_extent_test: Matmul({2,0} Float, {0,3} Double)
  // -> shape {2,3}, dtype Double, all 0.0
  MatmulOwnedResult r = cytnx::modeling::matmul_owned(
      MakeReq(Dtype::Float32, Dtype::Float64, cytnx::ssot::contiguous_rank2(2, 0),
              cytnx::ssot::contiguous_rank2(0, 3), nullptr, nullptr));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.view.dtype, Dtype::Float64);
  EXPECT_EQ(r.view.layout.dims[0], 2u);
  EXPECT_EQ(r.view.layout.dims[1], 3u);
  ASSERT_EQ(r.view.buffer.nbytes, 2u * 3u * sizeof(double));
  auto* c = static_cast<double*>(r.view.buffer.data);
  ASSERT_NE(c, nullptr);
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(c[i], 0.0);
}

TEST(ArrayMatrixMultiply, ZeroExtentEmptyRows) {
  // Baseline: Matmul({0,2} Double, {2,3} Double) -> empty {0,3} Double
  MatmulOwnedResult r = cytnx::modeling::matmul_owned(
      MakeReq(Dtype::Float64, Dtype::Float64, cytnx::ssot::contiguous_rank2(0, 2),
              cytnx::ssot::contiguous_rank2(2, 3), nullptr, nullptr));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.view.dtype, Dtype::Float64);
  EXPECT_EQ(r.view.layout.dims[0], 0u);
  EXPECT_EQ(r.view.layout.dims[1], 3u);
  EXPECT_EQ(r.view.buffer.nbytes, 0u);
}

TEST(ArrayMatrixMultiply, ExtentMismatch) {
  std::vector<double> a(4, 1.0);
  std::vector<double> b(6, 1.0);
  MatmulOwnedResult r = cytnx::modeling::matmul_owned(
      MakeReq(Dtype::Float64, Dtype::Float64, cytnx::ssot::contiguous_rank2(2, 2),
              cytnx::ssot::contiguous_rank2(3, 2), a.data(), b.data()));
  EXPECT_EQ(r.code, ErrorCode::Extent);
}

TEST(ArrayMatrixMultiply, DoubleSmokeOwned) {
  std::vector<double> a{1.0, 2.0, 3.0, 4.0};
  std::vector<double> b{5.0, 6.0, 7.0, 8.0};
  MatmulOwnedResult r = cytnx::modeling::matmul_owned(
      MakeReq(Dtype::Float64, Dtype::Float64, cytnx::ssot::contiguous_rank2(2, 2),
              cytnx::ssot::contiguous_rank2(2, 2), a.data(), b.data()));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* c = static_cast<double*>(r.view.buffer.data);
  EXPECT_DOUBLE_EQ(c[0], 19.0);
  EXPECT_DOUBLE_EQ(c[1], 22.0);
  EXPECT_DOUBLE_EQ(c[2], 43.0);
  EXPECT_DOUBLE_EQ(c[3], 50.0);
}

TEST(ArrayMatrixMultiply, Complex64SmokeOwned) {
  using Cf = std::complex<float>;
  std::vector<Cf> a{Cf{1.f, 0.f}, Cf{2.f, 0.f}, Cf{3.f, 0.f}, Cf{4.f, 0.f}};
  std::vector<Cf> b{Cf{5.f, 0.f}, Cf{6.f, 0.f}, Cf{7.f, 0.f}, Cf{8.f, 0.f}};
  MatmulOwnedResult r = cytnx::modeling::matmul_owned(
      MakeReq(Dtype::Complex64, Dtype::Complex64, cytnx::ssot::contiguous_rank2(2, 2),
              cytnx::ssot::contiguous_rank2(2, 2), a.data(), b.data()));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  ASSERT_EQ(r.view.dtype, Dtype::Complex64);
  auto* c = static_cast<Cf*>(r.view.buffer.data);
  EXPECT_FLOAT_EQ(c[0].real(), 19.f);
  EXPECT_FLOAT_EQ(c[0].imag(), 0.f);
  EXPECT_FLOAT_EQ(c[1].real(), 22.f);
  EXPECT_FLOAT_EQ(c[2].real(), 43.f);
  EXPECT_FLOAT_EQ(c[3].real(), 50.f);
}

TEST(ArrayMatrixMultiply, Complex128SmokeOwned) {
  using Cd = std::complex<double>;
  std::vector<Cd> a{Cd{1.0, 0.0}, Cd{2.0, 0.0}, Cd{3.0, 0.0}, Cd{4.0, 0.0}};
  std::vector<Cd> b{Cd{5.0, 0.0}, Cd{6.0, 0.0}, Cd{7.0, 0.0}, Cd{8.0, 0.0}};
  MatmulOwnedResult r = cytnx::modeling::matmul_owned(
      MakeReq(Dtype::Complex128, Dtype::Complex128, cytnx::ssot::contiguous_rank2(2, 2),
              cytnx::ssot::contiguous_rank2(2, 2), a.data(), b.data()));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* c = static_cast<Cd*>(r.view.buffer.data);
  EXPECT_DOUBLE_EQ(c[0].real(), 19.0);
  EXPECT_DOUBLE_EQ(c[1].real(), 22.0);
  EXPECT_DOUBLE_EQ(c[2].real(), 43.0);
  EXPECT_DOUBLE_EQ(c[3].real(), 50.0);
}
