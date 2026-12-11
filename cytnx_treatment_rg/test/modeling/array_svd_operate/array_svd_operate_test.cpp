#include <gtest/gtest.h>
#include <algorithm>
#include <vector>
#include "impl/modeling/array_svd_operate/array_svd_operate.hpp"

using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;
using cytnx::ssot::OpRequestSpec;

namespace {
void expect_svd_smoke(const double* a, const double* u, const double* s, const double* vt, int m,
                      int n) {
  const int k = std::min(m, n);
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
}  // namespace

// Smoke / Recon. Sdd_internal.cpp publishes no U or VT buffer. Not a Cross-port.
// Svd_test.cpp DenseNondiag loads a .cytnx file; this product is not that file.
TEST(ArraySvdOperate, GesddCall) {
  const int m = 3, n = 2;
  std::vector<double> a{1, 2, 3, 4, 5, 6};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.layout_a = cytnx::ssot::contiguous_rank2(3, 2);
  req.a = a.data();
  auto r = cytnx::modeling::svd_owned(req, true);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  ASSERT_EQ(r.u.layout.dims[0], 3u);
  ASSERT_EQ(r.u.layout.dims[1], 2u);
  ASSERT_EQ(r.vt.layout.dims[0], 2u);
  ASSERT_EQ(r.vt.layout.dims[1], 2u);
  expect_svd_smoke(a.data(), static_cast<const double*>(r.u.buffer.data),
                   static_cast<const double*>(r.s.buffer.data),
                   static_cast<const double*>(r.vt.buffer.data), m, n);
}

// Gap: Svd_truncate_test.cpp loads test_data_base/linalg/Svd_truncate/*.cytnx.
TEST(ArraySvdOperate, TruncateCall) {
  std::vector<double> a{2, 0, 0, 1e-12};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.layout_a = cytnx::ssot::contiguous_rank2(2, 2);
  req.a = a.data();
  auto r = cytnx::modeling::svd_truncate_owned(req, 1e-6);
  ASSERT_EQ(r.code, ErrorCode::Ok);
}
