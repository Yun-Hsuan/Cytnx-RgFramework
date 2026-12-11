#include <gtest/gtest.h>
#include <algorithm>
#include <vector>
#include "impl/modeling/array_qr_operate/array_qr_operate.hpp"

using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;
using cytnx::ssot::OpRequestSpec;

namespace {
void expect_qr_smoke(const double* a, const double* q, const double* r, int m, int n) {
  const int k = std::min(m, n);
  for (int i = 0; i < m; ++i) {
    for (int j = 0; j < n; ++j) {
      double acc = 0.0;
      for (int t = 0; t < k; ++t) acc += q[i * k + t] * r[t * n + j];
      EXPECT_NEAR(acc, a[i * n + j], 1e-8);
    }
  }
  for (int p = 0; p < k; ++p) {
    for (int s = 0; s < k; ++s) {
      double acc = 0.0;
      for (int i = 0; i < m; ++i) acc += q[i * k + p] * q[i * k + s];
      EXPECT_NEAR(acc, p == s ? 1.0 : 0.0, 1e-8);
    }
  }
}
}  // namespace

// Smoke / Recon. QR_internal.cpp publishes no Q or R buffer. Not a Cross-port.
// Tall 3 x 2 so Q row stride is k, not m.
TEST(ArrayQrOperate, QrF64Call) {
  const int m = 3, n = 2;
  std::vector<double> a{1, 2, 3, 4, 5, 6};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.layout_a = cytnx::ssot::contiguous_rank2(3, 2);
  req.a = a.data();
  auto r = cytnx::modeling::qr_owned(req);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  ASSERT_EQ(r.q.layout.dims[0], 3u);
  ASSERT_EQ(r.q.layout.dims[1], 2u);
  ASSERT_EQ(r.r.layout.dims[0], 2u);
  ASSERT_EQ(r.r.layout.dims[1], 2u);
  expect_qr_smoke(a.data(), static_cast<const double*>(r.q.buffer.data),
                  static_cast<const double*>(r.r.buffer.data), m, n);
}
