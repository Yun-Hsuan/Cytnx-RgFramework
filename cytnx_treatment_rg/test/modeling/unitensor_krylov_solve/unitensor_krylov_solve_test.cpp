#include <gtest/gtest.h>
#include <cmath>
#include <cstdint>
#include <memory>
#include <vector>
#include "impl/modeling/linop_matvec_apply/linop_matvec_apply.hpp"
#include "impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.hpp"

using cytnx::modeling::KrylovHop;
using cytnx::modeling::LanczosGndResult;
using cytnx::modeling::LinOpMatvecResult;
using cytnx::modeling::arnoldi_exchange_f64;
using cytnx::modeling::lanczos_exp_f64;
using cytnx::modeling::lanczos_gnd_f64;
using cytnx::modeling::matvec_dense_f64;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;

namespace {

struct DenseHopCtx {
  RankNLayout layout;
  const double* a;
  std::uint64_t a_nbytes;
};

LinOpMatvecResult DenseHopMatvec(const void* ctx, const void* x,
                                 std::uint64_t x_nbytes) {
  const auto* c = static_cast<const DenseHopCtx*>(ctx);
  return matvec_dense_f64(c->layout, c->a, c->a_nbytes, x, x_nbytes);
}

}  // namespace

// Not LanczosUt.K1Test. Ground step is dstev. Literal E0 ~= 2 is this diagonal hop.
TEST(UnitensorKrylovSolve, CasePortK1LanczosGnd) {
  const std::vector<double> a{2.0, 0.0, 0.0, 3.0};
  DenseHopCtx ctx{cytnx::ssot::contiguous_rank2(2, 2), a.data(), a.size() * sizeof(double)};
  KrylovHop hop{2, Dtype::Float64, &DenseHopMatvec, &ctx};

  // Mixed start (not pure ground eigenvector)
  const std::vector<double> tin{1.0, 1.0};
  LanczosGndResult r =
      lanczos_gnd_f64(hop, tin.data(), tin.size() * sizeof(double), 1e-10, 32,
                      true);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_NEAR(r.E0, 2.0, 1e-8);

  ASSERT_NE(r.psi.buffer.data, nullptr);
  auto* psi = static_cast<const double*>(r.psi.buffer.data);
  const double nrm =
      std::sqrt(psi[0] * psi[0] + psi[1] * psi[1]);
  EXPECT_NEAR(nrm, 1.0, 1e-8);

  // Rayleigh quotient psi^T A psi
  LinOpMatvecResult mv =
      matvec_dense_f64(ctx.layout, a.data(), a.size() * sizeof(double), psi,
                       2 * sizeof(double));
  ASSERT_EQ(mv.code, ErrorCode::Ok);
  auto* ap = static_cast<const double*>(mv.y.buffer.data);
  const double ray = psi[0] * ap[0] + psi[1] * ap[1];
  EXPECT_NEAR(ray, r.E0, 1e-7);
}

// Not LanczosUt.K1Test. Same diagonal hop. which= and Lanczos_ER stay gaps.
TEST(UnitensorKrylovSolve, CasePortK1bTinIsGroundEvec) {
  const std::vector<double> a{2.0, 0.0, 0.0, 3.0};
  DenseHopCtx ctx{cytnx::ssot::contiguous_rank2(2, 2), a.data(), a.size() * sizeof(double)};
  KrylovHop hop{2, Dtype::Float64, &DenseHopMatvec, &ctx};

  const std::vector<double> tin{1.0, 0.0};
  LanczosGndResult r =
      lanczos_gnd_f64(hop, tin.data(), tin.size() * sizeof(double), 1e-10, 32,
                      false);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  EXPECT_NEAR(r.E0, 2.0, 1e-8);
}

// LanczosExpUt.OneDimensionalKrylovSpace inputs. Solver is local Jacobi, not linalg::ExpM.
LinOpMatvecResult Scale3Matvec(const void* /*ctx*/, const void* x,
                               std::uint64_t /*x_nbytes*/) {
  const double* xd = static_cast<const double*>(x);
  auto buf = std::make_shared<std::vector<double>>(1, 3.0 * xd[0]);
  LinOpMatvecResult r;
  r.code = ErrorCode::Ok;
  r.y.dtype = Dtype::Float64;
  r.y.layout = cytnx::ssot::contiguous_rank2(1, 1);
  r.y.buffer = {0, buf->data(), sizeof(double)};
  r.keep_alive = buf;
  return r;
}

TEST(UnitensorKrylovSolve, CasePortE1OneDimScale) {
  KrylovHop hop{1, Dtype::Float64, &Scale3Matvec, nullptr};
  const double tin = 2.0;
  const double tau = 0.2;
  const auto result =
      lanczos_exp_f64(hop, &tin, sizeof(double), tau, 1.0e-12);
  ASSERT_EQ(result.code, ErrorCode::Ok);
  ASSERT_NE(result.y.buffer.data, nullptr);
  const double y = *static_cast<const double*>(result.y.buffer.data);
  const double ans = 2.0 * std::exp(3.0 * 0.2);
  EXPECT_LE(std::fabs(y - ans), 1.0e-12);
}

// LanczosExpUt.FullKrylovSpaceDoesNotWarnAtDimensionLimit inputs. No stderr capture. Jacobi, not ExpM.
LinOpMatvecResult Swap2Matvec(const void* /*ctx*/, const void* x,
                              std::uint64_t /*x_nbytes*/) {
  const double* xd = static_cast<const double*>(x);
  auto buf = std::make_shared<std::vector<double>>(2);
  (*buf)[0] = xd[1];
  (*buf)[1] = xd[0];
  LinOpMatvecResult r;
  r.code = ErrorCode::Ok;
  r.y.dtype = Dtype::Float64;
  r.y.layout = cytnx::ssot::contiguous_rank2(2, 1);
  r.y.buffer = {0, buf->data(), 2 * sizeof(double)};
  r.keep_alive = buf;
  return r;
}

TEST(UnitensorKrylovSolve, CasePortE2TwoDimMix) {
  KrylovHop hop{2, Dtype::Float64, &Swap2Matvec, nullptr};
  const double tin[2] = {1.0, 0.0};
  const auto result =
      lanczos_exp_f64(hop, tin, sizeof(tin), 1.0, 1.0e-12, 2);
  ASSERT_EQ(result.code, ErrorCode::Ok);
  ASSERT_NE(result.y.buffer.data, nullptr);
  const double* y = static_cast<const double*>(result.y.buffer.data);
  const double ans0 = std::cosh(1.0);
  const double ans1 = std::sinh(1.0);
  const double err =
      std::sqrt((y[0] - ans0) * (y[0] - ans0) + (y[1] - ans1) * (y[1] - ans1));
  EXPECT_LE(err, 1.0e-12);
}

// LanczosExpUt.SmallResidualIsNotBreakdown inputs. Jacobi, not linalg::ExpM.
LinOpMatvecResult Couple3Matvec(const void* /*ctx*/, const void* x,
                                std::uint64_t /*x_nbytes*/) {
  const double* xd = static_cast<const double*>(x);
  constexpr double coupling = 5.0e-7;
  auto buf = std::make_shared<std::vector<double>>(3, 0.0);
  (*buf)[0] = coupling * xd[1];
  (*buf)[1] = coupling * xd[0];
  (*buf)[2] = 0.0;
  LinOpMatvecResult r;
  r.code = ErrorCode::Ok;
  r.y.dtype = Dtype::Float64;
  r.y.layout = cytnx::ssot::contiguous_rank2(3, 1);
  r.y.buffer = {0, buf->data(), 3 * sizeof(double)};
  r.keep_alive = buf;
  return r;
}

TEST(UnitensorKrylovSolve, CasePortE3SmallResidual) {
  KrylovHop hop{3, Dtype::Float64, &Couple3Matvec, nullptr};
  const double tin[3] = {1.0, 0.0, 0.0};
  const auto result =
      lanczos_exp_f64(hop, tin, sizeof(tin), 1.0, 1.0e-10, 3);
  ASSERT_EQ(result.code, ErrorCode::Ok);
  ASSERT_NE(result.y.buffer.data, nullptr);
  const double* y = static_cast<const double*>(result.y.buffer.data);
  const double ans0 = std::cosh(5.0e-7);
  const double ans1 = std::sinh(5.0e-7);
  const double d0 = y[0] - ans0;
  const double d1 = y[1] - ans1;
  const double d2 = y[2] - 0.0;
  const double err = std::sqrt(d0 * d0 + d1 * d1 + d2 * d2);
  EXPECT_LE(err, 1.0e-10);
}

// Not an Arnoldi oracle and not a layout oracle. diag(2, 3) times {1, 0}.
TEST(UnitensorKrylovSolve, ExchangeDiagSmoke) {
  const std::vector<double> a{2.0, 0.0, 0.0, 3.0};
  DenseHopCtx ctx{cytnx::ssot::contiguous_rank2(2, 2), a.data(), a.size() * sizeof(double)};
  KrylovHop hop{2, Dtype::Float64, &DenseHopMatvec, &ctx};
  const double x[2] = {1.0, 0.0};
  double v_out[2] = {0.0, 0.0};
  const auto code = arnoldi_exchange_f64(hop, x, sizeof(x), v_out);
  EXPECT_EQ(code, ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(v_out[0], 2.0);
  EXPECT_DOUBLE_EQ(v_out[1], 0.0);
}
