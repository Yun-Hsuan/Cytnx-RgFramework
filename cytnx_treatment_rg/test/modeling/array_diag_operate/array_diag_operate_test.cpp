#include <gtest/gtest.h>
#include <cmath>
#include <vector>
#include "impl/modeling/array_diag_operate/array_diag_operate.hpp"

using cytnx::modeling::diag_inv;
using cytnx::modeling::normalize_diag;
using cytnx::ssot::ErrorCode;

// Self-oracle. No baseline normalize gtest publishes {0.6, 0.8}.
TEST(ArrayDiagOperate, NormalizeDiagSelf) {
  std::vector<double> s{3.0, 4.0};
  ASSERT_EQ(normalize_diag(s.data(), s.size()), ErrorCode::Ok);
  EXPECT_NEAR(s[0], 0.6, 1e-12);
  EXPECT_NEAR(s[1], 0.8, 1e-12);
  EXPECT_NEAR(std::sqrt(s[0] * s[0] + s[1] * s[1]), 1.0, 1e-12);
}

// Self-oracle. No baseline diag-inverse gtest publishes {0.5, -0.25}.
TEST(ArrayDiagOperate, DiagInvSelf) {
  std::vector<double> s{2.0, -4.0};
  ASSERT_EQ(diag_inv(s.data(), s.size(), 1e-15), ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(s[0], 0.5);
  EXPECT_DOUBLE_EQ(s[1], -0.25);
  s[0] = 0.0;
  EXPECT_EQ(diag_inv(s.data(), 1, 1e-15), ErrorCode::Invalid);
}
