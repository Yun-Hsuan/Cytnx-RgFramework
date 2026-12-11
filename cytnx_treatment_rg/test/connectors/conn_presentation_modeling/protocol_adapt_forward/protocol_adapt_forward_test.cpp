#include <cstdint>
#include <gtest/gtest.h>
#include "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"

TEST(protocol_adapt_forward, MatmulWireKeepsLockedProduct) {
  double a[4] = {1.0, 2.0, 3.0, 4.0};
  double b[4] = {5.0, 6.0, 7.0, 8.0};
  cytnx::ssot::RankNLayout layout = cytnx::ssot::contiguous_rank2(2, 2);
  auto wire = cytnx::conn_presentation_modeling::adapt_forward_matmul(
      cytnx::ssot::Dtype::Float64, cytnx::ssot::Dtype::Float64, layout, layout, a, b);
  ASSERT_EQ(wire.code, cytnx::ssot::ErrorCode::Ok);
  const auto* out = static_cast<const double*>(wire.data);
  EXPECT_DOUBLE_EQ(out[0], 19.0);
  EXPECT_DOUBLE_EQ(out[1], 22.0);
  EXPECT_DOUBLE_EQ(out[2], 43.0);
  EXPECT_DOUBLE_EQ(out[3], 50.0);
}
