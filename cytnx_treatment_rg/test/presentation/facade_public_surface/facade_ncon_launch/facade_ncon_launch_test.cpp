#include <cstdint>
#include <string>
#include <vector>
#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_ncon_launch/facade_ncon_launch.hpp"

using cytnx::UniTensor;
using cytnx::error;
using cytnx::ncon;
using cytnx::ssot::Dtype;

TEST(facade_ncon_launch, TwoTensorNconMatchesContract) {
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
  auto same_or_transposed = [](const UniTensor& got, const UniTensor& expect) {
    ASSERT_EQ(got.size(), expect.size());
    ASSERT_EQ(got.rank(), 2u);
    ASSERT_EQ(expect.rank(), 2u);
    const auto gs = got.shape();
    const auto es = expect.shape();
    bool same = gs[0] == es[0] && gs[1] == es[1];
    if (same) {
      for (std::uint64_t i = 0; i < es[0]; ++i) {
        for (std::uint64_t j = 0; j < es[1]; ++j) {
          if (got.at<double>({i, j}) != expect.at<double>({i, j})) same = false;
        }
      }
    }
    if (same) return;
    ASSERT_EQ(gs[0], es[1]);
    ASSERT_EQ(gs[1], es[0]);
    for (std::uint64_t i = 0; i < es[0]; ++i) {
      for (std::uint64_t j = 0; j < es[1]; ++j) {
        EXPECT_DOUBLE_EQ(got.at<double>({j, i}), expect.at<double>({i, j}));
      }
    }
  };

  UniTensor got = ncon({left, right}, {{-1, 1}, {1, -2}}, true, false);
  same_or_transposed(got, want);

  UniTensor optimized = ncon({left, right}, {{-1, 1}, {1, -2}}, true, true);
  same_or_transposed(optimized, want);

  EXPECT_THROW(ncon({left, right}, {{-1, 1}, {1, 1}}, true, false), error);
}
