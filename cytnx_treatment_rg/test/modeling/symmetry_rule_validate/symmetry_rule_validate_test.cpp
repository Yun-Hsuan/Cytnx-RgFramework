#include <gtest/gtest.h>
#include "impl/modeling/symmetry_rule_validate/symmetry_rule_validate.hpp"

using cytnx::modeling::scan_symmetry;
using cytnx::ssot::BondDir;
using cytnx::ssot::BondSpec;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::SymmetryKind;

TEST(SymmetryRuleValidate, AllNoneNotSym) {
  BondSpec bonds[2] = {
      {BondDir::Regular, SymmetryKind::None, 2, false},
      {BondDir::Regular, SymmetryKind::None, 2, false},
  };
  const auto s = scan_symmetry(bonds, 2);
  EXPECT_EQ(s.code, ErrorCode::Ok);
  EXPECT_FALSE(s.is_sym);
  EXPECT_FALSE(s.is_fermionic);
}

TEST(SymmetryRuleValidate, AllU1IsSym) {
  BondSpec bonds[2] = {
      {BondDir::Ket, SymmetryKind::U1, 2, true},
      {BondDir::Bra, SymmetryKind::U1, 2, true},
  };
  const auto s = scan_symmetry(bonds, 2);
  EXPECT_EQ(s.code, ErrorCode::Ok);
  EXPECT_TRUE(s.is_sym);
  EXPECT_FALSE(s.is_fermionic);
}

TEST(SymmetryRuleValidate, MixNoneU1Invalid) {
  BondSpec bonds[2] = {
      {BondDir::Ket, SymmetryKind::U1, 2, true},
      {BondDir::Bra, SymmetryKind::None, 2, false},
  };
  const auto s = scan_symmetry(bonds, 2);
  EXPECT_EQ(s.code, ErrorCode::Invalid);
}

TEST(SymmetryRuleValidate, FermionParityIsFermionic) {
  BondSpec bonds[2] = {
      {BondDir::Ket, SymmetryKind::FermionParity, 2, true},
      {BondDir::Bra, SymmetryKind::FermionParity, 2, true},
  };
  const auto s = scan_symmetry(bonds, 2);
  EXPECT_EQ(s.code, ErrorCode::Ok);
  EXPECT_TRUE(s.is_sym);
  EXPECT_TRUE(s.is_fermionic);
}
