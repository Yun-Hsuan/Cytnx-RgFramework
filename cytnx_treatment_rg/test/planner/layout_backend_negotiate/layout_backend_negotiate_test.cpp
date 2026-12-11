#include <gtest/gtest.h>
#include "impl/planner/layout_backend_negotiate/layout_backend_negotiate.hpp"
#include "impl/planner/plan_signature_cache/plan_signature_cache.hpp"

using cytnx::planner::MetaClass;
using cytnx::planner::NegotiateCacheEntry;
using cytnx::planner::NegotiateResult;
using cytnx::planner::OpTag;
using cytnx::planner::get_or_negotiate;
using cytnx::planner::negotiate_from_meta;
using cytnx::planner::negotiate_indexed;
using cytnx::planner::negotiate_permute;
using cytnx::ssot::BondDir;
using cytnx::ssot::BondSpec;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::SymmetryKind;
using cytnx::ssot::TensorMeta;
using cytnx::ssot::VendorKind;

static TensorMeta make_dense(Dtype dt, bool is_diag) {
  TensorMeta m{};
  m.rowrank = 1;
  m.is_diag = is_diag;
  m.dtype = dt;
  m.n_bonds = 2;
  m.bonds[0] = {BondDir::Regular, SymmetryKind::None, 2, false};
  m.bonds[1] = {BondDir::Regular, SymmetryKind::None, 2, false};
  return m;
}

static TensorMeta make_block(bool is_diag) {
  TensorMeta m{};
  m.rowrank = 1;
  m.is_diag = is_diag;
  m.dtype = Dtype::Float64;
  m.n_bonds = 2;
  m.bonds[0] = {BondDir::Ket, SymmetryKind::U1, 2, true};
  m.bonds[1] = {BondDir::Bra, SymmetryKind::U1, 2, true};
  return m;
}

static NegotiateResult lookup(const TensorMeta& meta, bool has_mkl) {
  NegotiateResult r{};
  EXPECT_EQ(negotiate_from_meta(meta, has_mkl, &r), ErrorCode::Ok);
  return r;
}

TEST(LayoutBackendNegotiate, DenseFloatMatmul) {
  const auto r = lookup(make_dense(Dtype::Float64, false), false);
  EXPECT_EQ(r.vendor, VendorKind::OpenBlas);
  EXPECT_EQ(r.op_tag, OpTag::Matmul);
}

TEST(LayoutBackendNegotiate, DenseIntegerHostMatmul) {
  const auto r = lookup(make_dense(Dtype::Int64, false), false);
  EXPECT_EQ(r.vendor, VendorKind::HostNative);
  EXPECT_EQ(r.op_tag, OpTag::HostMatmul);
}

TEST(LayoutBackendNegotiate, BlockNoMklMatmul) {
  const auto r = lookup(make_block(false), false);
  EXPECT_EQ(r.vendor, VendorKind::OpenBlas);
  EXPECT_EQ(r.op_tag, OpTag::Matmul);
}

TEST(LayoutBackendNegotiate, BlockMklCapabilityGemmBatch) {
  const auto r = lookup(make_block(false), true);
  EXPECT_EQ(r.vendor, VendorKind::Mkl);
  EXPECT_EQ(r.op_tag, OpTag::GemmBatch);
}

TEST(LayoutBackendNegotiate, MetaIsDiagTensordotDg) {
  const auto r = lookup(make_dense(Dtype::Float64, true), false);
  EXPECT_EQ(r.vendor, VendorKind::OpenBlas);
  EXPECT_EQ(r.op_tag, OpTag::TensordotDg);
}

TEST(LayoutBackendNegotiate, ClassOutsideTableLeavesVendorUnset) {
  NegotiateResult r{};
  r.vendor = VendorKind::Mkl;
  EXPECT_EQ(negotiate_indexed(static_cast<std::size_t>(MetaClass::Count), &r),
            ErrorCode::Invalid);
  EXPECT_EQ(r.vendor, VendorKind::Mkl);
}

TEST(LayoutBackendNegotiate, PermuteRow) {
  NegotiateResult dense{};
  NegotiateResult block{};
  EXPECT_EQ(negotiate_permute(make_dense(Dtype::Float64, false), false, &dense),
            ErrorCode::Ok);
  EXPECT_EQ(negotiate_permute(make_block(false), true, &block), ErrorCode::Ok);
  EXPECT_EQ(dense.vendor, VendorKind::HostNative);
  EXPECT_EQ(dense.op_tag, OpTag::Permute);
  EXPECT_EQ(block.vendor, dense.vendor);
  EXPECT_EQ(block.op_tag, OpTag::Permute);
}

TEST(LayoutBackendNegotiate, CacheSecondCallHits) {
  NegotiateCacheEntry cache{};
  cache.valid = false;
  cache.hits = 0;
  cache.computes = 0;
  const TensorMeta m = make_dense(Dtype::Float64, false);
  NegotiateResult a{};
  NegotiateResult b{};
  EXPECT_EQ(get_or_negotiate(m, false, &cache, &a), ErrorCode::Ok);
  EXPECT_EQ(get_or_negotiate(m, false, &cache, &b), ErrorCode::Ok);
  EXPECT_EQ(a.op_tag, b.op_tag);
  EXPECT_EQ(a.vendor, b.vendor);
  EXPECT_EQ(cache.computes, 1u);
  EXPECT_EQ(cache.hits, 1u);
}
