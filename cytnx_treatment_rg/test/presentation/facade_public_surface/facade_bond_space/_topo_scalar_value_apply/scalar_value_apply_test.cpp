#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"

TEST(scalar_value_apply, RealAndRange) {
  cytnx::Scalar s(3.5);
  EXPECT_DOUBLE_EQ(s.real(), 3.5);
  cytnx::Accessor a = cytnx::Accessor::range(1, 3);
  EXPECT_EQ(a.spec().size(), 2u);
}
