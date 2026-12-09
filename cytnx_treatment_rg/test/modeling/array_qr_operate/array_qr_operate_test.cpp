#include <gtest/gtest.h>
#include <vector>
#include "impl/modeling/array_qr_operate/array_qr_operate.hpp"
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::LayoutDesc;
using cytnx::ssot::OpRequestSpec;
TEST(ArrayQrOperate, ReconstructF64) {
  std::vector<double> a{1,2,3,4,5,6};
  OpRequestSpec req{}; req.dtype_a=Dtype::Float64; req.layout_a=LayoutDesc{3,2,true}; req.a=a.data();
  auto r = cytnx::modeling::qr_owned(req);
  ASSERT_EQ(r.code, ErrorCode::Ok);
  auto* q=static_cast<double*>(r.q.buffer.data);
  auto* rr=static_cast<double*>(r.r.buffer.data);
  for(int i=0;i<3;++i) for(int j=0;j<2;++j){ double s=0; for(int k=0;k<2;++k) s+=q[i*2+k]*rr[k*2+j]; EXPECT_NEAR(s,a[i*2+j],1e-9);} }
