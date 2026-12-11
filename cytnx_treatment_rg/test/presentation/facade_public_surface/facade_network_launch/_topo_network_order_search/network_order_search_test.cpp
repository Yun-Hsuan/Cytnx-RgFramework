#include <string>
#include <vector>
#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"

TEST(network_order_search, OptimalOrderIsNonempty) {
  cytnx::UniTensor left;
  left.init({2, 2}, cytnx::ssot::Dtype::Float64);
  left.set_labels({"a", "b"});
  cytnx::UniTensor right;
  right.init({2, 2}, cytnx::ssot::Dtype::Float64);
  right.set_labels({"b", "c"});
  cytnx::Network net;
  net.from_string({"A : a, b", "B : b, c", "TOUT : a, c"});
  net.put_uni_tensor("A", left);
  net.put_uni_tensor("B", right);
  EXPECT_FALSE(net.get_optimal_order().empty());
}
