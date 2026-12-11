#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"

TEST(symmetry_rule_apply, U1Combine) {
  cytnx::Symmetry s = cytnx::Symmetry::u1();
  EXPECT_EQ(s.combine_rule(1, 2, false), 3);
  EXPECT_TRUE(s == s.clone());
  EXPECT_FALSE(s != s.clone());
}
