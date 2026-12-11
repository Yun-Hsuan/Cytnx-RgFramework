#include <gtest/gtest.h>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>
#include "impl/modeling/array_exph_operate/array_exph_operate.hpp"
#include "impl/modeling/array_kron_operate/array_kron_operate.hpp"
#include "impl/modeling/physics_operator_build/physics_operator_build.hpp"
#include "impl/modeling/unitensor_block_decompose/unitensor_block_decompose.hpp"
#include "impl/modeling/unitensor_dense_operate/unitensor_dense_operate.hpp"
#include "impl/modeling/unitensor_pair_contract/unitensor_pair_contract.hpp"

using cytnx::modeling::PauliGate;
using cytnx::modeling::build_pauli;
using cytnx::modeling::exph_owned;
using cytnx::modeling::kron_owned;
using cytnx::modeling::unitensor_block_decompose::svd_owned_ut;
using cytnx::modeling::unitensor_block_decompose::svd_truncate_owned_ut;
using cytnx::modeling::unitensor_dense_operate::add_same_owned;
using cytnx::modeling::unitensor_dense_operate::mul_scalar_owned;
using cytnx::modeling::unitensor_dense_operate::reshape_owned;
using cytnx::modeling::unitensor_pair_contract::contract_pair_owned;
using cytnx::ssot::BondDir;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;
using cytnx::ssot::OpRequestSpec;
using cytnx::ssot::SymmetryKind;
using cytnx::ssot::TensorMeta;

static void set_label(TensorMeta* m, std::uint64_t i, const char* s) {
  std::memset(m->label_stubs[i], 0, 16);
  std::strncpy(m->label_stubs[i], s, 15);
}

static TensorMeta make_rank3_abc() {
  TensorMeta m{};
  m.rowrank = 2;
  m.dtype = Dtype::Float64;
  m.n_bonds = 3;
  m.n_labels = 3;
  m.bonds[0] = {BondDir::Regular, SymmetryKind::None, 2, false};
  m.bonds[1] = {BondDir::Regular, SymmetryKind::None, 2, false};
  m.bonds[2] = {BondDir::Regular, SymmetryKind::None, 2, false};
  set_label(&m, 0, "a");
  set_label(&m, 1, "b");
  set_label(&m, 2, "c");
  return m;
}

static TensorMeta make_rank2(const char* l0, const char* l1) {
  TensorMeta m{};
  m.rowrank = 1;
  m.dtype = Dtype::Float64;
  m.n_bonds = 2;
  m.n_labels = 2;
  m.bonds[0] = {BondDir::Regular, SymmetryKind::None, 2, false};
  m.bonds[1] = {BondDir::Regular, SymmetryKind::None, 2, false};
  set_label(&m, 0, l0);
  set_label(&m, 1, l1);
  return m;
}

static TensorMeta make_dense_mxn(std::uint64_t m, std::uint64_t n) {
  TensorMeta meta{};
  meta.dtype = Dtype::Float64;
  meta.n_bonds = 2;
  meta.n_labels = 0;
  meta.rowrank = 1;
  meta.is_diag = false;
  meta.bonds[0] = {BondDir::Regular, SymmetryKind::None, m, false};
  meta.bonds[1] = {BondDir::Regular, SymmetryKind::None, n, false};
  return meta;
}

// Smoke: Pauli X meta only. Not PhysicsSpin.HalfComponents.
TEST(UnitensorIntegrationGates, CasePortIG1PhysicsPauliX) {
  const auto fx = build_pauli(PauliGate::X);
  EXPECT_EQ(fx.code, ErrorCode::Ok);
  EXPECT_EQ(fx.meta.dtype, Dtype::Complex128);
  EXPECT_EQ(fx.meta.n_bonds, 2u);
  EXPECT_EQ(fx.layout.dims[0], 2u);
  EXPECT_EQ(fx.layout.dims[1], 2u);
}

// Cross-Port IG2: f64 dense -> contract_pair (C1-shaped left step A*B)
TEST(UnitensorIntegrationGates, CasePortIG2DenseContractPair) {
  double A[8];
  for (int i = 0; i < 8; ++i) A[i] = static_cast<double>(i);
  double B[4] = {1, 1, 1, 1};

  const auto AB = contract_pair_owned(make_rank3_abc(), A, sizeof(A),
                                      make_rank2("c", "d"), B, sizeof(B));
  ASSERT_EQ(AB.code, ErrorCode::Ok);
  EXPECT_EQ(AB.meta.n_bonds, 3u);
  EXPECT_STREQ(AB.meta.label_stubs[0], "a");
  EXPECT_STREQ(AB.meta.label_stubs[1], "b");
  EXPECT_STREQ(AB.meta.label_stubs[2], "d");
  double C[4] = {1, 0, 0, 1};
  const auto ABC = contract_pair_owned(AB.meta, AB.view.buffer.data,
                                       AB.view.buffer.nbytes,
                                       make_rank2("d", "e"), C, sizeof(C));
  ASSERT_EQ(ABC.code, ErrorCode::Ok);
  const auto* got = static_cast<const double*>(ABC.view.buffer.data);
  ASSERT_NE(got, nullptr);
  const double ans[8] = {1, 1, 5, 5, 9, 9, 13, 13};
  for (int i = 0; i < 8; ++i) EXPECT_NEAR(got[i], ans[i], 1e-12);
}

// Gap: diag(2, 1) singular values do not clear Sdd_internal. Not a numeric clear.
TEST(UnitensorIntegrationGates, Ig3DenseSvdCall) {
  const double a[4] = {2.0, 0.0, 0.0, 1.0};
  const auto r = svd_owned_ut(make_dense_mxn(2, 2), a, sizeof(a), true);
  ASSERT_EQ(r.code, ErrorCode::Ok);
}

// Cross-Port IG-ITEBD: mount smoke, not an iTEBD solver.
TEST(UnitensorIntegrationGates, CasePortIGItebd) {
  const auto z = build_pauli(PauliGate::Z, Dtype::Float64);
  ASSERT_EQ(z.code, ErrorCode::Ok);

  std::vector<double> eye2{1.0, 0.0, 0.0, 1.0};
  std::vector<double> sz{1.0, 0.0, 0.0, -1.0};
  const RankNLayout la = cytnx::ssot::contiguous_rank2(2, 2);
  OpRequestSpec kreq{};
  kreq.dtype_a = Dtype::Float64;
  kreq.dtype_b = Dtype::Float64;
  kreq.layout_a = la;
  kreq.layout_b = la;
  kreq.a = eye2.data();
  kreq.b = sz.data();
  const auto kr = kron_owned(kreq);
  ASSERT_EQ(kr.code, ErrorCode::Ok);
  const auto* kp = static_cast<const double*>(kr.view.buffer.data);
  ASSERT_NE(kp, nullptr);

  const TensorMeta m44 = make_dense_mxn(4, 4);
  const auto scaled = mul_scalar_owned(m44, kp, 16 * sizeof(double), -0.1);
  ASSERT_EQ(scaled.code, ErrorCode::Ok);
  const std::vector<double> zeros(16, 0.0);
  const auto added = add_same_owned(m44, scaled.view.buffer.data,
                                    scaled.view.buffer.nbytes, zeros.data(),
                                    zeros.size() * sizeof(double));
  ASSERT_EQ(added.code, ErrorCode::Ok);

  std::vector<double> H{1.0, 0.0, 0.0, 2.0};
  OpRequestSpec ereq{};
  ereq.dtype_a = Dtype::Float64;
  ereq.layout_a = la;
  ereq.a = H.data();
  const auto er = exph_owned(ereq, -0.1);
  ASSERT_EQ(er.code, ErrorCode::Ok);
  ASSERT_NE(er.view.buffer.data, nullptr);

  const std::uint64_t dims[4] = {2, 2, 2, 2};
  const auto rs = reshape_owned(m44, kp, 16 * sizeof(double), dims, 4, 2);
  ASSERT_EQ(rs.code, ErrorCode::Ok);
  EXPECT_EQ(rs.meta.n_bonds, 4u);

  TensorMeta scalar{};
  scalar.dtype = Dtype::Float64;
  scalar.n_bonds = 0;
  const double two = 2.0;
  const double five = 5.0;
  const auto product = contract_pair_owned(scalar, &two, sizeof(two), scalar,
                                           &five, sizeof(five));
  ASSERT_EQ(product.code, ErrorCode::Ok);
  const auto* sc = static_cast<const double*>(product.view.buffer.data);
  ASSERT_NE(sc, nullptr);
  EXPECT_DOUBLE_EQ(sc[0], 10.0);

  const double eye22[4] = {1.0, 0.0, 0.0, 1.0};
  const auto sv = svd_truncate_owned_ut(make_dense_mxn(2, 2), eye22, sizeof(eye22), 1);
  ASSERT_EQ(sv.code, ErrorCode::Ok);
}
