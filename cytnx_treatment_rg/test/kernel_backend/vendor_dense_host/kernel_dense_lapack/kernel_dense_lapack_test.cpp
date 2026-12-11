#include <gtest/gtest.h>
#include <algorithm>
#include <complex>
#include <vector>
#include "impl/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.hpp"

using cytnx::ssot::ErrorCode;

namespace {

void expect_near_mat(const double* got, const double* want, int n, double tol) {
  for (int i = 0; i < n; ++i) EXPECT_NEAR(got[i], want[i], tol) << i;
}

// Smoke / Recon. Q is m x k, R is k x n, both row-major.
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

// Smoke / Recon. U is m x k, VT is k x n, both row-major.
void expect_svd_smoke(const double* a, const double* u, const double* s, const double* vt,
                      int m, int n) {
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

// Layout-blind smoke. det(A^T) = det(A). CPU Det_test.cpp does not publish -2.
// This does not clear the getrf site.
TEST(KernelDenseLapack, DetF64TwoByTwo) {
  std::vector<double> a{1.0, 2.0, 3.0, 4.0};
  double out = 0.0;
  ASSERT_EQ(cytnx::kernel::det_f64(a.data(), 2, &out), ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(out, -2.0);
}

// Smoke / Recon. InvM_inplace_internal.cpp publishes no inverse buffer.
// Bytes are inv of the column-major view, read row-major. Not a Cross-port.
TEST(KernelDenseLapack, InvmF64TwoByTwo) {
  std::vector<double> a{4.0, 7.0, 2.0, 6.0};
  std::vector<double> out(4);
  ASSERT_EQ(cytnx::kernel::invm_f64(a.data(), 2, out.data()), ErrorCode::Ok);
  const double want[4] = {0.6, -0.7, -0.2, 0.4};
  expect_near_mat(out.data(), want, 4, 1e-12);
}

// Smoke / Recon. QR_internal.cpp publishes no Q or R buffer. Not a Cross-port.
// Tall 3 x 2 so Q row stride is k, not m.
TEST(KernelDenseLapack, QrF64Call) {
  const int m = 3, n = 2;
  std::vector<double> a{1, 2, 3, 4, 5, 6};
  std::vector<double> q(m * n), r(n * n);
  ASSERT_EQ(cytnx::kernel::qr_f64(a.data(), m, n, q.data(), r.data()), ErrorCode::Ok);
  expect_qr_smoke(a.data(), q.data(), r.data(), m, n);
}

// Smoke / Recon. Gesvd_internal.cpp publishes no U or VT buffer. Not a Cross-port.
// Tall 3 x 2 so U row stride is k, not m.
TEST(KernelDenseLapack, GesvdF64Call) {
  const int m = 3, n = 2;
  std::vector<double> a{1, 2, 3, 4, 5, 6};
  std::vector<double> u(m * n), s(n), vt(n * n);
  ASSERT_EQ(cytnx::kernel::gesvd_f64(a.data(), m, n, u.data(), s.data(), vt.data(), true),
            ErrorCode::Ok);
  expect_svd_smoke(a.data(), u.data(), s.data(), vt.data(), m, n);
}

// Smoke / Recon. Sdd_internal.cpp publishes no U or VT buffer. Not a Cross-port.
TEST(KernelDenseLapack, GesddF64Call) {
  const int m = 3, n = 2;
  std::vector<double> a{1, 2, 3, 4, 5, 6};
  std::vector<double> u(m * n), s(n), vt(n * n);
  ASSERT_EQ(cytnx::kernel::gesdd_f64(a.data(), m, n, u.data(), s.data(), vt.data(), true),
            ErrorCode::Ok);
  expect_svd_smoke(a.data(), u.data(), s.data(), vt.data(), m, n);
}

// Smoke / Recon. Eigh_internal.cpp publishes no factor buffer. Not a Cross-port.
// Stored [[2, 9], [1, 2]]. COL_MAJOR 'U' reads the 1, so the symmetric
// matrix is [[2, 1], [1, 2]] and the spectrum is 1, 3. The unread 9 is not
// in the product. Eigenvector k is row k.
TEST(KernelDenseLapack, EighF64Call) {
  const double stored[4] = {2, 9, 1, 2};
  const double seen[4] = {2, 1, 1, 2};
  std::vector<double> w(2), v(4);
  ASSERT_EQ(cytnx::kernel::eigh_f64(stored, 2, w.data(), v.data(), true), ErrorCode::Ok);
  std::vector<double> ws = w;
  std::sort(ws.begin(), ws.end());
  EXPECT_NEAR(ws[0], 1.0, 1e-8);
  EXPECT_NEAR(ws[1], 3.0, 1e-8);
  for (int r = 0; r < 2; ++r) {
    for (int c = 0; c < 2; ++c) {
      double acc = 0.0;
      for (int t = 0; t < 2; ++t) acc += w[t] * v[t * 2 + r] * v[t * 2 + c];
      EXPECT_NEAR(acc, seen[r * 2 + c], 1e-8);
    }
  }
}

// Smoke / Recon. Eig_internal.cpp publishes no vector buffer. Not a Cross-port.
// Row k is a left eigenvector of the row-major matrix: u^H A = w u^H.
TEST(KernelDenseLapack, EigC128Call) {
  using C = std::complex<double>;
  const int n = 2;
  std::vector<C> a{C(1, 0), C(2, 0.5), C(3, -0.25), C(4, 0)};
  std::vector<C> w(n), v(n * n);
  ASSERT_EQ(cytnx::kernel::eig_c128(a.data(), n, w.data(), v.data(), true), ErrorCode::Ok);
  for (int t = 0; t < n; ++t) {
    for (int r = 0; r < n; ++r) {
      C acc = 0;
      for (int c = 0; c < n; ++c) acc += std::conj(v[t * n + c]) * a[r * n + c];
      const C want = w[t] * std::conj(v[t * n + r]);
      EXPECT_NEAR(acc.real(), want.real(), 1e-8);
      EXPECT_NEAR(acc.imag(), want.imag(), 1e-8);
    }
  }
}

// Self-oracle. Call shape already matches gelsd ROW_MAJOR. Not a baseline buffer.
TEST(KernelDenseLapack, LstsqF64Self) {
  std::vector<double> a{1, 1, 1, 2, 1, 3};
  std::vector<double> b{6, 6, 8};
  std::vector<double> x(2), s(2);
  std::size_t rank = 0;
  ASSERT_EQ(cytnx::kernel::lstsq_f64(a.data(), 3, 2, b.data(), 1, x.data(), s.data(), &rank),
            ErrorCode::Ok);
  EXPECT_EQ(rank, 2u);
  EXPECT_NEAR(x[0], 14.0 / 3.0, 1e-8);
  EXPECT_NEAR(x[1], 1.0, 1e-8);
}

// dstev COL_MAJOR. Diagonal 2,3 with a zero sub-diagonal. Not LanczosUt.K1Test.
TEST(KernelDenseLapack, StevF64Ground) {
  double diag[2] = {2.0, 3.0};
  double sub[1] = {0.0};
  double z[4] = {};
  ASSERT_EQ(cytnx::kernel::stev_f64(diag, sub, 2, z, true), ErrorCode::Ok);
  EXPECT_NEAR(diag[0], 2.0, 1e-12);
  EXPECT_NEAR(diag[1], 3.0, 1e-12);
  EXPECT_NEAR(std::fabs(z[0]), 1.0, 1e-8);
  EXPECT_NEAR(z[1], 0.0, 1e-8);
}
