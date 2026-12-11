#include <gtest/gtest.h>
#include <vector>
#include "impl/modeling/array_det_operate/array_det_operate.hpp"

using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;
using cytnx::ssot::OpRequestSpec;

// Layout-blind smoke. det(A^T) = det(A). CPU Det_test.cpp does not publish -2.
TEST(ArrayDetOperate, TwoByTwo) {
  std::vector<double> a{1.0, 2.0, 3.0, 4.0};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.layout_a = cytnx::ssot::contiguous_rank2(2, 2);
  req.a = a.data();
  auto r = cytnx::modeling::det_owned(req);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  ASSERT_EQ(r.view.layout.dims[0], 1u);
  ASSERT_EQ(r.view.layout.dims[1], 1u);
  auto* d = static_cast<double*>(r.view.buffer.data);
  EXPECT_DOUBLE_EQ(*d, -2.0);
}
