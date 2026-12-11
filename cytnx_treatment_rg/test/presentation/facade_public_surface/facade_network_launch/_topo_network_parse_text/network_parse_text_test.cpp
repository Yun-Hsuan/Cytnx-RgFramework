#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"

TEST(network_parse_text, FromStringPlacesNames) {
  cytnx::Network net;
  net.from_string({"A : a, b", "B : b, c", "TOUT : a, c"});
  cytnx::UniTensor left;
  left.init({2, 2}, cytnx::ssot::Dtype::Float64);
  left.set_labels({"a", "b"});
  net.put_uni_tensor("A", left);
  EXPECT_THROW(net.launch(), cytnx::error);
}
