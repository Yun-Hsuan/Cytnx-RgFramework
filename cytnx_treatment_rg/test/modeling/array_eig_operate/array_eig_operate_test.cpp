#include <gtest/gtest.h>
#include <complex>
#include <vector>
#include "impl/modeling/array_eig_operate/array_eig_operate.hpp"

using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;
using cytnx::ssot::OpRequestSpec;

// Smoke / Recon. Eig_internal.cpp publishes no vector buffer. Not a Cross-port.
// Float64 promotes to Complex128. Row k is a left eigenvector: u^H A = w u^H.
TEST(ArrayEigOperate, RealPromoteCall) {
  const int n = 2;
  std::vector<double> a{1, 2, 3, 4};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.layout_a = cytnx::ssot::contiguous_rank2(2, 2);
  req.a = a.data();
  auto r = cytnx::modeling::eig_owned(req, true);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  using C = std::complex<double>;
  const auto* w = static_cast<const C*>(r.w.buffer.data);
  const auto* v = static_cast<const C*>(r.v.buffer.data);
  const C ac[4] = {C(1, 0), C(2, 0), C(3, 0), C(4, 0)};
  for (int t = 0; t < n; ++t) {
    for (int row = 0; row < n; ++row) {
      C acc = 0;
      for (int col = 0; col < n; ++col) acc += std::conj(v[t * n + col]) * ac[row * n + col];
      const C want = w[t] * std::conj(v[t * n + row]);
      EXPECT_NEAR(acc.real(), want.real(), 1e-8);
      EXPECT_NEAR(acc.imag(), want.imag(), 1e-8);
    }
  }
}
