#include <gtest/gtest.h>
#include <cstdint>
#include <vector>
#include "impl/modeling/linop_matvec_apply/linop_matvec_apply.hpp"

using cytnx::modeling::LinOpMatvecResult;
using cytnx::modeling::matvec_dense_f64;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;

// Not a baseline matvec. diag(2, 3) does not prove gemv("T", Nr, Ml).
TEST(LinopMatvecApply, DiagMatvecSmoke) {
  // A = {{2,0},{0,3}} row-major
  const std::vector<double> a{2.0, 0.0, 0.0, 3.0};
  const RankNLayout la = cytnx::ssot::contiguous_rank2(2, 2);

  {
    const std::vector<double> x{1.0, 0.0};
    LinOpMatvecResult r =
        matvec_dense_f64(la, a.data(), a.size() * sizeof(double), x.data(),
                         x.size() * sizeof(double));
    ASSERT_EQ(r.code, ErrorCode::Ok);
    ASSERT_EQ(r.y.dtype, Dtype::Float64);
    ASSERT_EQ(r.y.layout.dims[0], 2u);
    ASSERT_EQ(r.y.layout.dims[1], 1u);
    auto* y = static_cast<double*>(r.y.buffer.data);
    ASSERT_NE(y, nullptr);
    EXPECT_DOUBLE_EQ(y[0], 2.0);
    EXPECT_DOUBLE_EQ(y[1], 0.0);
  }
  {
    const std::vector<double> x{0.0, 1.0};
    LinOpMatvecResult r =
        matvec_dense_f64(la, a.data(), a.size() * sizeof(double), x.data(),
                         x.size() * sizeof(double));
    ASSERT_EQ(r.code, ErrorCode::Ok);
    auto* y = static_cast<double*>(r.y.buffer.data);
    ASSERT_NE(y, nullptr);
    EXPECT_DOUBLE_EQ(y[0], 0.0);
    EXPECT_DOUBLE_EQ(y[1], 3.0);
  }
}
