#include <gtest/gtest.h>
#include <vector>
#include "impl/modeling/array_sv_truncate/array_sv_truncate.hpp"

TEST(ArraySvTruncate, DropsSmall) {
  std::vector<double> s{1.0, 0.5, 1e-12, 0.2};
  std::uint64_t kept = 0;
  ASSERT_EQ(cytnx::modeling::sv_truncate(s.data(), s.size(), 1e-6, &kept),
            cytnx::ssot::ErrorCode::Ok);
  EXPECT_EQ(kept, 3u);
  EXPECT_DOUBLE_EQ(s[2], 0.0);
}
