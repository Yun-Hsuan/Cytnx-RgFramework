#include <gtest/gtest.h>
#include <complex>
#include <cstdint>
#include "impl/presentation/facade_public_surface/facade_unitensor_convert/facade_unitensor_convert.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"

// A device other than CPU stays a named gap. to and to_ return self on CPU.

using cytnx::UniTensor;
using cytnx::ssot::Dtype;

TEST(FacadeUniTensorConvert, AstypeSameAndCast) {
  UniTensor a;
  a.init({2}, Dtype::Int64);
  static_cast<std::int64_t*>(a.storage())[0] = 3;
  static_cast<std::int64_t*>(a.storage())[1] = 4;
  UniTensor same = a.astype(Dtype::Int64);
  EXPECT_TRUE(a.same_data(same));
  UniTensor f = a.astype(Dtype::Float64);
  EXPECT_EQ(f.dtype(), Dtype::Float64);
  EXPECT_DOUBLE_EQ(f.at<double>({0}), 3.0);
  EXPECT_FALSE(a.same_data(f));
}

TEST(FacadeUniTensorConvert, SameDeviceReturnsSelf) {
  UniTensor a;
  a.init({1}, Dtype::Float64);
  UniTensor b = a.to(cytnx::k_device_cpu);
  EXPECT_TRUE(a.same_data(b));
  a.to_(cytnx::k_device_cpu);
  EXPECT_EQ(a.device(), cytnx::k_device_cpu);
}

TEST(FacadeUniTensorConvert, DenseConversionRoundTrip) {
  UniTensor src;
  src.init({2}, Dtype::Float64);
  static_cast<double*>(src.storage())[0] = 1.5;
  static_cast<double*>(src.storage())[1] = 2.5;
  UniTensor dst;
  dst.init({2}, Dtype::Float64);
  dst.convert_from_(src);
  EXPECT_DOUBLE_EQ(dst.at<double>({0}), 1.5);
  EXPECT_DOUBLE_EQ(dst.at<double>({1}), 2.5);
  const void* dst_before = dst.storage();
  dst.convert_from_(src);
  EXPECT_EQ(dst.storage(), dst_before);
  EXPECT_DOUBLE_EQ(dst.at<double>({0}), 1.5);
  UniTensor bad;
  bad.init({3}, Dtype::Float64);
  EXPECT_THROW(bad.convert_from_(src), cytnx::error);
}

TEST(FacadeUniTensorConvert, RealImagOfComplex128) {
  UniTensor a;
  a.init({2}, Dtype::Complex128);
  auto* p = static_cast<std::complex<double>*>(a.storage());
  p[0] = {1.5, -2.0};
  p[1] = {3.0, 4.5};
  UniTensor r = a.real();
  UniTensor i = a.imag();
  EXPECT_EQ(r.dtype(), Dtype::Float64);
  EXPECT_DOUBLE_EQ(r.at<double>({0}), 1.5);
  EXPECT_DOUBLE_EQ(i.at<double>({1}), 4.5);
}
