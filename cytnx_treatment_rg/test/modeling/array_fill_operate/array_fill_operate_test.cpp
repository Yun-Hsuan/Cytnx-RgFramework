#include <gtest/gtest.h>
#include <cmath>
#include <cstdint>
#include <random>
#include <vector>
#include "impl/modeling/array_fill_operate/array_fill_operate.hpp"

using cytnx::modeling::eye;
using cytnx::modeling::normal;
using cytnx::modeling::ones;
using cytnx::modeling::uniform_;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;

// Definition of eye. No baseline fill gtest publishes this buffer.
TEST(ArrayFillOperate, Eye2Definition) {
  double m[4] = {9, 9, 9, 9};
  ASSERT_EQ(eye(Dtype::Float64, m, 2), ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(m[0], 1.0);
  EXPECT_DOUBLE_EQ(m[1], 0.0);
  EXPECT_DOUBLE_EQ(m[2], 0.0);
  EXPECT_DOUBLE_EQ(m[3], 1.0);
  EXPECT_EQ(eye(Dtype::Float32, m, 2), ErrorCode::Dtype);
}

// Same-seed normal draw. No baseline fill gtest.
TEST(ArrayFillOperate, OnesNormalSeed) {
  double o[3] = {0, 0, 0};
  ASSERT_EQ(ones(Dtype::Float64, o, 3), ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(o[0], 1.0);
  EXPECT_DOUBLE_EQ(o[1], 1.0);
  EXPECT_DOUBLE_EQ(o[2], 1.0);
  double a[8] = {};
  double b[8] = {};
  ASSERT_EQ(normal(Dtype::Float64, a, 8, 0.0, 0.2, 0), ErrorCode::Ok);
  ASSERT_EQ(normal(Dtype::Float64, b, 8, 0.0, 0.2, 0), ErrorCode::Ok);
  for (int i = 0; i < 8; ++i) {
    EXPECT_TRUE(std::isfinite(a[i]));
    EXPECT_DOUBLE_EQ(a[i], b[i]);
  }
}

// Float32 reject. Path not widened.
TEST(ArrayFillOperate, Float32Reject) {
  double o[3] = {4.0, 5.0, 6.0};
  EXPECT_EQ(ones(Dtype::Float32, o, 3), ErrorCode::Dtype);
  EXPECT_DOUBLE_EQ(o[0], 4.0);
  EXPECT_DOUBLE_EQ(o[1], 5.0);
  EXPECT_DOUBLE_EQ(o[2], 6.0);
  double nbuf[4] = {7.0, 8.0, 9.0, 10.0};
  EXPECT_EQ(normal(Dtype::Float32, nbuf, 4, 0.0, 1.0, 1), ErrorCode::Dtype);
  EXPECT_DOUBLE_EQ(nbuf[0], 7.0);
  EXPECT_DOUBLE_EQ(nbuf[1], 8.0);
  EXPECT_DOUBLE_EQ(nbuf[2], 9.0);
  EXPECT_DOUBLE_EQ(nbuf[3], 10.0);
}

// Smoke: same engine as Uniform_internal.cpp (mt19937 + uniform_real_distribution).
// Not a published baseline buffer. Same-seed equality of two calls is not the check.
TEST(ArrayFillOperate, UniformMt19937Engine) {
  std::mt19937 eng(7);
  std::uniform_real_distribution<double> distro(0.0, 1.0);
  const double first = distro(eng);
  double out[2] = {0.0, 0.0};
  ASSERT_EQ(uniform_(Dtype::Float64, out, 2, 0.0, 1.0, 7), ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(out[0], first);
  std::mt19937 eng2(7);
  std::uniform_real_distribution<double> distro2(0.0, 1.0);
  (void)distro2(eng2);
  EXPECT_DOUBLE_EQ(out[1], distro2(eng2));
  EXPECT_EQ(uniform_(Dtype::Float32, out, 2, 0.0, 1.0, 7), ErrorCode::Dtype);
}
