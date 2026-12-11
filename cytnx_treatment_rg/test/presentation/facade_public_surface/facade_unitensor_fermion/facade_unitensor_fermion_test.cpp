#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_unitensor_fermion/facade_unitensor_fermion.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_block/facade_unitensor_block.hpp"

using cytnx::Bond;
using cytnx::Symmetry;
using cytnx::UniTensor;
using cytnx::ssot::BondDir;
using cytnx::ssot::Dtype;

TEST(FacadeUniTensorFermion, TwoBlockSignFixture) {
  Bond a(2, BondDir::Ket, {Symmetry::fermion_parity()}, {{0, 1}});
  Bond b(2, BondDir::Ket, {Symmetry::fermion_parity()}, {{0}});
  UniTensor t;
  t.init({a, b}, {}, 0, Dtype::Float64, cytnx::k_device_cpu, false, "");
  EXPECT_EQ(t.uten_type(), 3);
  EXPECT_EQ(t.n_blocks(), 2u);
  t.fermion_twists_();
  auto flags = t.signflip();
  ASSERT_EQ(flags.size(), 2u);
  EXPECT_FALSE(flags[0]);
  EXPECT_TRUE(flags[1]);
  t.fermion_twists_();
  flags = t.signflip();
  EXPECT_FALSE(flags[0]);
  EXPECT_FALSE(flags[1]);
}

TEST(FacadeUniTensorFermion, BosonicNoOpAndApplySharing) {
  UniTensor dense;
  dense.init({2, 2}, Dtype::Float64);
  dense.fill(1.0);
  const void* before = dense.storage();
  dense.fermion_twists_();
  EXPECT_EQ(dense.storage(), before);
  EXPECT_TRUE(dense.signflip().empty());

  Bond a(2, BondDir::Ket, {Symmetry::fermion_parity()}, {{0, 1}});
  Bond b(2, BondDir::Ket, {Symmetry::fermion_parity()}, {{0}});
  UniTensor t;
  t.init({a, b}, {}, 0, Dtype::Float64, cytnx::k_device_cpu, false, "");
  t.fermion_twists_();
  const void* unflipped = t.get_block_(0).storage();
  UniTensor applied = t.apply();
  EXPECT_EQ(applied.get_block_(0).storage(), unflipped);
  auto flags = applied.signflip();
  ASSERT_EQ(flags.size(), 2u);
  EXPECT_FALSE(flags[0]);
  EXPECT_FALSE(flags[1]);
}
