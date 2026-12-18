#include <complex>
#include <cstdint>
#include <variant>
#include <vector>
#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_storage_bytes/facade_storage_bytes.hpp"

using cytnx::Storage;
using cytnx::UniTensor;
using cytnx::error;
using cytnx::share_unitensor_bytes;
using cytnx::ssot::Dtype;

TEST(facade_storage_bytes, ConstructionSharingCloneAppendResize) {
  Storage empty;
  EXPECT_EQ(empty.size(), 0u);

  Storage a(3, Dtype::Float64);
  EXPECT_EQ(a.size(), 3u);
  EXPECT_EQ(a.dtype(), Dtype::Float64);
  EXPECT_EQ(a.dtype_str(), "Float64");
  EXPECT_EQ(a.device_str(), "CPU");
  a(0) = 1.0;
  a(1) = 2.0;
  a(2) = 3.0;
  EXPECT_DOUBLE_EQ(static_cast<double>(a(0)), 1.0);
  EXPECT_DOUBLE_EQ(a.at<double>(1), 2.0);
  EXPECT_DOUBLE_EQ(a.get_item(2), 3.0);

  Storage b = a;
  b(0) = 9.0;
  EXPECT_DOUBLE_EQ(a.at<double>(0), 9.0);
  EXPECT_EQ(b.data(), a.data());

  Storage c = a.clone();
  c(1) = 4.0;
  EXPECT_DOUBLE_EQ(a.at<double>(1), 2.0);
  EXPECT_NE(c.data(), a.data());

  a.append(5.0);
  EXPECT_EQ(a.size(), 4u);
  EXPECT_DOUBLE_EQ(a.at<double>(3), 5.0);
  EXPECT_THROW(a.append(cytnx::Scalar(1.0, 2.0)), error);

  a.resize(6);
  EXPECT_EQ(a.size(), 6u);
  EXPECT_DOUBLE_EQ(a.at<double>(0), 9.0);
  EXPECT_DOUBLE_EQ(a.at<double>(4), 0.0);
  EXPECT_DOUBLE_EQ(a.at<double>(5), 0.0);
  a.resize(2);
  EXPECT_EQ(a.size(), 2u);
  EXPECT_DOUBLE_EQ(a.at<double>(0), 9.0);

  a.fill(7.0);
  EXPECT_DOUBLE_EQ(a.at<double>(0), 7.0);
  a.set_zeros();
  EXPECT_DOUBLE_EQ(a.at<double>(0), 0.0);
  a.set_item(1, 8.0);
  EXPECT_DOUBLE_EQ(a.get_item(1), 8.0);
  a.print_info();
  a.print();
}

TEST(facade_storage_bytes, AstypeRealImagEqualityAndVariant) {
  std::vector<std::complex<double>> values = {
      std::complex<double>(1, 2), std::complex<double>(3, 4), std::complex<double>(5, 6)};
  Storage sd = Storage::from_vector(values);
  EXPECT_EQ(sd.dtype(), Dtype::Complex128);
  EXPECT_EQ(sd.dtype_str(), "Complex128");

  Storage real_sd = sd.real();
  EXPECT_EQ(real_sd.at<double>(0), double(1));
  EXPECT_EQ(real_sd.at<double>(1), double(3));
  EXPECT_EQ(real_sd.at<double>(2), double(5));

  Storage imag_sd = sd.imag();
  EXPECT_EQ(imag_sd.at<double>(0), double(2));
  EXPECT_EQ(imag_sd.at<double>(1), double(4));
  EXPECT_EQ(imag_sd.at<double>(2), double(6));

  Storage same = sd.astype(Dtype::Complex128);
  EXPECT_EQ(same.data(), sd.data());
  Storage as_c64 = sd.astype(Dtype::Complex64);
  EXPECT_EQ(as_c64.dtype(), Dtype::Complex64);
  EXPECT_THROW(sd.astype(Dtype::Float64), error);
  EXPECT_THROW(real_sd.real(), error);

  Storage other = sd.clone();
  EXPECT_TRUE(sd == other);
  other.set_item(0, cytnx::Scalar(9.0, 9.0));
  EXPECT_TRUE(sd != other);

  auto variant = sd.as_storage_variant();
  EXPECT_TRUE(std::holds_alternative<std::complex<double>*>(variant));
  Storage vacant;
  EXPECT_THROW(vacant.as_storage_variant(), error);

  Storage cpu = sd.to(cytnx::k_device_cpu);
  EXPECT_EQ(cpu.data(), sd.data());
  EXPECT_THROW(sd.to(0), error);
  EXPECT_THROW(sd.to_(0), error);
}

TEST(facade_storage_bytes, NewDtypesRoundTripAndSharedView) {
  std::vector<std::uint16_t> u16 = {11, 22, 33};
  Storage s16 = Storage::from_vector(u16);
  EXPECT_EQ(s16.dtype(), Dtype::Uint16);
  EXPECT_EQ(s16.dtype_str(), "Uint16");
  EXPECT_EQ(s16.at<std::uint16_t>(0), 11);
  EXPECT_EQ(s16.at<std::uint16_t>(2), 33);
  auto back = s16.vector<std::uint16_t>();
  ASSERT_EQ(back.size(), 3u);
  EXPECT_EQ(back[1], 22);

  std::vector<std::uint64_t> u64 = {100, 200};
  Storage s64 = Storage::from_vector(u64);
  EXPECT_EQ(s64.dtype(), Dtype::Uint64);
  EXPECT_EQ(s64.dtype_str(), "Uint64");
  EXPECT_EQ(s64.at<std::uint64_t>(0), 100u);
  EXPECT_EQ(s64.at<std::uint64_t>(1), 200u);

  Storage s32(2, Dtype::Uint32);
  s32.at<std::uint32_t>(0) = 7;
  EXPECT_EQ(s32.dtype_str(), "Uint32");
  Storage si(2, Dtype::Int16);
  si.at<std::int16_t>(1) = -4;
  EXPECT_EQ(si.dtype_str(), "Int16");
  EXPECT_EQ(si.at<std::int16_t>(1), -4);

  UniTensor tensor;
  tensor.init({2, 2}, Dtype::Float64);
  static_cast<double*>(tensor.storage())[0] = 1.5;
  Storage view = share_unitensor_bytes(tensor);
  EXPECT_EQ(view.data(), tensor.storage());
  EXPECT_EQ(view.size(), 4u);
  EXPECT_DOUBLE_EQ(view.at<double>(0), 1.5);
  view.at<double>(0) = 3.5;
  EXPECT_DOUBLE_EQ(static_cast<double*>(tensor.storage())[0], 3.5);

  UniTensor wide;
  wide.init({2}, Dtype::Uint64);
  EXPECT_EQ(wide.dtype(), Dtype::Uint64);
  EXPECT_EQ(wide.dtype_str(), "Uint64");

  EXPECT_THROW(s16.save("x"), error);
  EXPECT_THROW(s16.to_file("x"), error);
  EXPECT_THROW(Storage::load("x"), error);
  EXPECT_THROW(Storage::from_file("x", Dtype::Float64), error);
}

TEST(facade_storage_bytes, StandaloneArenaAllocateAndHeldViewIdentity) {
  Storage owned(4, Dtype::Float64, cytnx::k_device_cpu, true);
  owned.at<double>(0) = 1.25;
  Storage cloned = owned.clone();
  EXPECT_NE(cloned.data(), owned.data());
  cloned.at<double>(0) = 9.0;
  EXPECT_DOUBLE_EQ(owned.at<double>(0), 1.25);

  UniTensor tensor;
  tensor.init({2, 2}, Dtype::Float64);
  static_cast<double*>(tensor.storage())[1] = 4.5;
  Storage held = share_unitensor_bytes(tensor);
  EXPECT_EQ(held.data(), tensor.storage());
  held.at<double>(1) = 8.5;
  EXPECT_DOUBLE_EQ(static_cast<double*>(tensor.storage())[1], 8.5);
}
