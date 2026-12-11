#include <gtest/gtest.h>
#include "impl/connectors/conn_presentation_modeling/protocol_adapt_reverse/protocol_adapt_reverse.hpp"

TEST(protocol_adapt_reverse, ReverseNoopReturns) {
  cytnx::conn_presentation_modeling::reverse_noop();
  SUCCEED();
}
