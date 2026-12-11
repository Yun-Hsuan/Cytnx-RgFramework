#include <gtest/gtest.h>
#include <cstdint>
#include <vector>
#include "impl/modeling/array_algo_arrange/array_algo_arrange.hpp"

using cytnx::modeling::array_algo_arrange::concatenate_1d_f64;
using cytnx::modeling::array_algo_arrange::hsplit_f64;
using cytnx::modeling::array_algo_arrange::hstack_f64;
using cytnx::modeling::array_algo_arrange::sort_last_f64;
using cytnx::modeling::array_algo_arrange::vsplit_f64;
using cytnx::modeling::array_algo_arrange::vstack_f64;
using cytnx::ssot::ErrorCode;

TEST(ArrayAlgoArrange, SortLastAxis) {
  const double v[3] = {3.0, 1.0, 2.0};
  const std::uint64_t shape[1] = {3};
  const auto s = sort_last_f64(v, 1, shape);
  ASSERT_EQ(s.code, ErrorCode::Ok);
  ASSERT_EQ(s.data.size(), 3u);
  EXPECT_DOUBLE_EQ(s.data[0], 1.0);
  EXPECT_DOUBLE_EQ(s.data[1], 2.0);
  EXPECT_DOUBLE_EQ(s.data[2], 3.0);

  const double m[4] = {3.0, 1.0, 2.0, 0.0};
  const std::uint64_t ms[2] = {2, 2};
  const auto sm = sort_last_f64(m, 2, ms);
  ASSERT_EQ(sm.code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(sm.data[0], 1.0);
  EXPECT_DOUBLE_EQ(sm.data[1], 3.0);
  EXPECT_DOUBLE_EQ(sm.data[2], 0.0);
  EXPECT_DOUBLE_EQ(sm.data[3], 2.0);

  const double scalar = 4.0;
  const auto sc = sort_last_f64(&scalar, 0, nullptr);
  ASSERT_EQ(sc.code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(sc.data[0], 4.0);
  EXPECT_EQ(sort_last_f64(nullptr, 1, shape).code, ErrorCode::Invalid);
}

TEST(ArrayAlgoArrange, Concatenate1d) {
  const double a[2] = {1.0, 2.0};
  const double b[1] = {3.0};
  const auto c = concatenate_1d_f64(a, 1, 2, b, 1, 1);
  ASSERT_EQ(c.code, ErrorCode::Ok);
  ASSERT_EQ(c.data.size(), 3u);
  EXPECT_DOUBLE_EQ(c.data[0], 1.0);
  EXPECT_DOUBLE_EQ(c.data[1], 2.0);
  EXPECT_DOUBLE_EQ(c.data[2], 3.0);
  EXPECT_EQ(concatenate_1d_f64(a, 2, 2, b, 1, 1).code, ErrorCode::Extent);
}

TEST(ArrayAlgoArrange, StackAndSplit) {
  const double a[2] = {1.0, 2.0};
  const double b[2] = {3.0, 4.0};
  const auto v = vstack_f64(a, 1, 2, b, 1, 2);
  ASSERT_EQ(v.code, ErrorCode::Ok);
  EXPECT_EQ(v.rows, 2u);
  EXPECT_EQ(v.cols, 2u);
  EXPECT_DOUBLE_EQ(v.data[0], 1.0);
  EXPECT_DOUBLE_EQ(v.data[3], 4.0);
  EXPECT_EQ(vstack_f64(a, 1, 2, b, 2, 1).code, ErrorCode::Extent);

  const double c0[2] = {1.0, 2.0};
  const double c1[2] = {3.0, 4.0};
  const auto h = hstack_f64(c0, 2, 1, c1, 2, 1);
  ASSERT_EQ(h.code, ErrorCode::Ok);
  EXPECT_EQ(h.rows, 2u);
  EXPECT_EQ(h.cols, 2u);
  EXPECT_DOUBLE_EQ(h.data[0], 1.0);
  EXPECT_DOUBLE_EQ(h.data[1], 3.0);
  EXPECT_DOUBLE_EQ(h.data[2], 2.0);
  EXPECT_DOUBLE_EQ(h.data[3], 4.0);

  const double mat[6] = {1, 2, 3, 4, 5, 6};
  const std::uint64_t vd[2] = {1, 2};
  const auto vs = vsplit_f64(mat, 3, 2, vd, 2);
  ASSERT_EQ(vs.code, ErrorCode::Ok);
  ASSERT_EQ(vs.parts.size(), 2u);
  EXPECT_DOUBLE_EQ(vs.parts[0].data[0], 1.0);
  EXPECT_DOUBLE_EQ(vs.parts[1].data[0], 3.0);
  EXPECT_EQ(vsplit_f64(mat, 3, 2, vd, 1).code, ErrorCode::Extent);

  const double wide[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  const std::uint64_t hd[2] = {1, 3};
  const auto hs = hsplit_f64(wide, 2, 4, hd, 2);
  ASSERT_EQ(hs.code, ErrorCode::Ok);
  ASSERT_EQ(hs.parts.size(), 2u);
  EXPECT_EQ(hs.parts[0].cols, 1u);
  EXPECT_DOUBLE_EQ(hs.parts[0].data[0], 1.0);
  EXPECT_EQ(hs.parts[1].cols, 3u);
  EXPECT_DOUBLE_EQ(hs.parts[1].data[0], 2.0);
  const std::uint64_t bad[2] = {1, 1};
  EXPECT_EQ(hsplit_f64(wide, 2, 4, bad, 2).code, ErrorCode::Extent);
}
