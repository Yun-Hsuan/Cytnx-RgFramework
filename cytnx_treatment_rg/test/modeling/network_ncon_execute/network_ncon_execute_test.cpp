#include <gtest/gtest.h>
#include <cstdint>
#include <vector>
#include "impl/modeling/network_ncon_execute/network_ncon_execute.hpp"

using cytnx::modeling::network_ncon_execute::NconIn;
using cytnx::modeling::network_ncon_execute::ncon_dense_f64;
using cytnx::ssot::ErrorCode;

// ncon_test.h NconDenseUtDefaultOrder and NconDenseUtSpecifiedOrder.
// Stored Float64 because every value is real. optimize=true stays a gap.
TEST(NetworkNconExecute, DefaultAndSpecifiedOrder) {
  std::vector<double> a(8);
  for (int i = 0; i < 8; ++i) a[static_cast<std::size_t>(i)] = static_cast<double>(i);
  const double b[4] = {1, 1, 1, 1};
  const double c[4] = {1, 0, 0, 1};
  NconIn ts[3];
  ts[0] = {a.data(), 8, 3, {2, 2, 2, 0, 0, 0, 0, 0}, {-1, -2, 2, 0, 0, 0, 0, 0}};
  ts[1] = {b, 4, 2, {2, 2, 0, 0, 0, 0, 0, 0}, {2, 1, 0, 0, 0, 0, 0, 0}};
  ts[2] = {c, 4, 2, {2, 2, 0, 0, 0, 0, 0, 0}, {1, -3, 0, 0, 0, 0, 0, 0}};
  const double ans[8] = {1, 1, 5, 5, 9, 9, 13, 13};

  const auto def = ncon_dense_f64(ts, 3, nullptr, 0, false, false);
  ASSERT_EQ(def.code, ErrorCode::Ok);
  ASSERT_EQ(def.data.size(), 8u);
  for (int i = 0; i < 8; ++i) EXPECT_NEAR(def.data[static_cast<std::size_t>(i)], ans[i], 1e-12);

  const int order[2] = {2, 1};
  const auto spec = ncon_dense_f64(ts, 3, order, 2, false, false);
  ASSERT_EQ(spec.code, ErrorCode::Ok);
  ASSERT_EQ(spec.data.size(), 8u);
  for (int i = 0; i < 8; ++i) EXPECT_NEAR(spec.data[static_cast<std::size_t>(i)], ans[i], 1e-12);

  EXPECT_EQ(ncon_dense_f64(ts, 3, nullptr, 0, true, false).code, ErrorCode::Internal);
}
