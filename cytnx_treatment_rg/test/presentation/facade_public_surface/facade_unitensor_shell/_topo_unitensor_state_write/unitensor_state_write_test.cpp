#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

TEST(unitensor_state_write, CloneKeepsShape) {
  cytnx::UniTensor t;
  t.init({2, 2}, cytnx::ssot::Dtype::Float64);
  cytnx::UniTensor copy = t.clone();
  EXPECT_EQ(copy.size(), 4u);
  EXPECT_FALSE(copy.same_data(t));
}
