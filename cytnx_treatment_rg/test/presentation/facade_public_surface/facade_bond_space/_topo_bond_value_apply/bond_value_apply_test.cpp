#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"

TEST(bond_value_apply, DimAndClone) {
  cytnx::Bond b(4);
  EXPECT_EQ(b.dim(), 4u);
  cytnx::Bond c = b.clone();
  EXPECT_TRUE(b == c);
  EXPECT_FALSE(b != c);
}
