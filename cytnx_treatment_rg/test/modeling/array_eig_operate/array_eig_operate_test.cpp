#include <gtest/gtest.h>
#include <complex>
#include <vector>
#include "impl/modeling/array_eig_operate/array_eig_operate.hpp"
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::LayoutDesc;
using cytnx::ssot::OpRequestSpec;
TEST(ArrayEigOperate, RealPromote) {
  std::vector<double> a{1,0,0,2};
  OpRequestSpec req{}; req.dtype_a=Dtype::Float64; req.layout_a=LayoutDesc{2,2,true}; req.a=a.data();
  auto r = cytnx::modeling::eig_owned(req, true);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* w=static_cast<std::complex<double>*>(r.w.buffer.data);
  double s0=std::abs(w[0]), s1=std::abs(w[1]);
  EXPECT_NEAR(std::min(s0,s1), 1.0, 1e-9);
  EXPECT_NEAR(std::max(s0,s1), 2.0, 1e-9);
}
