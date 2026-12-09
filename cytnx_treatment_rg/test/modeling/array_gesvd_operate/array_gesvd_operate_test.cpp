#include <gtest/gtest.h>
#include <vector>
#include "impl/modeling/array_gesvd_operate/array_gesvd_operate.hpp"
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::LayoutDesc;
using cytnx::ssot::OpRequestSpec;
TEST(ArrayGesvdOperate, ReconstructF64) {
  std::vector<double> a{1,2,3,4,5,6};
  OpRequestSpec req{}; req.dtype_a=Dtype::Float64; req.layout_a=LayoutDesc{2,3,true}; req.a=a.data();
  auto r = cytnx::modeling::gesvd_owned(req, true);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* u=static_cast<double*>(r.u.buffer.data);
  auto* s=static_cast<double*>(r.s.buffer.data);
  auto* vt=static_cast<double*>(r.vt.buffer.data);
  EXPECT_GE(s[0], s[1]);
  for(int i=0;i<2;++i) for(int j=0;j<3;++j){ double acc=0; for(int k=0;k<2;++k) acc+=u[i*2+k]*s[k]*vt[k*3+j]; EXPECT_NEAR(acc,a[i*3+j],1e-8);} }
