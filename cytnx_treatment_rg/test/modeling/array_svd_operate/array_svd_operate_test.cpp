#include <gtest/gtest.h>
#include <vector>
#include "impl/modeling/array_svd_operate/array_svd_operate.hpp"
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::LayoutDesc;
using cytnx::ssot::OpRequestSpec;
TEST(ArraySvdOperate, GesddDiag) {
  std::vector<double> a{2,0,0,1};
  OpRequestSpec req{}; req.dtype_a=Dtype::Float64; req.layout_a=LayoutDesc{2,2,true}; req.a=a.data();
  auto r = cytnx::modeling::svd_owned(req, true);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* s=static_cast<double*>(r.s.buffer.data);
  EXPECT_NEAR(s[0], 2.0, 1e-9);
  EXPECT_NEAR(s[1], 1.0, 1e-9);
}
TEST(ArraySvdOperate, TruncateDrops) {
  std::vector<double> a{2,0,0,1e-12};
  OpRequestSpec req{}; req.dtype_a=Dtype::Float64; req.layout_a=LayoutDesc{2,2,true}; req.a=a.data();
  auto r = cytnx::modeling::svd_truncate_owned(req, 1e-6);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* s=static_cast<double*>(r.s.buffer.data);
  EXPECT_NEAR(s[0], 2.0, 1e-9);
  EXPECT_NEAR(s[1], 0.0, 1e-15);
}
