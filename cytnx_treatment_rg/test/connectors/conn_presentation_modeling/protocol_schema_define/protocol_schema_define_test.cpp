#include <gtest/gtest.h>
#include "impl/connectors/conn_presentation_modeling/protocol_schema_define/protocol_schema_define.hpp"

TEST(protocol_schema_define, WireStructsHoldStatus) {
  cytnx::conn_presentation_modeling::MatmulWire wire{};
  wire.code = cytnx::ssot::ErrorCode::Ok;
  wire.dtype = cytnx::ssot::Dtype::Float64;
  EXPECT_EQ(wire.code, cytnx::ssot::ErrorCode::Ok);
  EXPECT_EQ(wire.dtype, cytnx::ssot::Dtype::Float64);
  cytnx::conn_presentation_modeling::ArrangeWire arrange{};
  arrange.code = cytnx::ssot::ErrorCode::Ok;
  arrange.rows = 2;
  arrange.cols = 2;
  EXPECT_EQ(arrange.rows, 2u);
}
