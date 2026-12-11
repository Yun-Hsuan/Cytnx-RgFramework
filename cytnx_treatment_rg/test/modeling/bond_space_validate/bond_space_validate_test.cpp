#include <gtest/gtest.h>
#include "impl/modeling/bond_space_validate/bond_space_validate.hpp"

using cytnx::modeling::any_bond_has_qnums;
using cytnx::modeling::validate_bond_space;
using cytnx::ssot::BondDir;
using cytnx::ssot::BondSpec;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::SymmetryKind;

TEST(BondSpaceValidate, TwoBondsDim2Ok) {
  BondSpec bonds[2] = {
      {BondDir::Regular, SymmetryKind::None, 2, false},
      {BondDir::Regular, SymmetryKind::None, 2, false},
  };
  EXPECT_EQ(validate_bond_space(bonds, 2), ErrorCode::Ok);
}

TEST(BondSpaceValidate, DimZeroExtent) {
  BondSpec bonds[1] = {{BondDir::Regular, SymmetryKind::None, 0, false}};
  EXPECT_EQ(validate_bond_space(bonds, 1), ErrorCode::Extent);
}

TEST(BondSpaceValidate, AnyBondHasQnums) {
  BondSpec with_qn[2] = {
      {BondDir::Regular, SymmetryKind::None, 2, true},
      {BondDir::Regular, SymmetryKind::None, 2, false},
  };
  BondSpec no_qn[2] = {
      {BondDir::Regular, SymmetryKind::None, 2, false},
      {BondDir::Regular, SymmetryKind::None, 2, false},
  };
  EXPECT_TRUE(any_bond_has_qnums(with_qn, 2));
  EXPECT_FALSE(any_bond_has_qnums(no_qn, 2));
}
