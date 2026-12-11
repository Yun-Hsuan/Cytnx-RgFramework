#include <gtest/gtest.h>
#include <vector>
#include "impl/modeling/array_lstsq_operate/array_lstsq_operate.hpp"
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;
using cytnx::ssot::OpRequestSpec;
// Self-oracle. gelsd stays ROW_MAJOR. LstsqComplexfloatDouble checks dtype only.
// {14/3, 1} does not clear the site.
TEST(ArrayLstsqOperate, OverdeterminedSelf) {
  std::vector<double> a{1,1,1,2,1,3};
  std::vector<double> b{6,6,8};
  OpRequestSpec req{}; req.dtype_a=Dtype::Float64; req.dtype_b=Dtype::Float64;
  req.layout_a=cytnx::ssot::contiguous_rank2(3, 2); req.layout_b=cytnx::ssot::contiguous_rank2(3, 1);
  req.a=a.data(); req.b=b.data();
  auto r = cytnx::modeling::lstsq_owned(req);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* x=static_cast<double*>(r.x.buffer.data);
  EXPECT_NEAR(x[0], 14.0/3.0, 1e-8);
  EXPECT_NEAR(x[1], 1.0, 1e-8);
}
