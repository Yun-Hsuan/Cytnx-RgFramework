#include <gtest/gtest.h>
#include <cstdint>
#include "impl/presentation/facade_public_surface/facade_unitensor_arith/facade_unitensor_arith.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"

// Elementwise arithmetic keeps Tensor array meaning on UniTensor.
// Dedicated modeling sites for Sub, Mul of two arrays, Div, Mod, and Cpr are absent;
// this door computes those array operations on the container.

using cytnx::UniTensor;
using cytnx::ssot::Dtype;

TEST(FacadeUniTensorArith, AddSubMulDiv) {
  UniTensor a;
  a.init({2}, Dtype::Float64);
  a.fill(0.0);
  static_cast<double*>(a.storage())[0] = 4.0;
  static_cast<double*>(a.storage())[1] = 8.0;
  UniTensor b;
  b.init({2}, Dtype::Float64);
  b.fill(0.0);
  static_cast<double*>(b.storage())[0] = 2.0;
  static_cast<double*>(b.storage())[1] = 4.0;

  UniTensor sum = a + b;
  EXPECT_DOUBLE_EQ(sum.at<double>({0}), 6.0);
  EXPECT_DOUBLE_EQ(sum.at<double>({1}), 12.0);
  EXPECT_DOUBLE_EQ((a - b).at<double>({0}), 2.0);
  EXPECT_DOUBLE_EQ((a * b).at<double>({1}), 32.0);
  EXPECT_DOUBLE_EQ((a / b).at<double>({1}), 2.0);
  EXPECT_DOUBLE_EQ(cytnx::linalg::add(a, b).at<double>({0}), 6.0);

  UniTensor cmp = a.cpr(b);
  EXPECT_EQ(cmp.dtype(), Dtype::Bool);
  UniTensor rem = a.mod(b);
  EXPECT_DOUBLE_EQ(rem.at<double>({0}), 0.0);
}

TEST(FacadeUniTensorArith, InplaceKeepsStorageIdentity) {
  UniTensor a;
  a.init({2}, Dtype::Float64);
  static_cast<double*>(a.storage())[0] = 4.0;
  static_cast<double*>(a.storage())[1] = 8.0;
  UniTensor b;
  b.init({2}, Dtype::Float64);
  static_cast<double*>(b.storage())[0] = 2.0;
  static_cast<double*>(b.storage())[1] = 4.0;
  const void* before = a.storage();
  UniTensor alias = a;
  a.add_(b);
  EXPECT_EQ(a.storage(), before);
  EXPECT_DOUBLE_EQ(a.at<double>({0}), 6.0);
  EXPECT_DOUBLE_EQ(alias.at<double>({0}), 6.0);
  a.sub_(b);
  EXPECT_EQ(a.storage(), before);
  a.mul_(b);
  EXPECT_EQ(a.storage(), before);
  a.div_(b);
  EXPECT_EQ(a.storage(), before);
  a += b;
  EXPECT_EQ(a.storage(), before);
  UniTensor sum = a + b;
  EXPECT_EQ(a.storage(), before);
  EXPECT_NE(sum.storage(), before);
}

TEST(FacadeUniTensorArith, DiagonalAdd) {
  UniTensor a;
  a.init({2}, Dtype::Float64);
  a.init_by_tensor(a, true, 1, {});
  static_cast<double*>(a.storage())[0] = 1.0;
  static_cast<double*>(a.storage())[1] = 2.0;
  UniTensor b = a.clone();
  UniTensor sum = a.add(b);
  EXPECT_TRUE(sum.is_diag());
  EXPECT_DOUBLE_EQ(sum.at<double>({0, 0}), 2.0);
  EXPECT_DOUBLE_EQ(sum.at<double>({1, 1}), 4.0);
}

TEST(FacadeUniTensorArith, AppendScalarAndRow) {
  UniTensor v;
  v.init({2}, Dtype::Float64);
  v.fill(1.0);
  v.append(3.0);
  EXPECT_EQ(v.size(), 3u);
  EXPECT_DOUBLE_EQ(v.at<double>({2}), 3.0);

  UniTensor m;
  m.init({1, 2}, Dtype::Float64);
  m.fill(2.0);
  UniTensor row;
  row.init({2}, Dtype::Float64);
  row.fill(5.0);
  m.append(row);
  EXPECT_EQ(m.shape()[0], 2u);
  EXPECT_DOUBLE_EQ(m.at<double>({1, 1}), 5.0);

  UniTensor alias = v;
  v.append(4.0);
  EXPECT_EQ(alias.size(), 4u);
  EXPECT_DOUBLE_EQ(alias.at<double>({3}), 4.0);
  EXPECT_EQ(alias.storage(), v.storage());

  UniTensor nc;
  nc.init({2, 2}, Dtype::Float64);
  static_cast<double*>(nc.storage())[0] = 1.0;
  static_cast<double*>(nc.storage())[1] = 2.0;
  static_cast<double*>(nc.storage())[2] = 3.0;
  static_cast<double*>(nc.storage())[3] = 4.0;
  nc.permute_({1, 0});
  EXPECT_FALSE(nc.is_contiguous());
  UniTensor nrow;
  nrow.init({2}, Dtype::Float64);
  nrow.fill(9.0);
  nc.append(nrow);
  EXPECT_TRUE(nc.is_contiguous());
  EXPECT_EQ(nc.shape()[0], 3u);
}

TEST(FacadeUniTensorArith, MixedDtypePromotionKeepsLeftWhenWidthStays) {
  UniTensor a;
  a.init({2}, Dtype::Float64);
  static_cast<double*>(a.storage())[0] = 1.0;
  static_cast<double*>(a.storage())[1] = 2.0;
  UniTensor b;
  b.init({2}, Dtype::Int64);
  static_cast<std::int64_t*>(b.storage())[0] = 3;
  static_cast<std::int64_t*>(b.storage())[1] = 4;
  const void* before = a.storage();
  a.add_(b);
  EXPECT_EQ(a.storage(), before);
  EXPECT_EQ(a.dtype(), Dtype::Float64);
  EXPECT_DOUBLE_EQ(a.at<double>({0}), 4.0);

  UniTensor left;
  left.init({2}, Dtype::Int64);
  static_cast<std::int64_t*>(left.storage())[0] = 1;
  static_cast<std::int64_t*>(left.storage())[1] = 2;
  UniTensor right;
  right.init({2}, Dtype::Float64);
  static_cast<double*>(right.storage())[0] = 0.5;
  static_cast<double*>(right.storage())[1] = 1.5;
  left.add_(right);
  EXPECT_EQ(left.dtype(), Dtype::Float64);
  EXPECT_DOUBLE_EQ(left.at<double>({0}), 1.5);

  UniTensor shared;
  shared.init({2}, Dtype::Float64);
  static_cast<double*>(shared.storage())[0] = 2.0;
  static_cast<double*>(shared.storage())[1] = 4.0;
  UniTensor same = shared;
  shared.add_(same);
  EXPECT_DOUBLE_EQ(shared.at<double>({0}), 4.0);
  EXPECT_DOUBLE_EQ(same.at<double>({0}), 4.0);

  UniTensor src;
  src.init({2}, Dtype::Float64);
  static_cast<double*>(src.storage())[0] = 5.0;
  static_cast<double*>(src.storage())[1] = 6.0;
  const void* src_before = src.storage();
  UniTensor added = src.add(b);
  EXPECT_EQ(src.storage(), src_before);
  EXPECT_DOUBLE_EQ(src.at<double>({0}), 5.0);
  EXPECT_DOUBLE_EQ(added.at<double>({0}), 8.0);
}
