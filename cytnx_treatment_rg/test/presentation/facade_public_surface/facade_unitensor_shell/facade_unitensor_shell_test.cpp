#include <gtest/gtest.h>
#include <cstdint>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

using cytnx::UniTensor;
using cytnx::ssot::Dtype;

TEST(FacadeUniTensorShell, ConstructionQueries) {
  UniTensor t;
  EXPECT_TRUE(t.is_void());
  t.init({2, 3}, Dtype::Float64);
  EXPECT_FALSE(t.is_void());
  EXPECT_EQ(t.rank(), 2u);
  EXPECT_EQ(t.size(), 6u);
  ASSERT_EQ(t.shape().size(), 2u);
  EXPECT_EQ(t.shape()[0], 2u);
  EXPECT_EQ(t.shape()[1], 3u);
  EXPECT_EQ(t.dtype(), Dtype::Float64);
  EXPECT_EQ(t.dtype_str(), "Float64");
  EXPECT_EQ(t.device(), cytnx::k_device_cpu);
  EXPECT_EQ(t.device_str(), "CPU");
  EXPECT_FALSE(t.is_scalar());
  EXPECT_FALSE(t.is_empty());
  EXPECT_TRUE(t.is_contiguous());
  ASSERT_EQ(t.strides().size(), 2u);
  EXPECT_EQ(t.strides()[0], 3);
  EXPECT_EQ(t.strides()[1], 1);
}

TEST(FacadeUniTensorShell, RankZeroSizeIsOne) {
  UniTensor t;
  t.init({}, Dtype::Float64);
  EXPECT_TRUE(t.is_scalar());
  EXPECT_EQ(t.rank(), 0u);
  EXPECT_EQ(t.size(), 1u);
}

TEST(FacadeUniTensorShell, ZeroExtentSizeIsZero) {
  UniTensor t;
  t.init({2, 0, 3}, Dtype::Int64);
  EXPECT_TRUE(t.is_empty());
  EXPECT_EQ(t.size(), 0u);
}

TEST(FacadeUniTensorShell, AssignmentSharesAndCloneDoesNot) {
  UniTensor a;
  a.init({2, 2}, Dtype::Int64);
  UniTensor b;
  b = a;
  EXPECT_TRUE(a.same_data(b));
  EXPECT_EQ(a.storage(), b.storage());
  UniTensor c = a.clone();
  EXPECT_FALSE(a.same_data(c));
  EXPECT_NE(a.storage(), c.storage());
  EXPECT_TRUE(a.equiv_shape(c));
}

TEST(FacadeUniTensorShell, InitByTensorSharesAndCloneDoesNot) {
  UniTensor src;
  src.init({2, 3}, Dtype::Float64);
  UniTensor dst;
  dst.init_by_tensor(src);
  EXPECT_TRUE(src.same_data(dst));
  EXPECT_EQ(dst.labels()[0], "0");
  UniTensor copied = src.clone();
  EXPECT_FALSE(src.same_data(copied));
}

TEST(FacadeUniTensorShell, FromStorageIsRankOne) {
  std::vector<std::int64_t> bytes{1, 2, 3};
  UniTensor t = UniTensor::from_storage(bytes.data(), bytes.size() * sizeof(std::int64_t),
                                        Dtype::Int64);
  EXPECT_EQ(t.rank(), 1u);
  EXPECT_EQ(t.size(), 3u);
  EXPECT_EQ(t.storage(), bytes.data());
}

TEST(FacadeUniTensorShell, ArenaOwnedCloneDoesNotShareWritableBuffer) {
  UniTensor a;
  a.init({2, 2}, Dtype::Float64, cytnx::k_device_cpu, true);
  auto* pa = static_cast<double*>(a.storage());
  ASSERT_NE(pa, nullptr);
  pa[0] = 1.0;
  pa[1] = 2.0;
  UniTensor b = a.clone();
  EXPECT_FALSE(a.same_data(b));
  auto* pb = static_cast<double*>(b.storage());
  ASSERT_NE(pb, nullptr);
  pb[0] = 9.0;
  EXPECT_DOUBLE_EQ(pa[0], 1.0);
  EXPECT_DOUBLE_EQ(pb[0], 9.0);
}
