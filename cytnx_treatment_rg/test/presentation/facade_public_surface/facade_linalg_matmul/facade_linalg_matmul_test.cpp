#include <gtest/gtest.h>
#include <cstdint>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_linalg_matmul/facade_linalg_matmul.hpp"

// Locked products stay {19, 22, 43, 50}. Non-contiguous input is materialized.

using cytnx::UniTensor;
using cytnx::error;
using cytnx::linalg::matmul;
using cytnx::ssot::Dtype;

namespace {

UniTensor matrix_i64(const std::vector<std::int64_t>& values, std::uint64_t rows,
                     std::uint64_t cols) {
  UniTensor t;
  t.init({rows, cols}, Dtype::Int64);
  auto* p = static_cast<std::int64_t*>(t.storage());
  for (std::size_t i = 0; i < values.size(); ++i) p[i] = values[i];
  return t;
}

UniTensor matrix_f64(const std::vector<double>& values) {
  UniTensor t;
  t.init({2, 2}, Dtype::Float64);
  auto* p = static_cast<double*>(t.storage());
  for (std::size_t i = 0; i < values.size(); ++i) p[i] = values[i];
  return t;
}

}  // namespace

TEST(FacadeLinalgMatmul, Int64Product) {
  UniTensor left = matrix_i64({1, 2, 3, 4}, 2, 2);
  UniTensor right = matrix_i64({5, 6, 7, 8}, 2, 2);
  const void* left_before = left.storage();
  UniTensor out = matmul(left, right);
  EXPECT_EQ(left.storage(), left_before);
  EXPECT_EQ(out.dtype(), Dtype::Int64);
  ASSERT_EQ(out.shape().size(), 2u);
  EXPECT_EQ(out.shape()[0], 2u);
  EXPECT_EQ(out.shape()[1], 2u);
  auto* c = static_cast<std::int64_t*>(out.storage());
  ASSERT_NE(c, nullptr);
  EXPECT_EQ(c[0], 19);
  EXPECT_EQ(c[1], 22);
  EXPECT_EQ(c[2], 43);
  EXPECT_EQ(c[3], 50);
  EXPECT_TRUE(out.is_contiguous());
}

TEST(FacadeLinalgMatmul, Float64Product) {
  UniTensor left = matrix_f64({1, 2, 3, 4});
  UniTensor right = matrix_f64({5, 6, 7, 8});
  UniTensor out = matmul(left, right);
  EXPECT_EQ(out.dtype(), Dtype::Float64);
  auto* c = static_cast<double*>(out.storage());
  ASSERT_NE(c, nullptr);
  EXPECT_DOUBLE_EQ(c[0], 19.0);
  EXPECT_DOUBLE_EQ(c[1], 22.0);
  EXPECT_DOUBLE_EQ(c[2], 43.0);
  EXPECT_DOUBLE_EQ(c[3], 50.0);
}

TEST(FacadeLinalgMatmul, RejectsRankOtherThanTwo) {
  UniTensor left;
  left.init({2, 2, 1}, Dtype::Int64);
  UniTensor right = matrix_i64({5, 6, 7, 8}, 2, 2);
  EXPECT_THROW(matmul(left, right), error);
}

TEST(FacadeLinalgMatmul, RejectsInnerDimensionMismatch) {
  UniTensor left = matrix_i64({1, 2, 3, 4}, 2, 2);
  UniTensor right;
  right.init({3, 2}, Dtype::Int64);
  EXPECT_THROW(matmul(left, right), error);
}

TEST(FacadeLinalgMatmul, NonContiguousKeepsLockedProduct) {
  UniTensor left = matrix_f64({1, 2, 3, 4});
  UniTensor right = matrix_f64({5, 6, 7, 8});
  UniTensor left_t = left.transpose();
  UniTensor recovered = left_t.transpose();
  UniTensor out = matmul(recovered, right);
  auto* c = static_cast<double*>(out.storage());
  EXPECT_DOUBLE_EQ(c[0], 19.0);
  EXPECT_DOUBLE_EQ(c[1], 22.0);
  EXPECT_DOUBLE_EQ(c[2], 43.0);
  EXPECT_DOUBLE_EQ(c[3], 50.0);
}

TEST(FacadeLinalgMatmul, Float32Float64Promotion) {
  UniTensor left;
  left.init({2, 2}, Dtype::Float32);
  auto* a = static_cast<float*>(left.storage());
  a[0] = 1.f;
  a[1] = 2.f;
  a[2] = 3.f;
  a[3] = 4.f;
  UniTensor right = matrix_f64({5, 6, 7, 8});
  UniTensor out = matmul(left, right);
  EXPECT_EQ(out.dtype(), Dtype::Float64);
  auto* c = static_cast<double*>(out.storage());
  ASSERT_NE(c, nullptr);
  EXPECT_DOUBLE_EQ(c[0], 19.0);
  EXPECT_DOUBLE_EQ(c[1], 22.0);
  EXPECT_DOUBLE_EQ(c[2], 43.0);
  EXPECT_DOUBLE_EQ(c[3], 50.0);
}
