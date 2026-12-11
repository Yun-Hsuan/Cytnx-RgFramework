#include <gtest/gtest.h>
#include "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
#include "impl/modeling/physics_operator_build/physics_operator_build.hpp"

using cytnx::modeling::UtKind;
using cytnx::modeling::init_identity;
using cytnx::modeling::build_pauli;
using cytnx::modeling::PauliGate;
using cytnx::ssot::BondDir;
using cytnx::ssot::BondSpec;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::SymmetryKind;

TEST(UnitensorIdentityState, DenseInitOkNoSym) {
  BondSpec bonds[2] = {
      {BondDir::Regular, SymmetryKind::None, 2, false},
      {BondDir::Regular, SymmetryKind::None, 2, false},
  };
  const auto r = init_identity(bonds, 2, 1, false, Dtype::Float64);
  EXPECT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.kind, UtKind::Dense);
  EXPECT_EQ(r.meta.n_bonds, 2u);
  EXPECT_FALSE(r.meta.is_diag);
}

TEST(UnitensorIdentityState, DenseWithQnumsInvalid) {
  BondSpec bonds[2] = {
      {BondDir::Regular, SymmetryKind::None, 2, true},
      {BondDir::Regular, SymmetryKind::None, 2, false},
  };
  const auto r = init_identity(bonds, 2, 1, false, Dtype::Float64);
  EXPECT_EQ(r.code, ErrorCode::Invalid);
  EXPECT_EQ(r.kind, UtKind::Dense);
}

TEST(UnitensorIdentityState, BlockIsDiagIllegalRankInvalid) {
  BondSpec bonds[2] = {
      {BondDir::Ket, SymmetryKind::U1, 2, true},
      {BondDir::Bra, SymmetryKind::U1, 2, true},
  };
  // is_diag with rowrank != 1 -> Invalid (baseline BlockUniTensor rule class).
  const auto r = init_identity(bonds, 2, 0, true, Dtype::Float64);
  EXPECT_EQ(r.code, ErrorCode::Invalid);
  EXPECT_EQ(r.kind, UtKind::Block);
}

TEST(UnitensorIdentityState, FermionKindOkP4) {
  BondSpec bonds[2] = {
      {BondDir::Ket, SymmetryKind::FermionParity, 2, true},
      {BondDir::Bra, SymmetryKind::FermionParity, 2, true},
  };
  const auto r = init_identity(bonds, 2, 1, false, Dtype::Float64);
  EXPECT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.kind, UtKind::Fermion);
}

TEST(UnitensorIdentityState, PauliMetaComplex128Dense2x2) {
  const auto fx = build_pauli(PauliGate::X);
  EXPECT_EQ(fx.code, ErrorCode::Ok);
  EXPECT_EQ(fx.meta.dtype, Dtype::Complex128);
  EXPECT_EQ(fx.layout.dims[0], 2u);
  EXPECT_EQ(fx.layout.dims[1], 2u);
  EXPECT_TRUE(fx.layout.row_major);
  EXPECT_EQ(fx.meta.n_bonds, 2u);
}
