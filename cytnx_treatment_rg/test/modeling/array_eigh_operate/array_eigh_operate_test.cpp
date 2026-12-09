#include <gtest/gtest.h>
#include <vector>
#include "impl/modeling/array_eigh_operate/array_eigh_operate.hpp"
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::LayoutDesc;
using cytnx::ssot::OpRequestSpec;
TEST(ArrayEighOperate, DiagF64) {
  std::vector<double> a{2,0,0,3};
  OpRequestSpec req{}; req.dtype_a=Dtype::Float64; req.layout_a=LayoutDesc{2,2,true}; req.a=a.data();
  auto r = cytnx::modeling::eigh_owned(req, true);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* w=static_cast<double*>(r.w.buffer.data);
  EXPECT_NEAR(w[0], 2.0, 1e-10);
  EXPECT_NEAR(w[1], 3.0, 1e-10);
}
