#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_array_factory/facade_array_factory.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_block/facade_unitensor_block.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"

using cytnx::Bond;
using cytnx::Symmetry;
using cytnx::UniTensor;
using cytnx::error;
using cytnx::ssot::BondDir;
using cytnx::ssot::Dtype;

TEST(FacadeUniTensorBlock, DenseCopyVersusSharedView) {
  UniTensor t;
  t.init({2, 2}, Dtype::Float64);
  t.fill(1.0);
  UniTensor copied = t.get_block();
  EXPECT_NE(t.storage(), copied.storage());
  UniTensor view = t.get_block_();
  EXPECT_EQ(t.storage(), view.storage());
  EXPECT_THROW(t.get_blocks(), error);
}

static UniTensor make_f2(const std::string& l0, const std::string& l1) {
  Bond b0(12, BondDir::Regular, {Symmetry::u1()}, {{-1, 1, 1, -1, 2}, {3, 2, 1, 1, 5}});
  Bond b1(12, BondDir::Regular, {Symmetry::u1()}, {{-1, 1, 1, -1, 2}, {3, 2, 1, 1, 5}});
  UniTensor t;
  t.init({b0, b1}, {l0, l1}, 1, Dtype::Float64, cytnx::k_device_cpu, true, "");
  for (std::uint64_t i = 0; i < t.n_blocks(); ++i) {
    UniTensor sector = t.get_block(i);
    sector.fill(static_cast<double>(i + 1));
    t.put_block(sector, i);
  }
  return t;
}

TEST(FacadeUniTensorBlock, DiagRankOnePutBlock) {
  UniTensor t;
  t.init({Bond(3), Bond(3)}, {"b", "c"}, 1, Dtype::Float64, cytnx::k_device_cpu, true, "");
  t.put_block(cytnx::ones({3}));
  EXPECT_TRUE(t.is_diag());
  EXPECT_DOUBLE_EQ(t.at<double>({0, 0}), 1.0);
  EXPECT_DOUBLE_EQ(t.at<double>({1, 1}), 1.0);
  EXPECT_DOUBLE_EQ(t.at<double>({2, 2}), 1.0);
  EXPECT_THROW(t.put_block(cytnx::ones({2})), error);
}

TEST(FacadeUniTensorBlock, DiagU1SectorRead) {
  UniTensor t = make_f2("a", "b");
  EXPECT_EQ(t.uten_type(), 2);
  EXPECT_EQ(t.n_blocks(), 5u);
  UniTensor s0 = t.get_block(0);
  UniTensor view = t.get_block_(0);
  EXPECT_NE(s0.storage(), view.storage());
  EXPECT_DOUBLE_EQ(s0.at<double>({0}), 1.0);
  EXPECT_EQ(view.storage(), t.get_block_(0).storage());
}
