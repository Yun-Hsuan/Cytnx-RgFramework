#include <gtest/gtest.h>
#include <cmath>
#include "impl/modeling/bond_space_validate/bond_space_validate.hpp"
#include "impl/modeling/physics_operator_build/physics_operator_build.hpp"
#include "impl/modeling/symmetry_rule_validate/symmetry_rule_validate.hpp"

using cytnx::modeling::GateFixture;
using cytnx::modeling::PauliGate;
using cytnx::modeling::build_cntl_2q;
using cytnx::modeling::build_hadamard;
using cytnx::modeling::build_pauli;
using cytnx::modeling::build_sn_shalf;
using cytnx::modeling::build_sn_shalf_qn;
using cytnx::modeling::build_sp_shalf;
using cytnx::modeling::build_sp_shalf_qn;
using cytnx::modeling::build_swap;
using cytnx::modeling::build_sz_shalf;
using cytnx::modeling::build_sz_shalf_qn;
using cytnx::modeling::build_toffoli;
using cytnx::modeling::scan_symmetry;
using cytnx::modeling::validate_bond_space;
using cytnx::ssot::BondDir;
using cytnx::ssot::BondSpec;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::SymmetryKind;

static void expect_c128_2x2_meta(const cytnx::modeling::GateFixture& fx) {
  EXPECT_EQ(fx.code, ErrorCode::Ok);
  EXPECT_EQ(fx.meta.dtype, Dtype::Complex128);
  EXPECT_EQ(fx.layout.dims[0], 2u);
  EXPECT_EQ(fx.layout.dims[1], 2u);
  EXPECT_TRUE(fx.layout.row_major);
  EXPECT_EQ(fx.meta.n_bonds, 2u);
}

// qgates pauli X. Not PhysicsSpin.HalfComponents.
TEST(PhysicsOperatorBuild, CasePortPXPauliX) {
  const auto fx = build_pauli(PauliGate::X);
  expect_c128_2x2_meta(fx);
  EXPECT_DOUBLE_EQ(fx.buf[0], 0.0);
  EXPECT_DOUBLE_EQ(fx.buf[1], 0.0);
  EXPECT_DOUBLE_EQ(fx.buf[2], 1.0);
  EXPECT_DOUBLE_EQ(fx.buf[3], 0.0);
  EXPECT_DOUBLE_EQ(fx.buf[4], 1.0);
  EXPECT_DOUBLE_EQ(fx.buf[5], 0.0);
  EXPECT_DOUBLE_EQ(fx.buf[6], 0.0);
  EXPECT_DOUBLE_EQ(fx.buf[7], 0.0);
}

// qgates pauli Y. Not PhysicsSpin.HalfComponents.
TEST(PhysicsOperatorBuild, CasePortPYPauliY) {
  const auto fy = build_pauli(PauliGate::Y);
  expect_c128_2x2_meta(fy);
  EXPECT_DOUBLE_EQ(fy.buf[2], 0.0);
  EXPECT_DOUBLE_EQ(fy.buf[3], -1.0);
  EXPECT_DOUBLE_EQ(fy.buf[4], 0.0);
  EXPECT_DOUBLE_EQ(fy.buf[5], 1.0);
}

// qgates pauli Z. Not PhysicsSpin.HalfComponents.
TEST(PhysicsOperatorBuild, CasePortPZPauliZ) {
  const auto fz = build_pauli(PauliGate::Z);
  expect_c128_2x2_meta(fz);
  EXPECT_DOUBLE_EQ(fz.buf[0], 1.0);
  EXPECT_DOUBLE_EQ(fz.buf[1], 0.0);
  EXPECT_DOUBLE_EQ(fz.buf[6], -1.0);
  EXPECT_DOUBLE_EQ(fz.buf[7], 0.0);
}

// Source body of the named Hadamard. No baseline gtest publishes it.
TEST(PhysicsOperatorBuild, CasePortHHadamard) {
  const auto h = build_hadamard();
  expect_c128_2x2_meta(h);
  EXPECT_DOUBLE_EQ(h.buf[0], 1.0);
  EXPECT_DOUBLE_EQ(h.buf[1], 0.0);
  EXPECT_DOUBLE_EQ(h.buf[2], 1.0);
  EXPECT_DOUBLE_EQ(h.buf[3], 0.0);
  EXPECT_DOUBLE_EQ(h.buf[4], 1.0);
  EXPECT_DOUBLE_EQ(h.buf[5], 0.0);
  EXPECT_DOUBLE_EQ(h.buf[6], -1.0);
  EXPECT_DOUBLE_EQ(h.buf[7], 0.0);
}

// Sz_shalf(conserve_qns=false) is pauli z real, diag(1, -1). Not HalfComponents.
TEST(PhysicsOperatorBuild, CasePortSZNoQn) {
  const auto sz = build_sz_shalf();
  expect_c128_2x2_meta(sz);
  EXPECT_DOUBLE_EQ(sz.buf[0], 1.0);
  EXPECT_DOUBLE_EQ(sz.buf[1], 0.0);
  EXPECT_DOUBLE_EQ(sz.buf[6], -1.0);
  EXPECT_DOUBLE_EQ(sz.buf[7], 0.0);
}

// Sp_shalf without QN. Source body, not a spin gtest.
TEST(PhysicsOperatorBuild, CasePortSPNoQn) {
  const auto sp = build_sp_shalf();
  expect_c128_2x2_meta(sp);
  EXPECT_DOUBLE_EQ(sp.buf[2], 1.0);
  EXPECT_DOUBLE_EQ(sp.buf[3], 0.0);
  EXPECT_DOUBLE_EQ(sp.buf[0], 0.0);
  EXPECT_DOUBLE_EQ(sp.buf[4], 0.0);
  EXPECT_DOUBLE_EQ(sp.buf[6], 0.0);
}

// Dtype reject for pauli Z. Not a numeric cross-port.
TEST(PhysicsOperatorBuild, CasePortP1PauliZDtype) {
  const auto zc = build_pauli(PauliGate::Z);
  EXPECT_DOUBLE_EQ(zc.buf[0], 1.0);
  EXPECT_DOUBLE_EQ(zc.buf[1], 0.0);
  EXPECT_DOUBLE_EQ(zc.buf[6], -1.0);
  EXPECT_DOUBLE_EQ(zc.buf[7], 0.0);
  const auto zr = build_pauli(PauliGate::Z, Dtype::Float64);
  EXPECT_EQ(zr.code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(zr.buf[0], 1.0);
  EXPECT_DOUBLE_EQ(zr.buf[1], 0.0);
  EXPECT_DOUBLE_EQ(zr.buf[2], 0.0);
  EXPECT_DOUBLE_EQ(zr.buf[3], -1.0);
}

// Pauli X stored as Float64. Not HalfComponents.
TEST(PhysicsOperatorBuild, CasePortP1xPauliXFloat64) {
  const auto xr = build_pauli(PauliGate::X, Dtype::Float64);
  EXPECT_EQ(xr.code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(xr.buf[0], 0.0);
  EXPECT_DOUBLE_EQ(xr.buf[1], 1.0);
  EXPECT_DOUBLE_EQ(xr.buf[2], 1.0);
  EXPECT_DOUBLE_EQ(xr.buf[3], 0.0);
  const auto xc = build_pauli(PauliGate::X);
  EXPECT_DOUBLE_EQ(xc.buf[2], 1.0);
  EXPECT_DOUBLE_EQ(xc.buf[4], 1.0);
}

// Sn_shalf without QN. Source body, not a spin gtest.
TEST(PhysicsOperatorBuild, CasePortSNNoQn) {
  const auto sn = build_sn_shalf();
  expect_c128_2x2_meta(sn);
  EXPECT_DOUBLE_EQ(sn.buf[4], 1.0);
  EXPECT_DOUBLE_EQ(sn.buf[5], 0.0);
  EXPECT_DOUBLE_EQ(sn.buf[0], 0.0);
  EXPECT_DOUBLE_EQ(sn.buf[2], 0.0);
  EXPECT_DOUBLE_EQ(sn.buf[6], 0.0);
}

// Source-body reproduction of qgates::swap. No gtest calls swap.
TEST(PhysicsOperatorBuild, CasePortW1SwapFlat) {
  const auto sw = build_swap();
  EXPECT_EQ(sw.code, ErrorCode::Ok);
  EXPECT_EQ(sw.dtype, Dtype::Complex128);
  EXPECT_EQ(sw.n_stored, 32u);
  EXPECT_EQ(sw.meta.n_bonds, 4u);
  EXPECT_EQ(sw.meta.rowrank, 2u);
  const int ones_k[] = {0, 15, 6, 9};
  for (int k : ones_k) {
    EXPECT_DOUBLE_EQ(sw.buf[2 * k], 1.0);
    EXPECT_DOUBLE_EQ(sw.buf[2 * k + 1], 0.0);
  }
  EXPECT_DOUBLE_EQ(sw.buf[2], 0.0);
  EXPECT_DOUBLE_EQ(sw.buf[3], 0.0);
}

// Source-body reproduction of qgates::toffoli. No gtest calls toffoli.
TEST(PhysicsOperatorBuild, CasePortTf1Toffoli) {
  const auto tf = build_toffoli();
  EXPECT_EQ(tf.code, ErrorCode::Ok);
  EXPECT_EQ(tf.dtype, Dtype::Float64);
  EXPECT_EQ(tf.n_stored, 64u);
  EXPECT_EQ(tf.meta.n_bonds, 6u);
  EXPECT_EQ(tf.meta.rowrank, 3u);
  for (int i = 0; i < 6; ++i) {
    EXPECT_DOUBLE_EQ(tf.buf[i * 8 + i], 1.0);
  }
  EXPECT_DOUBLE_EQ(tf.buf[55], 1.0);
  EXPECT_DOUBLE_EQ(tf.buf[62], 1.0);
  EXPECT_DOUBLE_EQ(tf.buf[1], 0.0);
  for (int i = 0; i < 64; ++i) {
    const bool is_one = (i < 48 && i % 9 == 0) || i == 55 || i == 62;
    if (!is_one) EXPECT_DOUBLE_EQ(tf.buf[i], 0.0);
  }
}

// Source-body reproduction of qgates::cntl_gate_2q. No gtest calls it.
TEST(PhysicsOperatorBuild, CasePortCg1CntlHadamard) {
  const auto cg = build_cntl_2q(build_hadamard());
  EXPECT_EQ(cg.code, ErrorCode::Ok);
  EXPECT_EQ(cg.dtype, Dtype::Complex128);
  EXPECT_EQ(cg.n_stored, 32u);
  EXPECT_EQ(cg.meta.n_bonds, 4u);
  EXPECT_EQ(cg.meta.rowrank, 2u);
  const int ones_k[] = {0, 5, 10, 11, 14};
  for (int k : ones_k) {
    EXPECT_DOUBLE_EQ(cg.buf[2 * k], 1.0);
    EXPECT_DOUBLE_EQ(cg.buf[2 * k + 1], 0.0);
  }
  EXPECT_DOUBLE_EQ(cg.buf[2 * 15], -1.0);
  EXPECT_DOUBLE_EQ(cg.buf[2 * 15 + 1], 0.0);
  for (int k = 0; k < 16; ++k) {
    const bool named = k == 0 || k == 5 || k == 10 || k == 11 || k == 14 || k == 15;
    if (!named) {
      EXPECT_DOUBLE_EQ(cg.buf[2 * k], 0.0);
      EXPECT_DOUBLE_EQ(cg.buf[2 * k + 1], 0.0);
    }
  }

  const auto zc = build_cntl_2q(build_pauli(PauliGate::Z, Dtype::Float64));
  EXPECT_EQ(zc.code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(zc.buf[2 * 10], 1.0);
  EXPECT_DOUBLE_EQ(zc.buf[2 * 10 + 1], 0.0);
  EXPECT_DOUBLE_EQ(zc.buf[2 * 11], 0.0);
  EXPECT_DOUBLE_EQ(zc.buf[2 * 11 + 1], 0.0);
  EXPECT_DOUBLE_EQ(zc.buf[2 * 14], 0.0);
  EXPECT_DOUBLE_EQ(zc.buf[2 * 14 + 1], 0.0);
  EXPECT_DOUBLE_EQ(zc.buf[2 * 15], -1.0);
  EXPECT_DOUBLE_EQ(zc.buf[2 * 15 + 1], 0.0);

  GateFixture bad{};
  bad.code = ErrorCode::Invalid;
  const auto rejected = build_cntl_2q(bad);
  EXPECT_EQ(rejected.code, ErrorCode::Invalid);
  EXPECT_EQ(rejected.n_stored, 0u);
  EXPECT_DOUBLE_EQ(rejected.buf[0], 0.0);
}

// Source body of Sz_shalf(conserve_qns=true). HalfComponents does not publish charges.
TEST(PhysicsOperatorBuild, CasePortQzSzConserve) {
  const auto sz = build_sz_shalf_qn();
  EXPECT_EQ(sz.code, ErrorCode::Ok);
  EXPECT_EQ(sz.n_bonds, 2u);
  EXPECT_FALSE(sz.has_aux);
  EXPECT_EQ(sz.qnum[0], 1);
  EXPECT_EQ(sz.qnum[1], -1);
  EXPECT_EQ(sz.deg[0], 1u);
  EXPECT_EQ(sz.deg[1], 1u);
  EXPECT_DOUBLE_EQ(sz.block0, 0.5);
  EXPECT_DOUBLE_EQ(sz.block1, -0.5);
  EXPECT_EQ(sz.meta.bonds[0].sym, SymmetryKind::U1);
  EXPECT_EQ(sz.meta.bonds[1].sym, SymmetryKind::U1);
  EXPECT_EQ(sz.meta.bonds[0].dir, BondDir::Ket);
  EXPECT_EQ(sz.meta.bonds[1].dir, BondDir::Bra);
  EXPECT_EQ(sz.meta.bonds[0].dim, 2u);
  EXPECT_TRUE(sz.meta.bonds[0].has_qnums);
  EXPECT_TRUE(sz.meta.bonds[1].has_qnums);
}

// Source body of Sp_shalf conserve-QN aux L/l and R/r. Not a gtest.
TEST(PhysicsOperatorBuild, CasePortQpSpAux) {
  const auto left = build_sp_shalf_qn("L");
  const auto left_fold = build_sp_shalf_qn("l");
  EXPECT_EQ(left.code, ErrorCode::Ok);
  EXPECT_EQ(left_fold.code, ErrorCode::Ok);
  EXPECT_EQ(left.n_bonds, 3u);
  EXPECT_TRUE(left.has_aux);
  EXPECT_EQ(left.aux_dir, BondDir::Ket);
  EXPECT_EQ(left.aux_qnum, 1);
  EXPECT_DOUBLE_EQ(left.block0, 0.0);
  EXPECT_DOUBLE_EQ(left.block1, 1.0);
  EXPECT_EQ(left_fold.aux_dir, BondDir::Ket);
  EXPECT_EQ(left_fold.aux_qnum, 1);
  EXPECT_DOUBLE_EQ(left_fold.block1, 1.0);

  const auto right = build_sp_shalf_qn("R");
  const auto right_fold = build_sp_shalf_qn("r");
  EXPECT_EQ(right.code, ErrorCode::Ok);
  EXPECT_EQ(right_fold.code, ErrorCode::Ok);
  EXPECT_EQ(right.aux_dir, BondDir::Bra);
  EXPECT_EQ(right.aux_qnum, -1);
  EXPECT_DOUBLE_EQ(right.block0, 0.0);
  EXPECT_DOUBLE_EQ(right.block1, 1.0);
  EXPECT_EQ(right_fold.aux_dir, BondDir::Bra);
  EXPECT_EQ(right_fold.aux_qnum, -1);
}

// Source body of Sn_shalf conserve-QN aux. Not a gtest.
TEST(PhysicsOperatorBuild, CasePortQsnSnAux) {
  const auto left = build_sn_shalf_qn("L");
  const auto right = build_sn_shalf_qn("R");
  EXPECT_EQ(left.code, ErrorCode::Ok);
  EXPECT_EQ(right.code, ErrorCode::Ok);
  EXPECT_EQ(left.n_bonds, 3u);
  EXPECT_TRUE(left.has_aux);
  EXPECT_EQ(left.aux_dir, BondDir::Ket);
  EXPECT_EQ(left.aux_qnum, -1);
  EXPECT_DOUBLE_EQ(left.block0, 1.0);
  EXPECT_DOUBLE_EQ(left.block1, 0.0);
  EXPECT_EQ(right.aux_dir, BondDir::Bra);
  EXPECT_EQ(right.aux_qnum, 1);
  EXPECT_DOUBLE_EQ(right.block0, 1.0);
  EXPECT_DOUBLE_EQ(right.block1, 0.0);
}

// Error-code check. Not a numeric cross-port.
TEST(PhysicsOperatorBuild, CasePortQxAuxReject) {
  const auto bad_sp = build_sp_shalf_qn("x");
  const auto null_sp = build_sp_shalf_qn(nullptr);
  const auto bad_sn = build_sn_shalf_qn("x");
  const auto null_sn = build_sn_shalf_qn(nullptr);
  EXPECT_EQ(bad_sp.code, ErrorCode::Invalid);
  EXPECT_EQ(null_sp.code, ErrorCode::Invalid);
  EXPECT_EQ(bad_sn.code, ErrorCode::Invalid);
  EXPECT_EQ(null_sn.code, ErrorCode::Invalid);
  EXPECT_DOUBLE_EQ(bad_sp.block0, 0.0);
  EXPECT_DOUBLE_EQ(bad_sp.block1, 0.0);
  EXPECT_DOUBLE_EQ(null_sp.block1, 0.0);
  EXPECT_DOUBLE_EQ(bad_sn.block0, 0.0);
  EXPECT_DOUBLE_EQ(bad_sn.block1, 0.0);
  EXPECT_FALSE(bad_sp.has_aux);
  EXPECT_FALSE(bad_sn.has_aux);
}

// Error-code check for mixed symmetry. Not a numeric cross-port.
TEST(PhysicsOperatorBuild, CasePortQmMixedSymInvalid) {
  const BondSpec mixed[2] = {
      {BondDir::Ket, SymmetryKind::U1, 2, true},
      {BondDir::Bra, SymmetryKind::None, 2, false},
  };
  EXPECT_EQ(scan_symmetry(mixed, 2).code, ErrorCode::Invalid);
  const BondSpec sz_pair[2] = {
      {BondDir::Ket, SymmetryKind::U1, 2, true},
      {BondDir::Bra, SymmetryKind::U1, 2, true},
  };
  EXPECT_EQ(validate_bond_space(sz_pair, 2), ErrorCode::Ok);
}

// Source-body of Physics.cpp. Not a published gtest buffer. Complex128.
TEST(PhysicsOperatorBuild, PhaseSqrtSwapSpin) {
  using cytnx::modeling::phase_shift;
  using cytnx::modeling::spin;
  using cytnx::modeling::sqrt_swap;
  const auto ph = phase_shift(0.0);
  ASSERT_EQ(ph.code, ErrorCode::Ok);
  EXPECT_EQ(ph.dtype, Dtype::Complex128);
  EXPECT_DOUBLE_EQ(ph.re_im[0], 1.0);
  EXPECT_DOUBLE_EQ(ph.re_im[6], 1.0);
  EXPECT_NEAR(ph.re_im[7], 0.0, 1e-12);

  const auto sq = sqrt_swap();
  ASSERT_EQ(sq.code, ErrorCode::Ok);
  EXPECT_EQ(sq.rank, 4u);
  EXPECT_EQ(sq.shape[0], 2u);
  EXPECT_DOUBLE_EQ(sq.re_im[0], 1.0);
  EXPECT_DOUBLE_EQ(sq.re_im[10], 0.5);
  EXPECT_DOUBLE_EQ(sq.re_im[11], 0.5);
  EXPECT_DOUBLE_EQ(sq.re_im[12], 0.5);
  EXPECT_DOUBLE_EQ(sq.re_im[13], -0.5);

  const auto sz = spin(1.0, 'z');
  ASSERT_EQ(sz.code, ErrorCode::Ok);
  EXPECT_EQ(sz.dtype, Dtype::Complex128);
  EXPECT_DOUBLE_EQ(sz.re_im[0], 1.0);
  EXPECT_DOUBLE_EQ(sz.re_im[8], 0.0);
  EXPECT_DOUBLE_EQ(sz.re_im[16], -1.0);
  const auto sx = spin(1.0, 'x');
  ASSERT_EQ(sx.code, ErrorCode::Ok);
  EXPECT_NEAR(sx.re_im[2], std::sqrt(0.5), 1e-12);
  EXPECT_EQ(spin(0.2, 'z').code, ErrorCode::Invalid);
  EXPECT_EQ(spin(0.6, 'z').code, ErrorCode::Invalid);
}
