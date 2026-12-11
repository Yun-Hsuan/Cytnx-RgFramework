#include <gtest/gtest.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include "impl/modeling/unitensor_block_decompose/unitensor_block_decompose.hpp"

using cytnx::modeling::unitensor_block_decompose::eigh_owned_ut;
using cytnx::modeling::unitensor_block_decompose::svd_owned_ut;
using cytnx::modeling::unitensor_block_decompose::svd_truncate_owned_ut;
using cytnx::ssot::BondDir;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::SymmetryKind;
using cytnx::ssot::TensorMeta;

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

// Smoke / Recon. Sdd_internal.cpp publishes no U or VT buffer. Not a Cross-port.
// DenseNondiag loads a .cytnx file; this product is not that file.
TEST(UnitensorBlockDecompose, SvdCall) {
  const double a[6] = {1, 2, 3, 4, 5, 6};
  const int m = 3, n = 2, k = 2;
  const auto r = svd_owned_ut(make_dense_mxn(3, 2), a, sizeof(a), true);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  ASSERT_EQ(r.u.layout.dims[0], 3u);
  ASSERT_EQ(r.u.layout.dims[1], 2u);
  ASSERT_EQ(r.vt.layout.dims[0], 2u);
  ASSERT_EQ(r.vt.layout.dims[1], 2u);
  const auto* u = static_cast<const double*>(r.u.buffer.data);
  const auto* s = static_cast<const double*>(r.s.buffer.data);
  const auto* vt = static_cast<const double*>(r.vt.buffer.data);
  for (int i = 0; i < m; ++i) {
    for (int j = 0; j < n; ++j) {
      double acc = 0.0;
      for (int t = 0; t < k; ++t) acc += u[i * k + t] * s[t] * vt[t * n + j];
      EXPECT_NEAR(acc, a[i * n + j], 1e-8);
    }
  }
  for (int p = 0; p < k; ++p) {
    for (int sidx = 0; sidx < k; ++sidx) {
      double acc = 0.0;
      for (int i = 0; i < m; ++i) acc += u[i * k + p] * u[i * k + sidx];
      EXPECT_NEAR(acc, p == sidx ? 1.0 : 0.0, 1e-8);
    }
  }
}

// Gap: Svd.DenseOneElem draws uniform_(-10, 0). -3.5 is not that draw.
TEST(UnitensorBlockDecompose, SvdOneElemCall) {
  const double a[1] = {-3.5};
  const auto r = svd_owned_ut(make_dense_mxn(1, 1), a, sizeof(a), true);
  ASSERT_EQ(r.code, ErrorCode::Ok);
}

// Smoke / Recon. Eigh_internal.cpp publishes no factor buffer. Not a Cross-port.
// Stored [[2, 9], [1, 2]]. The product is [[2, 1], [1, 2]]. Spectrum is 1, 3.
TEST(UnitensorBlockDecompose, EighCall) {
  const double a[4] = {2.0, 9.0, 1.0, 2.0};
  const double seen[4] = {2.0, 1.0, 1.0, 2.0};
  const auto r = eigh_owned_ut(make_dense_mxn(2, 2), a, sizeof(a), true);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  const auto* w = static_cast<const double*>(r.w.buffer.data);
  const auto* v = static_cast<const double*>(r.v.buffer.data);
  double ws[2] = {w[0], w[1]};
  if (ws[0] > ws[1]) std::swap(ws[0], ws[1]);
  EXPECT_NEAR(ws[0], 1.0, 1e-8);
  EXPECT_NEAR(ws[1], 3.0, 1e-8);
  for (int row = 0; row < 2; ++row) {
    for (int col = 0; col < 2; ++col) {
      double acc = 0.0;
      for (int t = 0; t < 2; ++t) acc += w[t] * v[t * 2 + row] * v[t * 2 + col];
      EXPECT_NEAR(acc, seen[row * 2 + col], 1e-8);
    }
  }
}

TEST(UnitensorBlockDecompose, EighNonSquareExtent) {
  const double a[6] = {};
  EXPECT_EQ(eigh_owned_ut(make_dense_mxn(2, 3), a, sizeof(a), true).code,
            ErrorCode::Extent);
}

TEST(UnitensorBlockDecompose, SvdNbytesMismatchExtent) {
  const double a[4] = {};
  EXPECT_EQ(svd_owned_ut(make_dense_mxn(2, 2), a, 8, true).code,
            ErrorCode::Extent);
}

// Gap: Svd_truncate_test.cpp loads test_data_base/linalg/Svd_truncate/*.cytnx.
TEST(UnitensorBlockDecompose, SvdTruncateCall) {
  const double a[4] = {2.0, 0.0, 0.0, 1.0};
  const auto r = svd_truncate_owned_ut(make_dense_mxn(2, 2), a, sizeof(a), 1, true);
  ASSERT_EQ(r.code, ErrorCode::Ok);
}
