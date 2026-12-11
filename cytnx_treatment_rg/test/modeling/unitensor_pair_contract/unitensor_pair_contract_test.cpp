#include <gtest/gtest.h>
#include <cmath>
#include <cstdint>
#include <cstring>
#include "impl/modeling/unitensor_pair_contract/unitensor_pair_contract.hpp"
#include "impl/modeling/unitensor_dense_operate/unitensor_dense_operate.hpp"

using cytnx::modeling::unitensor_dense_operate::diag_inv_owned;
using cytnx::modeling::unitensor_dense_operate::item_scalar;
using cytnx::modeling::unitensor_pair_contract::contract_chain_owned;
using cytnx::modeling::unitensor_pair_contract::contract_pair_owned;
using cytnx::ssot::BondDir;
using cytnx::ssot::BondSpec;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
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

static TensorMeta make_scalar() {
  TensorMeta m{};
  m.dtype = Dtype::Float64;
  m.n_bonds = 0;
  m.n_labels = 0;
  m.rowrank = 0;
  return m;
}

static TensorMeta make_vector3() {
  TensorMeta m{};
  m.dtype = Dtype::Float64;
  m.n_bonds = 1;
  m.n_labels = 0;
  m.rowrank = 0;
  m.bonds[0] = {BondDir::Regular, SymmetryKind::None, 3, false};
  return m;
}

// Case-port C1: Contract_test.h A/B/C -> utdnAns
TEST(UnitensorPairContract, CasePortContractDenseUtLeftAssoc) {
  double A[8];
  for (int i = 0; i < 8; ++i) A[i] = static_cast<double>(i);
  double B[4] = {1, 1, 1, 1};
  double C[4] = {1, 0, 0, 1};  // eye(2) row-major

  const auto AB = contract_pair_owned(make_rank3_abc(), A, sizeof(A),
                                      make_rank2("c", "d"), B, sizeof(B));
  ASSERT_EQ(AB.code, ErrorCode::Ok);
  EXPECT_EQ(AB.meta.n_bonds, 3u);
  EXPECT_STREQ(AB.meta.label_stubs[0], "a");
  EXPECT_STREQ(AB.meta.label_stubs[1], "b");
  EXPECT_STREQ(AB.meta.label_stubs[2], "d");

  const auto ABC = contract_pair_owned(AB.meta, AB.view.buffer.data,
                                       AB.view.buffer.nbytes,
                                       make_rank2("d", "e"), C, sizeof(C));
  ASSERT_EQ(ABC.code, ErrorCode::Ok);
  ASSERT_NE(ABC.view.buffer.data, nullptr);
  const auto* got = static_cast<const double*>(ABC.view.buffer.data);

  // utdnAns real parts (f64): (a,b,e)
  const double ans[8] = {1, 1, 5, 5, 9, 9, 13, 13};
  for (int i = 0; i < 8; ++i) {
    EXPECT_NEAR(got[i], ans[i], 1e-12) << "cell " << i;
  }
}

// Case-port C2: RankZeroDenseContractActsAsScalar
TEST(UnitensorPairContract, CasePortRankZeroScalarActsAsScalar) {
  const double two = 2.0;
  const double five = 5.0;
  const auto product =
      contract_pair_owned(make_scalar(), &two, sizeof(two), make_scalar(),
                          &five, sizeof(five));
  ASSERT_EQ(product.code, ErrorCode::Ok);
  ASSERT_EQ(product.meta.n_bonds, 0u);
  const auto* s = static_cast<const double*>(product.view.buffer.data);
  ASSERT_NE(s, nullptr);
  EXPECT_DOUBLE_EQ(s[0], 10.0);

  const double vec[3] = {0.0, 1.0, 2.0};
  const auto scaled = contract_pair_owned(make_scalar(), &two, sizeof(two),
                                          make_vector3(), vec, sizeof(vec));
  ASSERT_EQ(scaled.code, ErrorCode::Ok);
  const auto* g = static_cast<const double*>(scaled.view.buffer.data);
  ASSERT_NE(g, nullptr);
  EXPECT_DOUBLE_EQ(g[0], 0.0);
  EXPECT_DOUBLE_EQ(g[1], 2.0);
  EXPECT_DOUBLE_EQ(g[2], 4.0);
}

// Neg1: no common label => Invalid (not Matmul Extent)
TEST(UnitensorPairContract, NoCommonLabelInvalidNotExtent) {
  double A[4] = {1, 2, 3, 4};
  double B[4] = {5, 6, 7, 8};
  const auto r = contract_pair_owned(make_rank2("a", "b"), A, sizeof(A),
                                     make_rank2("c", "d"), B, sizeof(B));
  EXPECT_EQ(r.code, ErrorCode::Invalid);
}

// Pair harden: two shared labels contracted in one pair call.
TEST(UnitensorPairContract, MultiLabelPairContractsBoth) {
  // A[i,j] labels a,b ; B[b,a] labels b,a -> full contract -> scalar
  TensorMeta A = make_rank2("a", "b");
  TensorMeta B = make_rank2("b", "a");
  // A = [[1,2],[3,4]], B = [[5,6],[7,8]] with B labels (b,a) so B[b,a]
  // Contract on a,b: sum_{a,b} A[a,b] * B[b,a]
  // = 1*5 + 2*7 + 3*6 + 4*8 = 5+14+18+32 = 69
  double a_buf[4] = {1, 2, 3, 4};
  double b_buf[4] = {5, 6, 7, 8};
  const auto r =
      contract_pair_owned(A, a_buf, sizeof(a_buf), B, b_buf, sizeof(b_buf));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.meta.n_bonds, 0u);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  ASSERT_NE(got, nullptr);
  EXPECT_NEAR(got[0], 69.0, 1e-12);
}

TEST(UnitensorPairContract, ChainLeftAssocMatchesManualFold) {
  double A[8];
  for (int i = 0; i < 8; ++i) A[i] = static_cast<double>(i);
  double B[4] = {1, 1, 1, 1};
  double C[4] = {1, 0, 0, 1};

  TensorMeta m0 = make_rank3_abc();
  TensorMeta m1 = make_rank2("c", "d");
  TensorMeta m2 = make_rank2("d", "e");
  const TensorMeta metas[3] = {m0, m1, m2};
  const void* datas[3] = {A, B, C};
  const std::uint64_t nbytes[3] = {sizeof(A), sizeof(B), sizeof(C)};

  const auto chain = contract_chain_owned(metas, datas, nbytes, 3);
  ASSERT_EQ(chain.code, ErrorCode::Ok);

  const auto AB =
      contract_pair_owned(m0, A, sizeof(A), m1, B, sizeof(B));
  ASSERT_EQ(AB.code, ErrorCode::Ok);
  const auto ABC = contract_pair_owned(AB.meta, AB.view.buffer.data,
                                       AB.view.buffer.nbytes, m2, C, sizeof(C));
  ASSERT_EQ(ABC.code, ErrorCode::Ok);

  const auto* g0 = static_cast<const double*>(chain.view.buffer.data);
  const auto* g1 = static_cast<const double*>(ABC.view.buffer.data);
  ASSERT_NE(g0, nullptr);
  ASSERT_NE(g1, nullptr);
  EXPECT_EQ(chain.meta.n_bonds, ABC.meta.n_bonds);
  for (int i = 0; i < 8; ++i) EXPECT_NEAR(g0[i], g1[i], 1e-12);

  const double ans[8] = {1, 1, 5, 5, 9, 9, 13, 13};
  for (int i = 0; i < 8; ++i) EXPECT_NEAR(g0[i], ans[i], 1e-12);
}

TEST(UnitensorPairContract, CasePortD1DiagInvContract) {
  TensorMeta lb{};
  lb.rowrank = 1;
  lb.is_diag = true;
  lb.dtype = Dtype::Float64;
  lb.n_bonds = 2;
  lb.n_labels = 2;
  lb.bonds[0] = {BondDir::Regular, SymmetryKind::None, 2, false};
  lb.bonds[1] = {BondDir::Regular, SymmetryKind::None, 2, false};
  set_label(&lb, 0, "l");
  set_label(&lb, 1, "r");
  double ones[2] = {1.0, 1.0};
  const auto inv = diag_inv_owned(lb, ones, sizeof(ones), 1e-12);
  ASSERT_EQ(inv.code, ErrorCode::Ok);
  EXPECT_TRUE(inv.meta.is_diag);
  const auto* d = static_cast<const double*>(inv.view.buffer.data);
  ASSERT_NE(d, nullptr);
  EXPECT_NEAR(d[0], 1.0, 1e-12);
  EXPECT_NEAR(d[1], 1.0, 1e-12);

  TensorMeta A = make_rank2("r", "p");
  double a_buf[4] = {1.0, 2.0, 3.0, 4.0};
  const auto r = contract_pair_owned(inv.meta, d, inv.view.buffer.nbytes, A, a_buf,
                                     sizeof(a_buf));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.meta.n_bonds, 2u);
  EXPECT_STREQ(r.meta.label_stubs[0], "l");
  EXPECT_STREQ(r.meta.label_stubs[1], "p");
  const auto* g = static_cast<const double*>(r.view.buffer.data);
  ASSERT_NE(g, nullptr);
  EXPECT_NEAR(g[0], 1.0, 1e-12);
  EXPECT_NEAR(g[1], 2.0, 1e-12);
  EXPECT_NEAR(g[2], 3.0, 1e-12);
  EXPECT_NEAR(g[3], 4.0, 1e-12);
}

TEST(UnitensorPairContract, CasePortD2Rank0Item) {
  const double two = 2.0;
  const double five = 5.0;
  const auto product =
      contract_pair_owned(make_scalar(), &two, sizeof(two), make_scalar(),
                          &five, sizeof(five));
  ASSERT_EQ(product.code, ErrorCode::Ok);
  ASSERT_EQ(product.meta.n_bonds, 0u);
  ErrorCode code = ErrorCode::Invalid;
  const double item = item_scalar(product.meta, product.view.buffer.data,
                                  product.view.buffer.nbytes, &code);
  EXPECT_EQ(code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(item, 10.0);
}

TEST(UnitensorPairContract, ChainRejectsSingleton) {
  TensorMeta m = make_rank2("a", "b");
  double buf[4] = {1, 2, 3, 4};
  const TensorMeta metas[1] = {m};
  const void* datas[1] = {buf};
  const std::uint64_t nbytes[1] = {sizeof(buf)};
  EXPECT_EQ(contract_chain_owned(metas, datas, nbytes, 1).code,
            ErrorCode::Invalid);
  EXPECT_EQ(contract_chain_owned(nullptr, datas, nbytes, 2).code,
            ErrorCode::Invalid);
}
