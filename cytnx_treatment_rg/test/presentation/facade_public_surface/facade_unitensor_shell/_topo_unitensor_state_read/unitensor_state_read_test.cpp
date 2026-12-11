#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

TEST(unitensor_state_read, LayoutRank) {
  cytnx::UniTensor t;
  t.init({2, 3}, cytnx::ssot::Dtype::Float64);
  EXPECT_EQ(t.layout().rank, 2u);
  EXPECT_EQ(t.shape()[1], 3u);
}
