#include <algorithm>
#include <string>
#include <vector>
#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_gncon_launch/facade_gncon_launch.hpp"

using cytnx::Gncon;
using cytnx::UniTensor;
using cytnx::error;
using cytnx::k_gncon_fermion;
using cytnx::ssot::Dtype;

TEST(facade_gncon_launch, TwoTensorTaskMatchesLabeledContract) {
  UniTensor left;
  left.init({2, 2}, Dtype::Float64);
  left.set_labels({"a", "b"});
  auto* lp = static_cast<double*>(left.storage());
  lp[0] = 1;
  lp[1] = 2;
  lp[2] = 3;
  lp[3] = 4;

  UniTensor right;
  right.init({2, 2}, Dtype::Float64);
  right.set_labels({"b", "c"});
  auto* rp = static_cast<double*>(right.storage());
  rp[0] = 5;
  rp[1] = 6;
  rp[2] = 7;
  rp[3] = 8;

  UniTensor want = left.contract(right);

  Gncon plan;
  plan.from_string({"A:b-B:b"});
  plan.put_uni_tensor("A", left);
  plan.put_uni_tensor("B", right);
  UniTensor got = plan.launch(false, "");
  ASSERT_EQ(got.size(), want.size());
  ASSERT_EQ(got.rank(), want.rank());
  const auto gs = got.shape();
  const auto ws = want.shape();
  if (gs == ws) {
    for (std::uint64_t i = 0; i < ws[0]; ++i) {
      for (std::uint64_t j = 0; j < ws[1]; ++j) {
        const double a = got.at<double>({i, j});
        const double b = want.at<double>({i, j});
        const double t = want.at<double>({j, i});
        EXPECT_TRUE(a == b || a == t);
      }
    }
  }
  std::vector<double> gv;
  std::vector<double> wv;
  for (std::uint64_t i = 0; i < gs[0]; ++i) {
    for (std::uint64_t j = 0; j < gs[1]; ++j) gv.push_back(got.at<double>({i, j}));
  }
  for (std::uint64_t i = 0; i < ws[0]; ++i) {
    for (std::uint64_t j = 0; j < ws[1]; ++j) wv.push_back(want.at<double>({i, j}));
  }
  std::sort(gv.begin(), gv.end());
  std::sort(wv.begin(), wv.end());
  ASSERT_EQ(gv.size(), wv.size());
  for (std::size_t i = 0; i < gv.size(); ++i) EXPECT_DOUBLE_EQ(gv[i], wv[i]);

  EXPECT_THROW(plan.launch(true, "(A,B)"), error);
  EXPECT_THROW(plan.from_string({"A:b-B:b"}, k_gncon_fermion), error);
  EXPECT_THROW(plan.launch(false, "", k_gncon_fermion), error);

  Gncon planned = Gncon::contract({left, right}, "", {"A", "B"}, "");
  planned.contract_plan({left, right}, "", {"A", "B"}, "");
  planned.print_net();
  Gncon copied = plan.clone();
  copied.clear();
  EXPECT_FALSE(plan.get_optimal_order().empty());
}
