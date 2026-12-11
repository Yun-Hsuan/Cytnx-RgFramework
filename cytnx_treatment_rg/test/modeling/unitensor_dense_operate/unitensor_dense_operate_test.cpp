#include <gtest/gtest.h>
#include <cmath>
#include <cstdint>
#include <cstring>
#include "impl/modeling/unitensor_dense_operate/unitensor_dense_operate.hpp"
#include "impl/kernel_backend/vendor_host_native/kernel_host_native/kernel_host_native.hpp"

using cytnx::kernel::permute_nd_f64;
using cytnx::modeling::unitensor_dense_operate::add_same_owned;
using cytnx::modeling::unitensor_dense_operate::clone_owned;
using cytnx::modeling::unitensor_dense_operate::diag_inv_owned;
using cytnx::modeling::unitensor_dense_operate::item_scalar;
using cytnx::modeling::unitensor_dense_operate::normalize_diag_owned;
using cytnx::modeling::unitensor_dense_operate::put_block_owned;
using cytnx::modeling::unitensor_dense_operate::combine_bonds_owned;
using cytnx::modeling::unitensor_dense_operate::contiguous_owned;
using cytnx::modeling::unitensor_dense_operate::conj_owned;
using cytnx::modeling::unitensor_dense_operate::dagger_owned;
using cytnx::modeling::unitensor_dense_operate::flattened_dimension;
using cytnx::modeling::unitensor_dense_operate::from_buffer;
using cytnx::modeling::unitensor_dense_operate::k_rowrank_keep;
using cytnx::modeling::unitensor_dense_operate::mul_scalar_owned;
using cytnx::modeling::unitensor_dense_operate::permute_owned;
using cytnx::modeling::unitensor_dense_operate::relabel_owned;
using cytnx::modeling::unitensor_dense_operate::reshape_owned;
using cytnx::modeling::unitensor_dense_operate::set_rowrank_owned;
using cytnx::modeling::unitensor_dense_operate::to_dense_from_diag_owned;
using cytnx::modeling::unitensor_dense_operate::trace_owned;
using cytnx::modeling::unitensor_dense_operate::transpose_owned;
using cytnx::modeling::unitensor_dense_operate::truncate_owned_stub;
using cytnx::ssot::BondDir;
using cytnx::ssot::BondSpec;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::SymmetryKind;
using cytnx::ssot::TensorMeta;

static TensorMeta make_dense_2x3() {
  TensorMeta m{};
  m.rowrank = 1;
  m.is_diag = false;
  m.is_braket_form = false;
  m.dtype = Dtype::Float64;
  m.n_bonds = 2;
  m.bonds[0] = {BondDir::Regular, SymmetryKind::None, 2, false};
  m.bonds[1] = {BondDir::Regular, SymmetryKind::None, 3, false};
  m.n_labels = 2;
  std::memcpy(m.label_stubs[0], "a", 2);
  std::memcpy(m.label_stubs[1], "b", 2);
  return m;
}

TEST(UnitensorDenseOperate, SwapAxesMatchesHostOracle) {
  const double src[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
  const std::uint64_t axes[2] = {1, 0};
  const auto view = permute_owned(make_dense_2x3(), src, sizeof(src), axes);
  ASSERT_EQ(view.code, ErrorCode::Ok);
  EXPECT_FALSE(view.view.layout.contiguous);
  const auto* held = static_cast<const double*>(view.view.buffer.data);
  ASSERT_NE(held, nullptr);
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(held[i], src[i]);
  const auto r = contiguous_owned(view);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_TRUE(r.view.layout.contiguous);
  EXPECT_EQ(r.view.layout.dims[0], 3u);
  EXPECT_EQ(r.view.layout.dims[1], 2u);
  EXPECT_EQ(r.meta.bonds[0].dim, 3u);
  EXPECT_EQ(r.meta.bonds[1].dim, 2u);

  double oracle[6] = {};
  const std::uint64_t shape[2] = {2, 3};
  ASSERT_EQ(permute_nd_f64(src, oracle, shape, 2, axes), ErrorCode::Ok);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  ASSERT_NE(got, nullptr);
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(got[i], oracle[i]);
}

TEST(UnitensorDenseOperate, IdentityAxesBufferEqual) {
  const double src[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
  const std::uint64_t axes[2] = {0, 1};
  const auto r = permute_owned(make_dense_2x3(), src, sizeof(src), axes);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.view.layout.dims[0], 2u);
  EXPECT_EQ(r.view.layout.dims[1], 3u);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  ASSERT_NE(got, nullptr);
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(got[i], src[i]);
}

TEST(UnitensorDenseOperate, DuplicateAxesInvalid) {
  const double src[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
  const std::uint64_t axes[2] = {0, 0};
  const auto r = permute_owned(make_dense_2x3(), src, sizeof(src), axes);
  EXPECT_EQ(r.code, ErrorCode::Invalid);
}

TEST(UnitensorDenseOperate, MetaBondsFollowAxes) {
  const double src[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
  const std::uint64_t axes[2] = {1, 0};
  TensorMeta in = make_dense_2x3();
  in.bonds[0].dir = BondDir::Ket;
  in.bonds[1].dir = BondDir::Bra;
  const auto r = permute_owned(in, src, sizeof(src), axes);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.meta.bonds[0].dir, BondDir::Bra);
  EXPECT_EQ(r.meta.bonds[1].dir, BondDir::Ket);
  EXPECT_EQ(r.meta.bonds[0].dim, 3u);
  EXPECT_EQ(r.meta.bonds[1].dim, 2u);
  EXPECT_STREQ(r.meta.label_stubs[0], "b");
  EXPECT_STREQ(r.meta.label_stubs[1], "a");
}

// Case-port P1/P2: DenseUniTensor 3x4x5 index law (f64; deterministic fill).
static TensorMeta make_dense_3x4x5() {
  TensorMeta m{};
  m.rowrank = 1;
  m.is_diag = false;
  m.is_braket_form = false;
  m.dtype = Dtype::Float64;
  m.n_bonds = 3;
  m.bonds[0] = {BondDir::Regular, SymmetryKind::None, 3, false};
  m.bonds[1] = {BondDir::Regular, SymmetryKind::None, 4, false};
  m.bonds[2] = {BondDir::Regular, SymmetryKind::None, 5, false};
  m.n_labels = 3;
  std::memcpy(m.label_stubs[0], "0", 2);
  std::memcpy(m.label_stubs[1], "1", 2);
  std::memcpy(m.label_stubs[2], "2", 2);
  return m;
}

static void fill_3x4x5(double* buf) {
  for (std::uint64_t i = 0; i < 3; ++i) {
    for (std::uint64_t j = 0; j < 4; ++j) {
      for (std::uint64_t k = 0; k < 5; ++k) {
        buf[i * 20 + j * 5 + k] = static_cast<double>(i * 20 + j * 5 + k);
      }
    }
  }
}

// Gap: permute answers live in test_data_base .cytnx files. This index map is derived.
TEST(UnitensorDenseOperate, PermuteAxes102Derived) {
  double src[60];
  fill_3x4x5(src);
  const std::uint64_t axes[3] = {1, 0, 2};
  const auto view = permute_owned(make_dense_3x4x5(), src, sizeof(src), axes);
  ASSERT_EQ(view.code, ErrorCode::Ok);
  EXPECT_FALSE(view.view.layout.contiguous);
  const auto r = contiguous_owned(view);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.meta.bonds[0].dim, 4u);
  EXPECT_EQ(r.meta.bonds[1].dim, 3u);
  EXPECT_EQ(r.meta.bonds[2].dim, 5u);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  ASSERT_NE(got, nullptr);
  for (std::uint64_t i = 0; i < 3; ++i) {
    for (std::uint64_t j = 0; j < 4; ++j) {
      for (std::uint64_t k = 0; k < 5; ++k) {
        const double expect = src[i * 20 + j * 5 + k];
        const double actual = got[j * 15 + i * 5 + k];
        EXPECT_DOUBLE_EQ(actual, expect) << "i=" << i << " j=" << j << " k=" << k;
      }
    }
  }
}

TEST(UnitensorDenseOperate, CasePortPermuteIdentityMapBufferEqual) {
  double src[60];
  fill_3x4x5(src);
  const std::uint64_t axes[3] = {0, 1, 2};
  const auto r = permute_owned(make_dense_3x4x5(), src, sizeof(src), axes);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.meta.bonds[0].dim, 3u);
  EXPECT_EQ(r.meta.bonds[1].dim, 4u);
  EXPECT_EQ(r.meta.bonds[2].dim, 5u);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  ASSERT_NE(got, nullptr);
  for (int i = 0; i < 60; ++i) EXPECT_DOUBLE_EQ(got[i], src[i]);
}

// --- Meta pack ---
TEST(UnitensorDenseOperate, FlattenedDimensionProduct) {
  EXPECT_EQ(flattened_dimension(make_dense_2x3()), 6u);
  EXPECT_EQ(flattened_dimension(make_dense_3x4x5()), 60u);
}

TEST(UnitensorDenseOperate, FromBufferOwnedCopy) {
  const double src[6] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  const auto r = from_buffer(make_dense_2x3(), src, sizeof(src));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  ASSERT_NE(got, nullptr);
  EXPECT_NE(got, src);
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(got[i], src[i]);
}

TEST(UnitensorDenseOperate, FromBufferExtentMismatch) {
  const double src[6] = {};
  EXPECT_EQ(from_buffer(make_dense_2x3(), src, 8).code, ErrorCode::Extent);
}

TEST(UnitensorDenseOperate, RelabelOwnedOkAndMismatch) {
  char labels[2][16] = {};
  std::memcpy(labels[0], "x", 2);
  std::memcpy(labels[1], "y", 2);
  const auto ok = relabel_owned(make_dense_2x3(), labels, 2);
  ASSERT_EQ(ok.code, ErrorCode::Ok);
  EXPECT_STREQ(ok.meta.label_stubs[0], "x");
  EXPECT_STREQ(ok.meta.label_stubs[1], "y");
  EXPECT_EQ(relabel_owned(make_dense_2x3(), labels, 1).code, ErrorCode::Invalid);
}

TEST(UnitensorDenseOperate, SetRowrankOwnedOkAndOverflow) {
  const double src[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
  const auto ok = set_rowrank_owned(make_dense_2x3(), src, sizeof(src), 2);
  ASSERT_EQ(ok.code, ErrorCode::Ok);
  EXPECT_EQ(ok.meta.rowrank, 2u);
  EXPECT_EQ(set_rowrank_owned(make_dense_2x3(), src, sizeof(src), 3).code,
            ErrorCode::Invalid);
}

// --- Geometry pack ---
TEST(UnitensorDenseOperate, PermuteSetsRowrankArg) {
  const double src[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
  const std::uint64_t axes[2] = {0, 1};
  const auto keep = permute_owned(make_dense_2x3(), src, sizeof(src), axes);
  ASSERT_EQ(keep.code, ErrorCode::Ok);
  EXPECT_EQ(keep.meta.rowrank, 1u);
  const auto set =
      permute_owned(make_dense_2x3(), src, sizeof(src), axes, 0);
  ASSERT_EQ(set.code, ErrorCode::Ok);
  EXPECT_EQ(set.meta.rowrank, 0u);
  EXPECT_EQ(permute_owned(make_dense_2x3(), src, sizeof(src), axes, 9).code,
            ErrorCode::Invalid);
  (void)k_rowrank_keep;
}

TEST(UnitensorDenseOperate, ReshapeOwnedProductOk) {
  const double src[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
  const std::uint64_t dims[3] = {1, 2, 3};
  const auto r =
      reshape_owned(make_dense_2x3(), src, sizeof(src), dims, 3, 1);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.meta.n_bonds, 3u);
  EXPECT_EQ(r.meta.bonds[0].dim, 1u);
  EXPECT_EQ(r.meta.bonds[1].dim, 2u);
  EXPECT_EQ(r.meta.bonds[2].dim, 3u);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(got[i], src[i]);
}

TEST(UnitensorDenseOperate, ReshapeOwnedProductMismatch) {
  const double src[6] = {};
  const std::uint64_t dims[2] = {2, 2};
  EXPECT_EQ(reshape_owned(make_dense_2x3(), src, sizeof(src), dims, 2, 1).code,
            ErrorCode::Extent);
}

TEST(UnitensorDenseOperate, ReshapeNonContiguousFaults) {
  const double src[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
  const std::uint64_t axes[2] = {1, 0};
  const auto view = permute_owned(make_dense_2x3(), src, sizeof(src), axes);
  ASSERT_EQ(view.code, ErrorCode::Ok);
  const std::uint64_t dims[2] = {3, 2};
  EXPECT_EQ(reshape_owned(view.meta, view.view.buffer.data, view.view.buffer.nbytes,
                          dims, 2, 1, view.view.layout.contiguous)
                .code,
            ErrorCode::Invalid);
}

TEST(UnitensorDenseOperate, CombineBondsContiguous) {
  double src[60];
  fill_3x4x5(src);
  const std::uint64_t axes[2] = {1, 2};
  const auto r =
      combine_bonds_owned(make_dense_3x4x5(), src, sizeof(src), axes, 2);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.meta.n_bonds, 2u);
  EXPECT_EQ(r.meta.bonds[0].dim, 3u);
  EXPECT_EQ(r.meta.bonds[1].dim, 20u);
  EXPECT_STREQ(r.meta.label_stubs[1], "c0");
  const std::uint64_t bad[2] = {0, 2};
  EXPECT_EQ(
      combine_bonds_owned(make_dense_3x4x5(), src, sizeof(src), bad, 2).code,
      ErrorCode::Invalid);
}

// --- Algebra pack ---
TEST(UnitensorDenseOperate, TransposeReverseAxes) {
  const double src[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
  const auto view = transpose_owned(make_dense_2x3(), src, sizeof(src));
  ASSERT_EQ(view.code, ErrorCode::Ok);
  EXPECT_FALSE(view.view.layout.contiguous);
  const auto r = contiguous_owned(view);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.meta.bonds[0].dim, 3u);
  EXPECT_EQ(r.meta.bonds[1].dim, 2u);
  const std::uint64_t axes[2] = {1, 0};
  double oracle[6] = {};
  const std::uint64_t shape[2] = {2, 3};
  ASSERT_EQ(permute_nd_f64(src, oracle, shape, 2, axes), ErrorCode::Ok);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(got[i], oracle[i]);
}

TEST(UnitensorDenseOperate, DaggerEqualsTransposeF64) {
  const double src[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
  const auto t = transpose_owned(make_dense_2x3(), src, sizeof(src));
  const auto d = dagger_owned(make_dense_2x3(), src, sizeof(src));
  ASSERT_EQ(t.code, ErrorCode::Ok);
  ASSERT_EQ(d.code, ErrorCode::Ok);
  const auto* gt = static_cast<const double*>(t.view.buffer.data);
  const auto* gd = static_cast<const double*>(d.view.buffer.data);
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(gt[i], gd[i]);
}

TEST(UnitensorDenseOperate, ConjCopyF64) {
  const double src[6] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
  const auto r = conj_owned(make_dense_2x3(), src, sizeof(src));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  EXPECT_NE(got, src);
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(got[i], src[i]);
}

TEST(UnitensorDenseOperate, Trace2x2MatrixScalar) {
  TensorMeta m{};
  m.rowrank = 1;
  m.dtype = Dtype::Float64;
  m.n_bonds = 2;
  m.bonds[0] = {BondDir::Regular, SymmetryKind::None, 2, false};
  m.bonds[1] = {BondDir::Regular, SymmetryKind::None, 2, false};
  const double src[4] = {1.0, 2.0, 3.0, 4.0};  // [[1,2],[3,4]] trace=5
  const auto r = trace_owned(m, src, sizeof(src), 0, 1);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_EQ(r.meta.n_bonds, 0u);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  ASSERT_NE(got, nullptr);
  EXPECT_DOUBLE_EQ(got[0], 5.0);
}

// --- Elementwise / diag ---
TEST(UnitensorDenseOperate, MulScalarOwned) {
  const double src[6] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  const auto r = mul_scalar_owned(make_dense_2x3(), src, sizeof(src), 2.0);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(got[i], src[i] * 2.0);
}

TEST(UnitensorDenseOperate, AddSameOwnedAndMismatch) {
  const double a[6] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  const double b[6] = {6.0, 5.0, 4.0, 3.0, 2.0, 1.0};
  const auto r = add_same_owned(make_dense_2x3(), a, sizeof(a), b, sizeof(b));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  for (int i = 0; i < 6; ++i) EXPECT_DOUBLE_EQ(got[i], 7.0);
  EXPECT_EQ(add_same_owned(make_dense_2x3(), a, sizeof(a), b, 8).code,
            ErrorCode::Extent);
}

TEST(UnitensorDenseOperate, ToDenseFromDiagRank2) {
  TensorMeta m{};
  m.rowrank = 1;
  m.is_diag = true;
  m.dtype = Dtype::Float64;
  m.n_bonds = 2;
  m.bonds[0] = {BondDir::Regular, SymmetryKind::None, 3, false};
  m.bonds[1] = {BondDir::Regular, SymmetryKind::None, 3, false};
  const double diag[3] = {1.0, 2.0, 3.0};
  const auto r = to_dense_from_diag_owned(m, diag, sizeof(diag));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_FALSE(r.meta.is_diag);
  EXPECT_EQ(r.meta.n_bonds, 2u);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  EXPECT_DOUBLE_EQ(got[0], 1.0);
  EXPECT_DOUBLE_EQ(got[1], 0.0);
  EXPECT_DOUBLE_EQ(got[4], 2.0);
  EXPECT_DOUBLE_EQ(got[8], 3.0);
}

// Self-oracle. 1/sqrt(2) here is not PhysicsSpin.OneComponents.
TEST(UnitensorDenseOperate, NormalizeDiagSelf) {
  TensorMeta m{};
  m.rowrank = 1;
  m.is_diag = true;
  m.dtype = Dtype::Float64;
  m.n_bonds = 2;
  m.bonds[0] = {BondDir::Regular, SymmetryKind::None, 2, false};
  m.bonds[1] = {BondDir::Regular, SymmetryKind::None, 2, false};
  const double ones[2] = {1.0, 1.0};
  const auto r = normalize_diag_owned(m, ones, sizeof(ones));
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_TRUE(r.meta.is_diag);
  const auto* got = static_cast<const double*>(r.view.buffer.data);
  ASSERT_NE(got, nullptr);
  const double expect = 1.0 / std::sqrt(2.0);
  EXPECT_NEAR(got[0], expect, 1e-12);
  EXPECT_NEAR(got[1], expect, 1e-12);
}

TEST(UnitensorDenseOperate, CasePortL1CloneAndPutBlock) {
  TensorMeta v{};
  v.dtype = Dtype::Float64;
  v.n_bonds = 1;
  v.bonds[0] = {BondDir::Regular, SymmetryKind::None, 3, false};
  double src[3] = {1.0, 2.0, 3.0};
  const auto c = clone_owned(v, src, sizeof(src));
  ASSERT_EQ(c.code, ErrorCode::Ok);
  auto* dst = static_cast<double*>(
      const_cast<void*>(static_cast<const void*>(c.view.buffer.data)));
  ASSERT_NE(dst, nullptr);
  EXPECT_NE(static_cast<void*>(dst), static_cast<void*>(src));
  EXPECT_DOUBLE_EQ(dst[0], 1.0);
  EXPECT_DOUBLE_EQ(dst[1], 2.0);
  EXPECT_DOUBLE_EQ(dst[2], 3.0);
  src[0] = 9.0;
  EXPECT_DOUBLE_EQ(dst[0], 1.0);
  EXPECT_DOUBLE_EQ(dst[1], 2.0);
  EXPECT_DOUBLE_EQ(dst[2], 3.0);

  TensorMeta d{};
  d.rowrank = 1;
  d.is_diag = true;
  d.dtype = Dtype::Float64;
  d.n_bonds = 2;
  d.bonds[0] = {BondDir::Regular, SymmetryKind::None, 2, false};
  d.bonds[1] = {BondDir::Regular, SymmetryKind::None, 2, false};
  const double oldd[2] = {0.0, 0.0};
  const double block[2] = {1.0, 1.0};
  const auto p = put_block_owned(d, oldd, sizeof(oldd), block, sizeof(block));
  ASSERT_EQ(p.code, ErrorCode::Ok);
  EXPECT_TRUE(p.meta.is_diag);
  const auto* pd = static_cast<const double*>(p.view.buffer.data);
  ASSERT_NE(pd, nullptr);
  EXPECT_DOUBLE_EQ(pd[0], 1.0);
  EXPECT_DOUBLE_EQ(pd[1], 1.0);
}

TEST(UnitensorDenseOperate, TruncateStubInvalid) {
  const double src[6] = {};
  EXPECT_EQ(truncate_owned_stub(make_dense_2x3(), src, sizeof(src)).code,
            ErrorCode::Invalid);
}
