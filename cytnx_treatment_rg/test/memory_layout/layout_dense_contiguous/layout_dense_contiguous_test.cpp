#include <cstdint>
#include <gtest/gtest.h>
#include "impl/memory_layout/layout_dense_contiguous/layout_dense_contiguous.hpp"

TEST(layout_dense_contiguous, ByteCountAndFold) {
  cytnx::ssot::RankNLayout layout{};
  layout.rank = 2;
  layout.dims[0] = 2;
  layout.dims[1] = 3;
  layout.contiguous = true;
  EXPECT_EQ(cytnx::memory::dtype_nbytes(cytnx::ssot::Dtype::Float64), 8u);
  std::uint64_t bytes = 0;
  EXPECT_EQ(cytnx::memory::dense_byte_count(layout, cytnx::ssot::Dtype::Float64, &bytes), cytnx::ssot::ErrorCode::Ok);
  EXPECT_EQ(bytes, 48u);
  std::uint64_t m = 0;
  std::uint64_t n = 0;
  EXPECT_EQ(cytnx::memory::fold_matrix_extents(layout, 1, &m, &n), cytnx::ssot::ErrorCode::Ok);
  EXPECT_EQ(m, 2u);
  EXPECT_EQ(n, 3u);
}
