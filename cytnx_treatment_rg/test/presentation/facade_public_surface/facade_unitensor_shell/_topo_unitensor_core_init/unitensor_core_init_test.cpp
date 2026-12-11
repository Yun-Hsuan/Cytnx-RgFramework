#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

TEST(unitensor_core_init, InitShape) {
  cytnx::UniTensor t;
  t.init({2, 2}, cytnx::ssot::Dtype::Float64);
  EXPECT_EQ(t.rank(), 2u);
  EXPECT_EQ(t.size(), 4u);
}
