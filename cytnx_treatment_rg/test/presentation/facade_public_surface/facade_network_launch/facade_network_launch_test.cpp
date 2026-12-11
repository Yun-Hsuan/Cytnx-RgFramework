#include <string>
#include <vector>
#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"

using cytnx::Network;
using cytnx::UniTensor;
using cytnx::error;
using cytnx::k_network_fermion;
using cytnx::ssot::Dtype;

namespace {

UniTensor labeled(const std::vector<std::uint64_t>& shape, const std::vector<std::string>& labels,
                  double start) {
  UniTensor out;
  out.init(shape, Dtype::Float64);
  out.set_labels(labels);
  auto* data = static_cast<double*>(out.storage());
  for (std::uint64_t i = 0; i < out.size(); ++i) data[i] = start + static_cast<double>(i);
  return out;
}

void expect_same_values(const UniTensor& got, const UniTensor& want) {
  ASSERT_EQ(got.size(), want.size());
  const auto* a = static_cast<const double*>(got.storage());
  const auto* b = static_cast<const double*>(want.storage());
  for (std::uint64_t i = 0; i < got.size(); ++i) EXPECT_DOUBLE_EQ(a[i], b[i]);
}

}  // namespace

TEST(facade_network_launch, TwoTensorLaunchMatchesContract) {
  UniTensor left = labeled({2, 2}, {"a", "b"}, 1.0);
  UniTensor right = labeled({2, 2}, {"b", "c"}, 5.0);
  UniTensor want = left.contract(right);

  Network net;
  net.from_string({"A : a, b", "B : b, c", "TOUT : a, c"});
  net.put_uni_tensor("A", left);
  net.put_uni_tensor("B", right);
  UniTensor got = net.launch();
  expect_same_values(got, want);

  EXPECT_EQ(net.get_order(), "No optimal or user specified order found.");
  net.set_order(true, "");
  EXPECT_FALSE(net.get_optimal_order().empty());
  UniTensor ordered = net.launch();
  EXPECT_EQ(ordered.size(), want.size());

  Network planned = Network::contract({left, right}, "a, c", {"A", "B"}, "(A,B)");
  UniTensor planned_out = planned.launch();
  EXPECT_EQ(planned_out.size(), want.size());

  Network copied = net.clone();
  copied.print_net();
  copied.clear();
}

TEST(facade_network_launch, MissingTensorAndRankMismatchThrow) {
  UniTensor left = labeled({2, 2}, {"a", "b"}, 1.0);
  UniTensor bad = labeled({2, 2, 2}, {"a", "b", "x"}, 1.0);
  Network net;
  net.from_string({"A : a, b", "B : b, c", "TOUT : a, c"});
  net.put_uni_tensor("A", left);
  EXPECT_THROW(net.launch(), error);
  EXPECT_THROW(net.put_uni_tensor("B", bad), error);
  EXPECT_THROW(net.put_uni_tensor("Missing", left), error);
  EXPECT_THROW(net.from_string({"A : a, b", "B : b, c"}, k_network_fermion), error);
  net.rm_uni_tensor("A");
  EXPECT_THROW(net.launch(), error);
}
