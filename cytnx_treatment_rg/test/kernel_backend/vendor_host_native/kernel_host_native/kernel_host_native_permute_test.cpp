#include <gtest/gtest.h>
#include <cstdint>
#include "impl/kernel_backend/vendor_host_native/kernel_host_native/kernel_host_native.hpp"

using cytnx::kernel::permute_nd_f64;
using cytnx::ssot::ErrorCode;

TEST(KernelHostNativePermute, Rank2SwapAxes) {
  // 2x3 row-major: [[0,1,2],[3,4,5]] -> axes {1,0} -> 3x2 [[0,3],[1,4],[2,5]]
  const double src[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
  double dst[6] = {};
  const std::uint64_t shape[2] = {2, 3};
  const std::uint64_t axes[2] = {1, 0};
  EXPECT_EQ(permute_nd_f64(src, dst, shape, 2, axes), ErrorCode::Ok);
  const double expect[6] = {0.0, 3.0, 1.0, 4.0, 2.0, 5.0};
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(dst[i], expect[i]);
}

TEST(KernelHostNativePermute, IdentityAxes) {
  const double src[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
  double dst[6] = {};
  const std::uint64_t shape[2] = {2, 3};
  const std::uint64_t axes[2] = {0, 1};
  EXPECT_EQ(permute_nd_f64(src, dst, shape, 2, axes), ErrorCode::Ok);
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(dst[i], src[i]);
}

TEST(KernelHostNativePermute, DuplicateAxesInvalid) {
  const double src[4] = {1.0, 2.0, 3.0, 4.0};
  double dst[4] = {};
  const std::uint64_t shape[2] = {2, 2};
  const std::uint64_t axes[2] = {0, 0};
  EXPECT_EQ(permute_nd_f64(src, dst, shape, 2, axes), ErrorCode::Invalid);
}
