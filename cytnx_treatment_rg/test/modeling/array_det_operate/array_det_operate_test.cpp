#include <gtest/gtest.h>
#include <vector>
#include "impl/modeling/array_det_operate/array_det_operate.hpp"

using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::LayoutDesc;
using cytnx::ssot::OpRequestSpec;

TEST(ArrayDetOperate, TwoByTwo) {
  // [[1,2],[3,4]] det = -2
  std::vector<double> a{1.0, 2.0, 3.0, 4.0};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.layout_a = LayoutDesc{2, 2, true};
  req.a = a.data();
  auto r = cytnx::modeling::det_owned(req);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  ASSERT_EQ(r.view.layout.rows, 1u);
  ASSERT_EQ(r.view.layout.cols, 1u);
  auto* d = static_cast<double*>(r.view.buffer.data);
  EXPECT_DOUBLE_EQ(*d, -2.0);
}
