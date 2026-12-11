#include <gtest/gtest.h>
#include <cstdint>
#include <cstring>
#include "impl/modeling/unitensor_fermion_operate/unitensor_fermion_operate.hpp"

using cytnx::modeling::unitensor_fermion_operate::contract_vector_f1_owned;
using cytnx::modeling::unitensor_fermion_operate::fermion_twists_owned;
using cytnx::modeling::unitensor_fermion_operate::get_block_fparity;
using cytnx::modeling::unitensor_fermion_operate::put_block_fparity;
using cytnx::modeling::unitensor_fermion_operate::FermionNnz;
using cytnx::modeling::unitensor_fermion_operate::FermionOwnedResult;
using cytnx::modeling::unitensor_fermion_operate::init_fparity_blocks_owned;
using cytnx::modeling::unitensor_fermion_operate::init_fparity_rank3_owned;
using cytnx::modeling::unitensor_fermion_operate::signflip_block;
using cytnx::modeling::unitensor_fermion_operate::signflip_of;
using cytnx::modeling::unitensor_fermion_operate::transpose_dual_owned;
using cytnx::ssot::BondDir;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::SymmetryKind;

static void set_labels(char labels[3][16], const char* a, const char* b,
                       const char* c) {
  std::memset(labels, 0, 3 * 16);
  std::strncpy(labels[0], a, 15);
  std::strncpy(labels[1], b, 15);
  std::strncpy(labels[2], c, 15);
}

static FermionOwnedResult make_bfut1() {
  const FermionNnz nnz[8] = {
      {0, 0, 0, 1.0}, {0, 0, 1, 2.0}, {0, 1, 2, 3.0}, {0, 1, 3, 4.0},
      {1, 0, 2, 5.0}, {1, 0, 3, 6.0}, {1, 1, 0, 7.0}, {1, 1, 1, 8.0},
  };
  char labels[3][16];
  set_labels(labels, "a", "b", "c");
  return init_fparity_rank3_owned(labels, nnz, 8);
}

TEST(UnitensorFermionOperate, InitFparityRank3EightNnz) {
  const auto r = make_bfut1();
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.n_nnz, 8u);
  EXPECT_EQ(r.sym_kind, SymmetryKind::FermionParity);
  EXPECT_EQ(r.meta.n_bonds, 3u);
  EXPECT_STREQ(r.meta.label_stubs[0], "a");
  EXPECT_DOUBLE_EQ(r.nnz[0].value, 1.0);
  EXPECT_DOUBLE_EQ(r.nnz[7].value, 8.0);
}

TEST(UnitensorFermionOperate, TransposeDualLabelComplement) {
  const auto left = make_bfut1();
  ASSERT_EQ(left.code, ErrorCode::Ok);
  const auto right = transpose_dual_owned(left);
  ASSERT_EQ(right.code, ErrorCode::Ok);
  EXPECT_STREQ(right.meta.label_stubs[0], "c");
  EXPECT_STREQ(right.meta.label_stubs[1], "b");
  EXPECT_STREQ(right.meta.label_stubs[2], "a");
  EXPECT_EQ(right.meta.rowrank, 1u);
}

// Case-port F1 Cross-Port: VectorContract oracle 32 + structural asserts
TEST(UnitensorFermionOperate, CasePortF1VectorContractOracle32) {
  const auto left = make_bfut1();
  const auto right = transpose_dual_owned(left);
  ASSERT_EQ(left.code, ErrorCode::Ok);
  ASSERT_EQ(right.code, ErrorCode::Ok);

  const auto out = contract_vector_f1_owned(left, right);
  ASSERT_EQ(out.code, ErrorCode::Ok);
  EXPECT_EQ(out.meta.n_bonds, 0u);
  EXPECT_EQ(out.meta.rowrank, 0u);
  EXPECT_EQ(out.sym_kind, left.sym_kind);
  EXPECT_EQ(out.sym_kind, SymmetryKind::FermionParity);
  EXPECT_FALSE(out.signflip);
  EXPECT_FALSE(signflip_of(out));
  const auto* s = static_cast<const double*>(out.view.buffer.data);
  ASSERT_NE(s, nullptr);
  EXPECT_DOUBLE_EQ(s[0], 32.0);
}

TEST(UnitensorFermionOperate, ContractRejectsNonComplementaryLabels) {
  const auto left = make_bfut1();
  const auto right = make_bfut1();  // same labels, not dual
  EXPECT_EQ(contract_vector_f1_owned(left, right).code, ErrorCode::Invalid);
}

TEST(UnitensorFermionOperate, CasePortS0InitTwoBlocks) {
  const auto shell = init_fparity_blocks_owned();
  ASSERT_EQ(shell.code, ErrorCode::Ok);
  EXPECT_EQ(shell.n_blocks, 2u);
  EXPECT_EQ(shell.meta.rowrank, 0u);
  EXPECT_EQ(shell.bond_dir[0], BondDir::Ket);
  EXPECT_EQ(shell.bond_dir[1], BondDir::Ket);
  EXPECT_EQ(shell.blocks[0].qnum[0], 0);
  EXPECT_EQ(shell.blocks[0].qnum[1], 0);
  EXPECT_DOUBLE_EQ(shell.blocks[0].value, 2.0);
  EXPECT_FALSE(shell.blocks[0].signflip);
  EXPECT_EQ(shell.blocks[1].qnum[0], 1);
  EXPECT_EQ(shell.blocks[1].qnum[1], 0);
  EXPECT_DOUBLE_EQ(shell.blocks[1].value, 3.0);
  EXPECT_FALSE(shell.blocks[1].signflip);
  EXPECT_FALSE(signflip_of(shell));
}

TEST(UnitensorFermionOperate, CasePortS1TwistOddQnum) {
  const auto shell = init_fparity_blocks_owned();
  const auto once = fermion_twists_owned(shell);
  ASSERT_EQ(once.code, ErrorCode::Ok);
  ErrorCode code = ErrorCode::Internal;
  EXPECT_FALSE(signflip_block(once, 0, &code));
  EXPECT_EQ(code, ErrorCode::Ok);
  EXPECT_TRUE(signflip_block(once, 1, &code));
  EXPECT_EQ(code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(once.blocks[0].value, 2.0);
  EXPECT_DOUBLE_EQ(once.blocks[1].value, 3.0);
  EXPECT_FALSE(signflip_of(once));
}

TEST(UnitensorFermionOperate, CasePortS2TwistsTwiceRestore) {
  const auto once = fermion_twists_owned(init_fparity_blocks_owned());
  const auto twice = fermion_twists_owned(once);
  ASSERT_EQ(twice.code, ErrorCode::Ok);
  ErrorCode code = ErrorCode::Internal;
  EXPECT_FALSE(signflip_block(twice, 0, &code));
  EXPECT_EQ(code, ErrorCode::Ok);
  EXPECT_FALSE(signflip_block(twice, 1, &code));
  EXPECT_EQ(code, ErrorCode::Ok);
}

TEST(UnitensorFermionOperate, CasePortG1GetBlockScalar) {
  const auto shell = init_fparity_blocks_owned();
  const auto b0 = get_block_fparity(shell, 0);
  const auto b1 = get_block_fparity(shell, 1);
  const auto bad = get_block_fparity(shell, 2);
  EXPECT_EQ(b0.code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(b0.value, 2.0);
  EXPECT_EQ(b1.code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(b1.value, 3.0);
  EXPECT_EQ(bad.code, ErrorCode::Invalid);
}

TEST(UnitensorFermionOperate, CasePortP1PutBlockKeepsSign) {
  const auto once = fermion_twists_owned(init_fparity_blocks_owned());
  const auto put = put_block_fparity(once, 0, 9.0);
  ASSERT_EQ(put.code, ErrorCode::Ok);
  const auto g0 = get_block_fparity(put, 0);
  const auto g1 = get_block_fparity(put, 1);
  EXPECT_EQ(g0.code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(g0.value, 9.0);
  EXPECT_EQ(g1.code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(g1.value, 3.0);
  ErrorCode code = ErrorCode::Internal;
  EXPECT_FALSE(signflip_block(put, 0, &code));
  EXPECT_EQ(code, ErrorCode::Ok);
  EXPECT_TRUE(signflip_block(put, 1, &code));
  EXPECT_EQ(code, ErrorCode::Ok);
  EXPECT_EQ(put_block_fparity(put, 2, 1.0).code, ErrorCode::Invalid);
  EXPECT_DOUBLE_EQ(get_block_fparity(put, 0).value, 9.0);
}

// _swapsigns_ adjacent exchange. Fixture qnums {0,0}=2 and {1,0}=3, axes {1,0}.
// Those parities do not flip. An odd-odd block does, and only the signed path flips.
TEST(UnitensorFermionOperate, PermuteSignBits) {
  using cytnx::modeling::unitensor_fermion_operate::permute_fparity_owned;
  using cytnx::modeling::unitensor_fermion_operate::permute_nosignflip_owned;
  const auto base = init_fparity_blocks_owned();
  const std::uint64_t axes[2] = {1, 0};
  const auto signed_p = permute_fparity_owned(base, axes, 2);
  const auto plain = permute_nosignflip_owned(base, axes, 2);
  ASSERT_EQ(signed_p.code, ErrorCode::Ok);
  ASSERT_EQ(plain.code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(signed_p.blocks[0].value, 2.0);
  EXPECT_DOUBLE_EQ(signed_p.blocks[1].value, 3.0);
  EXPECT_DOUBLE_EQ(plain.blocks[0].value, 2.0);
  EXPECT_DOUBLE_EQ(plain.blocks[1].value, 3.0);
  EXPECT_FALSE(signed_p.blocks[0].signflip);
  EXPECT_FALSE(signed_p.blocks[1].signflip);
  EXPECT_FALSE(plain.blocks[0].signflip);
  EXPECT_FALSE(plain.blocks[1].signflip);

  auto odd = base;
  odd.blocks[1].qnum[0] = 1;
  odd.blocks[1].qnum[1] = 1;
  const auto signed_odd = permute_fparity_owned(odd, axes, 2);
  const auto plain_odd = permute_nosignflip_owned(odd, axes, 2);
  ASSERT_EQ(signed_odd.code, ErrorCode::Ok);
  ASSERT_EQ(plain_odd.code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(signed_odd.blocks[1].value, 3.0);
  EXPECT_TRUE(signed_odd.blocks[1].signflip);
  EXPECT_FALSE(plain_odd.blocks[1].signflip);
}
