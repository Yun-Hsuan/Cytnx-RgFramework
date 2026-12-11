#include <gtest/gtest.h>
#include <cstdint>
#include "impl/modeling/array_stat_histogram/array_stat_histogram.hpp"

using cytnx::modeling::array_stat_histogram::histogram_1d_f64;
using cytnx::ssot::ErrorCode;

// Edges and bin walk copied from stat.hpp / histogram.cpp. 2d histogram is a gap.
TEST(ArrayStatHistogram, OneDCountsAndEdges) {
  const double data[2] = {0.5, 1.5};
  const auto h = histogram_1d_f64(data, 2, 2, 0.0, 2.0);
  ASSERT_EQ(h.code, ErrorCode::Ok);
  ASSERT_EQ(h.counts.size(), 2u);
  ASSERT_EQ(h.edges.size(), 2u);
  EXPECT_DOUBLE_EQ(h.edges[0], 0.0);
  EXPECT_DOUBLE_EQ(h.edges[1], 1.0);
  EXPECT_DOUBLE_EQ(h.counts[0], 1.0);
  EXPECT_DOUBLE_EQ(h.counts[1], 1.0);
  EXPECT_EQ(histogram_1d_f64(data, 2, 2, 2.0, 0.0).code, ErrorCode::Invalid);
}
