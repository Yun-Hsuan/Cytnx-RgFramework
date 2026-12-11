#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_unitensor_contract/facade_unitensor_contract.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_block/facade_unitensor_block.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_label/facade_unitensor_label.hpp"

using cytnx::Bond;
using cytnx::Symmetry;
using cytnx::UniTensor;
using cytnx::error;
using cytnx::ssot::BondDir;
using cytnx::ssot::Dtype;

TEST(FacadeUniTensorContract, CasePortC1Products) {
  UniTensor a;
  a.init({2, 2, 2}, Dtype::Float64);
  auto* ap = static_cast<double*>(a.storage());
  for (int i = 0; i < 8; ++i) ap[i] = static_cast<double>(i);
  a.set_labels({"a", "b", "c"});
  UniTensor b;
  b.init({2, 2}, Dtype::Float64);
  b.fill(1.0);
  b.set_labels({"c", "d"});
  UniTensor c;
  c.init({2, 2}, Dtype::Float64);
  c.fill(0.0);
  static_cast<double*>(c.storage())[0] = 1.0;
  static_cast<double*>(c.storage())[3] = 1.0;
  c.set_labels({"d", "e"});
  UniTensor ab = a.contract(b);
  UniTensor abc = ab.contract(c);
  const double ans[8] = {1, 1, 5, 5, 9, 9, 13, 13};
  const auto* got = static_cast<const double*>(abc.storage());
  for (int i = 0; i < 8; ++i) EXPECT_NEAR(got[i], ans[i], 1e-12);
}

TEST(FacadeUniTensorContract, CasePortC2ScalarTen) {
  UniTensor two;
  two.init({}, Dtype::Float64);
  static_cast<double*>(two.storage())[0] = 2.0;
  UniTensor five;
  five.init({}, Dtype::Float64);
  static_cast<double*>(five.storage())[0] = 5.0;
  UniTensor product = two.contract(five);
  EXPECT_DOUBLE_EQ(product.item(), 10.0);

  UniTensor vec;
  vec.init({3}, Dtype::Float64);
  static_cast<double*>(vec.storage())[0] = 0.0;
  static_cast<double*>(vec.storage())[1] = 1.0;
  static_cast<double*>(vec.storage())[2] = 2.0;
  UniTensor scaled = two.contract(vec);
  EXPECT_DOUBLE_EQ(scaled.at<double>({0}), 0.0);
  EXPECT_DOUBLE_EQ(scaled.at<double>({1}), 2.0);
  EXPECT_DOUBLE_EQ(scaled.at<double>({2}), 4.0);
}

TEST(FacadeUniTensorContract, BlockOracle161) {
  Bond b0(12, BondDir::Regular, {Symmetry::u1()}, {{-1, 1, 1, -1, 2}, {3, 2, 1, 1, 5}});
  Bond b1(12, BondDir::Regular, {Symmetry::u1()}, {{-1, 1, 1, -1, 2}, {3, 2, 1, 1, 5}});
  UniTensor left;
  left.init({b0, b1}, {"a", "b"}, 1, Dtype::Float64, cytnx::k_device_cpu, true, "");
  UniTensor right;
  right.init({b0, b1}, {"b", "a"}, 1, Dtype::Float64, cytnx::k_device_cpu, true, "");
  for (std::uint64_t i = 0; i < left.n_blocks(); ++i) {
    UniTensor sector = left.get_block(i);
    sector.fill(static_cast<double>(i + 1));
    left.put_block(sector, i);
    right.put_block(sector, i);
  }
  UniTensor out = left.contract(right);
  EXPECT_DOUBLE_EQ(out.item(), 161.0);
}

TEST(FacadeUniTensorContract, FermionOracle32) {
  Bond f0(2, BondDir::Ket, {Symmetry::fermion_parity()}, {{0, 1}});
  Bond f1(2, BondDir::Ket, {Symmetry::fermion_parity()}, {{0, 1}});
  Bond f2(4, BondDir::Bra, {Symmetry::fermion_parity()}, {{0, 1, 0, 1}});
  UniTensor left;
  left.init({f0, f1, f2}, {"a", "b", "c"}, 2, Dtype::Float64, cytnx::k_device_cpu, false, "");
  const double vals[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  const std::uint64_t loc[8][3] = {{0, 0, 0}, {0, 0, 1}, {0, 1, 2}, {0, 1, 3},
                                   {1, 0, 2}, {1, 0, 3}, {1, 1, 0}, {1, 1, 1}};
  auto* lp = static_cast<double*>(left.storage());
  for (int t = 0; t < 8; ++t) lp[left.storage_index({loc[t][0], loc[t][1], loc[t][2]})] = vals[t];

  UniTensor right;
  right.init({Bond(4, BondDir::Ket, {Symmetry::fermion_parity()}, {{0, 1, 0, 1}}),
              Bond(2, BondDir::Bra, {Symmetry::fermion_parity()}, {{0, 1}}),
              Bond(2, BondDir::Bra, {Symmetry::fermion_parity()}, {{0, 1}})},
             {"c", "b", "a"}, 1, Dtype::Float64, cytnx::k_device_cpu, false, "");
  auto* rp = static_cast<double*>(right.storage());
  for (int t = 0; t < 8; ++t) {
    rp[right.storage_index({loc[t][2], loc[t][1], loc[t][0]})] = vals[t];
  }
  UniTensor out = left.contract(right);
  EXPECT_DOUBLE_EQ(out.item(), 32.0);
}

TEST(FacadeUniTensorContract, KindMismatchFaults) {
  UniTensor dense;
  dense.init({2, 2}, Dtype::Float64);
  Bond b0(12, BondDir::Regular, {Symmetry::u1()}, {{-1, 1, 1, -1, 2}, {3, 2, 1, 1, 5}});
  Bond b1(12, BondDir::Regular, {Symmetry::u1()}, {{-1, 1, 1, -1, 2}, {3, 2, 1, 1, 5}});
  UniTensor block;
  block.init({b0, b1}, {"a", "b"}, 1, Dtype::Float64, cytnx::k_device_cpu, true, "");
  EXPECT_THROW(dense.contract(block), error);
}
