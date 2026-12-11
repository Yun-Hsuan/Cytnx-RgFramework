#include <gtest/gtest.h>
#include <vector>
#include "impl/modeling/array_sv_truncate/array_sv_truncate.hpp"

using cytnx::modeling::sv_keep_chi;
using cytnx::modeling::sv_truncate;
using cytnx::ssot::ErrorCode;

// Gap: SvdTruncate.DenseExpSvalsTest calls CheckResult(dense_nondiag_exp_Svals_F64, keepdim 5).
// File tests/test_data_base/linalg/Svd_truncate/dense_nondiag_exp_Svals_F64.cytnx.
// No .cytnx reader in this repo. C128 twin and U1ExpSvalsMinblockdimTest stay gaps.
// The checks below are not that oracle.
TEST(ArraySvTruncate, DropsSmall) {
  std::vector<double> s{1.0, 0.5, 1e-12, 0.2};
  std::uint64_t kept = 0;
  ASSERT_EQ(sv_truncate(s.data(), s.size(), 1e-6, &kept), ErrorCode::Ok);
  EXPECT_EQ(kept, 3u);
  EXPECT_DOUBLE_EQ(s[2], 0.0);
}

// Gap: same .cytnx files. {5, 3, 1, 0.1} is not that oracle.
TEST(ArraySvTruncate, KeepChiSelf) {
  std::vector<double> s{5.0, 3.0, 1.0, 0.1};
  std::uint64_t kept = 0;
  ASSERT_EQ(sv_keep_chi(s.data(), s.size(), 2, &kept), ErrorCode::Ok);
  EXPECT_EQ(kept, 2u);
  EXPECT_DOUBLE_EQ(s[0], 5.0);
  EXPECT_DOUBLE_EQ(s[1], 3.0);
  EXPECT_DOUBLE_EQ(s[2], 0.0);
  EXPECT_DOUBLE_EQ(s[3], 0.0);
}
