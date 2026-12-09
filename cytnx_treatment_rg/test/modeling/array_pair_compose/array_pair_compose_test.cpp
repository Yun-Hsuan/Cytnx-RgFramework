#include <gtest/gtest.h>
#include <vector>
#include "impl/modeling/array_pair_compose/array_pair_compose.hpp"

using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::LayoutDesc;
using cytnx::ssot::OpRequestSpec;

TEST(ArrayPairCompose, MatchesMatmul) {
  std::vector<double> a{1.0, 2.0, 3.0, 4.0};
  std::vector<double> b{5.0, 6.0, 7.0, 8.0};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.dtype_b = Dtype::Float64;
  req.layout_a = LayoutDesc{2, 2, true};
  req.layout_b = LayoutDesc{2, 2, true};
  req.a = a.data();
  req.b = b.data();
  auto r = cytnx::modeling::pair_compose(req);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* c = static_cast<double*>(r.view.buffer.data);
  EXPECT_DOUBLE_EQ(c[0], 19.0);
  EXPECT_DOUBLE_EQ(c[3], 50.0);
}
