#include <gtest/gtest.h>
#include <cstdint>
#include <cstring>
#include "impl/modeling/unitensor_block_operate/unitensor_block_operate.hpp"

using cytnx::modeling::unitensor_block_operate::BlockDiagSector;
using cytnx::modeling::unitensor_block_operate::BlockOwnedResult;
using cytnx::modeling::unitensor_block_operate::combine_bonds_diag_owned;
using cytnx::modeling::unitensor_block_operate::contract_diag_full_owned;
using cytnx::modeling::unitensor_block_operate::elem_exists_diag;
using cytnx::modeling::unitensor_block_operate::group_basis_diag_owned;
using cytnx::modeling::unitensor_block_operate::trace_diag_owned;
using cytnx::modeling::unitensor_block_operate::truncate_diag_owned;
using cytnx::modeling::unitensor_block_operate::get_sector_view;
using cytnx::modeling::unitensor_block_operate::init_diag_u1_owned;
using cytnx::modeling::unitensor_block_operate::permute_diag_owned;
using cytnx::modeling::unitensor_block_operate::put_sector_fill_owned;
using cytnx::ssot::BondDir;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::SymmetryKind;

static BlockOwnedResult make_f2_diag(const char* l0, const char* l1) {
  // Qs(-1),Qs(1),Qs(1),Qs(-1),Qs(2) with degs {3,2,1,1,5}
  const BlockDiagSector sectors[5] = {
      {-1, 3}, {1, 2}, {1, 1}, {-1, 1}, {2, 5},
  };
  char a[16] = {};
  char b[16] = {};
  std::strncpy(a, l0, 15);
  std::strncpy(b, l1, 15);
  auto shell = init_diag_u1_owned(sectors, 5, a, b);
  EXPECT_EQ(shell.code, ErrorCode::Ok);
  for (std::uint64_t i = 0; i < 5; ++i) {
    shell = put_sector_fill_owned(shell, i, static_cast<double>(i + 1));
    EXPECT_EQ(shell.code, ErrorCode::Ok);
  }
  return shell;
}

TEST(UnitensorBlockOperate, InitDiagU1FiveSectors) {
  const BlockDiagSector sectors[5] = {
      {-1, 3}, {1, 2}, {1, 1}, {-1, 1}, {2, 5},
  };
  char a[16] = "a";
  char b[16] = "b";
  const auto r = init_diag_u1_owned(sectors, 5, a, b);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_TRUE(r.meta.is_diag);
  EXPECT_EQ(r.meta.n_bonds, 2u);
  EXPECT_EQ(r.meta.rowrank, 1u);
  EXPECT_EQ(r.n_sectors, 5u);
  EXPECT_EQ(r.sym_kind, SymmetryKind::U1);
  EXPECT_EQ(r.meta.bonds[0].dim, 12u);  // 3+2+1+1+5
  EXPECT_STREQ(r.meta.label_stubs[0], "a");
  EXPECT_STREQ(r.meta.label_stubs[1], "b");
}

TEST(UnitensorBlockOperate, PutGetSectorFill) {
  auto shell = make_f2_diag("a", "b");
  ASSERT_EQ(shell.code, ErrorCode::Ok);
  const double* data = nullptr;
  std::uint64_t len = 0;
  const auto v = get_sector_view(shell, 0, &data, &len);
  ASSERT_EQ(v.code, ErrorCode::Ok);
  ASSERT_EQ(len, 3u);
  ASSERT_NE(data, nullptr);
  EXPECT_DOUBLE_EQ(data[0], 1.0);
  EXPECT_DOUBLE_EQ(data[1], 1.0);
  EXPECT_DOUBLE_EQ(data[2], 1.0);

  const auto v4 = get_sector_view(shell, 4, &data, &len);
  ASSERT_EQ(v4.code, ErrorCode::Ok);
  ASSERT_EQ(len, 5u);
  EXPECT_DOUBLE_EQ(data[0], 5.0);
}

TEST(UnitensorBlockOperate, SectorOobInvalid) {
  auto shell = make_f2_diag("a", "b");
  EXPECT_EQ(put_sector_fill_owned(shell, 9, 1.0).code, ErrorCode::Invalid);
  const double* data = nullptr;
  std::uint64_t len = 0;
  EXPECT_EQ(get_sector_view(shell, 9, &data, &len).code, ErrorCode::Invalid);
}

// Case-port F2: FullContractPreservesSymmetryMetadata oracle 161.0
TEST(UnitensorBlockOperate, CasePortF2FullContractOracle161) {
  const auto left = make_f2_diag("a", "b");
  const auto right = make_f2_diag("b", "a");  // transpose labels
  ASSERT_EQ(left.code, ErrorCode::Ok);
  ASSERT_EQ(right.code, ErrorCode::Ok);

  const auto out = contract_diag_full_owned(left, right);
  ASSERT_EQ(out.code, ErrorCode::Ok);
  EXPECT_EQ(out.meta.n_bonds, 0u);
  EXPECT_EQ(out.meta.rowrank, 0u);
  EXPECT_EQ(out.sym_kind, left.sym_kind);
  EXPECT_EQ(out.sym_kind, SymmetryKind::U1);
  const auto* s = static_cast<const double*>(out.view.buffer.data);
  ASSERT_NE(s, nullptr);
  EXPECT_DOUBLE_EQ(s[0], 161.0);
}

TEST(UnitensorBlockOperate, ContractRejectsNonComplementaryLabels) {
  const auto left = make_f2_diag("a", "b");
  const auto right = make_f2_diag("a", "b");
  EXPECT_EQ(contract_diag_full_owned(left, right).code, ErrorCode::Invalid);
}

// Gap: BlockUniTensorTest.Permute1 uses axes {1, 2, 0} and rowrank -1.
// Files permute_T1.cytnx and permute_ans1.cytnx. No .cytnx reader here.
// This label swap is not that oracle.
TEST(UnitensorBlockOperate, CasePortB1PermuteSwapLabels) {
  const auto shell = make_f2_diag("a", "b");
  const std::uint64_t axes[2] = {1, 0};
  const auto out = permute_diag_owned(shell, axes, 2);
  ASSERT_EQ(out.code, ErrorCode::Ok);
  EXPECT_STREQ(out.meta.label_stubs[0], "b");
  EXPECT_STREQ(out.meta.label_stubs[1], "a");
  EXPECT_EQ(out.meta.bonds[0].dir, BondDir::Bra);
  EXPECT_EQ(out.meta.bonds[1].dir, BondDir::Ket);
  EXPECT_EQ(out.meta.bonds[0].dim, 12u);
  EXPECT_EQ(out.meta.bonds[1].dim, 12u);
  EXPECT_TRUE(out.meta.is_diag);
  EXPECT_EQ(out.meta.rowrank, 1u);
  EXPECT_EQ(out.n_sectors, 5u);
  EXPECT_EQ(out.sectors[0].u1_qnum, -1);
  EXPECT_EQ(out.sectors[0].deg, 3u);
  const double* data = nullptr;
  std::uint64_t len = 0;
  const auto v = get_sector_view(out, 0, &data, &len);
  ASSERT_EQ(v.code, ErrorCode::Ok);
  ASSERT_EQ(len, 3u);
  EXPECT_DOUBLE_EQ(data[0], 1.0);
  EXPECT_DOUBLE_EQ(data[1], 1.0);
  EXPECT_DOUBLE_EQ(data[2], 1.0);
}

TEST(UnitensorBlockOperate, CasePortB1bPermuteReject) {
  const auto shell = make_f2_diag("a", "b");
  const std::uint64_t bad[2] = {0, 0};
  EXPECT_EQ(permute_diag_owned(shell, bad, 2).code, ErrorCode::Invalid);
  const std::uint64_t keep[2] = {0, 1};
  const auto same = permute_diag_owned(shell, keep, 2);
  ASSERT_EQ(same.code, ErrorCode::Ok);
  EXPECT_STREQ(same.meta.label_stubs[0], "a");
  EXPECT_STREQ(same.meta.label_stubs[1], "b");
  const std::uint64_t one[1] = {0};
  EXPECT_EQ(permute_diag_owned(shell, one, 1).code, ErrorCode::Invalid);
}

// Gap: group-basis byte string is a shell invention, not a loaded baseline tensor.
TEST(UnitensorBlockOperate, GroupBasisShell) {
  const auto shell = make_f2_diag("a", "b");
  const auto out = group_basis_diag_owned(shell);
  ASSERT_EQ(out.code, ErrorCode::Ok);
  ASSERT_EQ(out.n_sectors, 3u);
  EXPECT_EQ(out.sectors[0].u1_qnum, -1);
  EXPECT_EQ(out.sectors[0].deg, 4u);
  EXPECT_EQ(out.sectors[1].u1_qnum, 1);
  EXPECT_EQ(out.sectors[1].deg, 3u);
  EXPECT_EQ(out.sectors[2].u1_qnum, 2);
  EXPECT_EQ(out.sectors[2].deg, 5u);
  EXPECT_EQ(out.meta.bonds[0].dim, 12u);
  EXPECT_EQ(out.meta.bonds[1].dim, 12u);
  EXPECT_STREQ(out.meta.label_stubs[0], "a");
  EXPECT_STREQ(out.meta.label_stubs[1], "b");
  EXPECT_TRUE(out.meta.is_diag);
  const double expect[12] = {1, 1, 1, 4, 2, 2, 3, 5, 5, 5, 5, 5};
  const auto* data = static_cast<const double*>(out.view.buffer.data);
  ASSERT_NE(data, nullptr);
  for (int i = 0; i < 12; ++i) EXPECT_DOUBLE_EQ(data[i], expect[i]);
}

TEST(UnitensorBlockOperate, CasePortB2bCombineBondsInvalid) {
  const auto shell = make_f2_diag("a", "b");
  const std::uint64_t both[2] = {0, 1};
  const std::uint64_t one[1] = {0};
  EXPECT_EQ(combine_bonds_diag_owned(shell, both, 2).code, ErrorCode::Invalid);
  EXPECT_EQ(combine_bonds_diag_owned(shell, one, 1).code, ErrorCode::Invalid);
  const double* data = nullptr;
  std::uint64_t len = 0;
  const auto v = get_sector_view(shell, 0, &data, &len);
  ASSERT_EQ(v.code, ErrorCode::Ok);
  ASSERT_EQ(len, 3u);
  EXPECT_DOUBLE_EQ(data[0], 1.0);
}

TEST(UnitensorBlockOperate, CasePortB3TraceDiag39) {
  const auto shell = make_f2_diag("a", "b");
  const auto out = trace_diag_owned(shell);
  ASSERT_EQ(out.code, ErrorCode::Ok);
  EXPECT_EQ(out.meta.n_bonds, 0u);
  EXPECT_EQ(out.n_sectors, 0u);
  EXPECT_EQ(out.sym_kind, SymmetryKind::U1);
  const auto* s = static_cast<const double*>(out.view.buffer.data);
  ASSERT_NE(s, nullptr);
  EXPECT_DOUBLE_EQ(s[0], 39.0);
}

TEST(UnitensorBlockOperate, CasePortB3bTraceReject) {
  const auto shell = make_f2_diag("a", "b");
  const auto bad = put_sector_fill_owned(shell, 9, 1.0);
  ASSERT_EQ(bad.code, ErrorCode::Invalid);
  EXPECT_EQ(trace_diag_owned(bad).code, ErrorCode::Invalid);
}

TEST(UnitensorBlockOperate, CasePortB4ElemDiag) {
  const auto shell = make_f2_diag("a", "b");
  const auto d00 = elem_exists_diag(shell, 0, 0);
  EXPECT_EQ(d00.code, ErrorCode::Ok);
  EXPECT_TRUE(d00.exists);
  const auto d01 = elem_exists_diag(shell, 0, 1);
  EXPECT_EQ(d01.code, ErrorCode::Ok);
  EXPECT_FALSE(d01.exists);
  const auto d11 = elem_exists_diag(shell, 11, 11);
  EXPECT_EQ(d11.code, ErrorCode::Ok);
  EXPECT_TRUE(d11.exists);
}

TEST(UnitensorBlockOperate, CasePortB4bElemOob) {
  const auto shell = make_f2_diag("a", "b");
  const auto hi = elem_exists_diag(shell, 12, 12);
  EXPECT_EQ(hi.code, ErrorCode::Invalid);
  EXPECT_FALSE(hi.exists);
  const auto mix = elem_exists_diag(shell, 12, 0);
  EXPECT_EQ(mix.code, ErrorCode::Invalid);
  EXPECT_FALSE(mix.exists);
}

// Gap: block truncate baselines compare loaded tensors, not this chi = 6 prefix.
TEST(UnitensorBlockOperate, TruncatePrefixShell) {
  const auto shell = make_f2_diag("a", "b");
  const auto out = truncate_diag_owned(shell, 6);
  ASSERT_EQ(out.code, ErrorCode::Ok);
  ASSERT_EQ(out.n_sectors, 3u);
  EXPECT_EQ(out.sectors[0].u1_qnum, -1);
  EXPECT_EQ(out.sectors[0].deg, 3u);
  EXPECT_EQ(out.sectors[1].u1_qnum, 1);
  EXPECT_EQ(out.sectors[1].deg, 2u);
  EXPECT_EQ(out.sectors[2].u1_qnum, 1);
  EXPECT_EQ(out.sectors[2].deg, 1u);
  EXPECT_EQ(out.meta.bonds[0].dim, 6u);
  EXPECT_EQ(out.meta.bonds[1].dim, 6u);
  EXPECT_STREQ(out.meta.label_stubs[0], "a");
  EXPECT_STREQ(out.meta.label_stubs[1], "b");
  const double expect[6] = {1, 1, 1, 2, 2, 3};
  const auto* data = static_cast<const double*>(out.view.buffer.data);
  ASSERT_NE(data, nullptr);
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(data[i], expect[i]);
}

TEST(UnitensorBlockOperate, CasePortB5bTruncateEdges) {
  const auto shell = make_f2_diag("a", "b");
  const auto cut4 = truncate_diag_owned(shell, 4);
  ASSERT_EQ(cut4.code, ErrorCode::Ok);
  ASSERT_EQ(cut4.n_sectors, 2u);
  EXPECT_EQ(cut4.sectors[0].u1_qnum, -1);
  EXPECT_EQ(cut4.sectors[0].deg, 3u);
  EXPECT_EQ(cut4.sectors[1].u1_qnum, 1);
  EXPECT_EQ(cut4.sectors[1].deg, 1u);
  EXPECT_EQ(cut4.meta.bonds[0].dim, 4u);
  EXPECT_EQ(cut4.meta.bonds[1].dim, 4u);
  const double expect[4] = {1, 1, 1, 2};
  const auto* data = static_cast<const double*>(cut4.view.buffer.data);
  ASSERT_NE(data, nullptr);
  for (int i = 0; i < 4; ++i) EXPECT_DOUBLE_EQ(data[i], expect[i]);
  EXPECT_EQ(truncate_diag_owned(shell, 0).code, ErrorCode::Invalid);
  EXPECT_EQ(truncate_diag_owned(shell, 13).code, ErrorCode::Extent);
  const auto full = truncate_diag_owned(shell, 12);
  ASSERT_EQ(full.code, ErrorCode::Ok);
  EXPECT_EQ(full.n_sectors, 5u);
  const auto* full_data = static_cast<const double*>(full.view.buffer.data);
  ASSERT_NE(full_data, nullptr);
  EXPECT_DOUBLE_EQ(full_data[0], 1.0);
}

// Diag shell only. Multi-block U1 Add of mismatched qnums stays a gap.
TEST(UnitensorBlockOperate, DiagShellAddSubTransposeDagger) {
  using cytnx::modeling::unitensor_block_operate::add_diag_owned;
  using cytnx::modeling::unitensor_block_operate::dagger_diag_owned;
  using cytnx::modeling::unitensor_block_operate::sub_diag_owned;
  using cytnx::modeling::unitensor_block_operate::transpose_diag_owned;
  const auto left = make_f2_diag("a", "b");
  const auto right = make_f2_diag("a", "b");
  const auto sum = add_diag_owned(left, right);
  ASSERT_EQ(sum.code, ErrorCode::Ok);
  const auto* s = static_cast<const double*>(sum.view.buffer.data);
  const auto* src = static_cast<const double*>(left.view.buffer.data);
  ASSERT_NE(s, nullptr);
  ASSERT_NE(src, nullptr);
  EXPECT_DOUBLE_EQ(s[0], src[0] + src[0]);
  const auto diff = sub_diag_owned(left, right);
  ASSERT_EQ(diff.code, ErrorCode::Ok);
  const auto* d = static_cast<const double*>(diff.view.buffer.data);
  EXPECT_DOUBLE_EQ(d[0], 0.0);
  const auto tr = transpose_diag_owned(left);
  ASSERT_EQ(tr.code, ErrorCode::Ok);
  EXPECT_STREQ(tr.meta.label_stubs[0], "b");
  EXPECT_STREQ(tr.meta.label_stubs[1], "a");
  const auto* tv = static_cast<const double*>(tr.view.buffer.data);
  EXPECT_DOUBLE_EQ(tv[0], src[0]);
  const auto dg = dagger_diag_owned(left);
  ASSERT_EQ(dg.code, ErrorCode::Ok);
  const auto* dv = static_cast<const double*>(dg.view.buffer.data);
  EXPECT_DOUBLE_EQ(dv[0], src[0]);
  EXPECT_STREQ(dg.meta.label_stubs[0], "b");
  const BlockDiagSector one[1] = {{0, 1}};
  char la[16] = {};
  char lb[16] = {};
  std::strncpy(la, "a", 15);
  std::strncpy(lb, "b", 15);
  const auto other = init_diag_u1_owned(one, 1, la, lb);
  EXPECT_EQ(add_diag_owned(left, other).code, ErrorCode::Invalid);
}
