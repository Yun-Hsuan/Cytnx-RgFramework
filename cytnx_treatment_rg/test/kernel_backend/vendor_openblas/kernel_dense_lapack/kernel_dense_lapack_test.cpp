#include <gtest/gtest.h>
#include <complex>
#include <vector>
#include "impl/kernel_backend/vendor_openblas/kernel_dense_lapack/kernel_dense_lapack.hpp"

using cytnx::ssot::ErrorCode;

TEST(KernelDenseLapack, DetF64TwoByTwo) {
  std::vector<double> a{1.0, 2.0, 3.0, 4.0};
  double out = 0.0;
  ASSERT_EQ(cytnx::kernel::det_f64(a.data(), 2, &out), ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(out, -2.0);
}

TEST(KernelDenseLapack, InvmF64TwoByTwo) {
  std::vector<double> a{4.0, 7.0, 2.0, 6.0};
  std::vector<double> out(4);
  ASSERT_EQ(cytnx::kernel::invm_f64(a.data(), 2, out.data()), ErrorCode::Ok);
  EXPECT_NEAR(out[0], 0.6, 1e-12);
  EXPECT_NEAR(out[1], -0.7, 1e-12);
  EXPECT_NEAR(out[2], -0.2, 1e-12);
  EXPECT_NEAR(out[3], 0.4, 1e-12);
}

TEST(KernelDenseLapack, QrF64Reconstruct) {
  // A 3x2
  std::vector<double> a{1, 2, 3, 4, 5, 6};
  std::vector<double> q(3 * 2), r(2 * 2);
  ASSERT_EQ(cytnx::kernel::qr_f64(a.data(), 3, 2, q.data(), r.data()), ErrorCode::Ok);
  // Q*R approx A
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 2; ++j) {
      double s = 0;
      for (int k = 0; k < 2; ++k) s += q[i * 2 + k] * r[k * 2 + j];
      EXPECT_NEAR(s, a[i * 2 + j], 1e-10);
    }
  }
}

TEST(KernelDenseLapack, GesvdF64Recon) {
  std::vector<double> a{1, 2, 3, 4, 5, 6};  // 2x3
  std::vector<double> u(2 * 2), s(2), vt(2 * 3);
  ASSERT_EQ(cytnx::kernel::gesvd_f64(a.data(), 2, 3, u.data(), s.data(), vt.data(), true),
            ErrorCode::Ok);
  EXPECT_GE(s[0], s[1]);
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 3; ++j) {
      double acc = 0;
      for (int k = 0; k < 2; ++k) acc += u[i * 2 + k] * s[k] * vt[k * 3 + j];
      EXPECT_NEAR(acc, a[i * 3 + j], 1e-9);
    }
  }
}

TEST(KernelDenseLapack, GesddF64Recon) {
  std::vector<double> a{1, 0, 0, 2};  // 2x2
  std::vector<double> u(4), s(2), vt(4);
  ASSERT_EQ(cytnx::kernel::gesdd_f64(a.data(), 2, 2, u.data(), s.data(), vt.data(), true),
            ErrorCode::Ok);
  EXPECT_NEAR(s[0], 2.0, 1e-9);
  EXPECT_NEAR(s[1], 1.0, 1e-9);
}

TEST(KernelDenseLapack, EighF64Diag) {
  std::vector<double> a{2, 0, 0, 3};
  std::vector<double> w(2), v(4);
  ASSERT_EQ(cytnx::kernel::eigh_f64(a.data(), 2, w.data(), v.data(), true), ErrorCode::Ok);
  EXPECT_NEAR(w[0], 2.0, 1e-10);
  EXPECT_NEAR(w[1], 3.0, 1e-10);
}

TEST(KernelDenseLapack, EigC128) {
  using C = std::complex<double>;
  std::vector<C> a{C(1,0), C(0,0), C(0,0), C(2,0)};
  std::vector<C> w(2), v(4);
  ASSERT_EQ(cytnx::kernel::eig_c128(a.data(), 2, w.data(), v.data(), true), ErrorCode::Ok);
  // eigenvalues 1 and 2 (order may vary)
  double s0 = std::abs(w[0]), s1 = std::abs(w[1]);
  EXPECT_NEAR(std::min(s0, s1), 1.0, 1e-9);
  EXPECT_NEAR(std::max(s0, s1), 2.0, 1e-9);
}

TEST(KernelDenseLapack, LstsqF64) {
  // min ||Ax-b|| for A=[[1,1],[1,2],[1,3]], b=[6,6,8] approx x=[4,1] for least squares of line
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
