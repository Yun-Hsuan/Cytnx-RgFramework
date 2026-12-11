#include <gtest/gtest.h>
#include <cstdint>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_label/facade_unitensor_label.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"

using cytnx::UniTensor;
using cytnx::ssot::Dtype;

TEST(FacadeUniTensorAccess, AtItemFillAndSlice) {
  UniTensor t;
  t.init({2, 2}, Dtype::Float64);
  t.fill(0.0);
  t.set({{0}, {1}}, 4.0);
  EXPECT_DOUBLE_EQ(t.at<double>({0, 1}), 4.0);
  t.set({{1}, {0}}, 3.0);
  EXPECT_DOUBLE_EQ(t.at<double>({1, 0}), 3.0);

  UniTensor row = t[0];
  EXPECT_FALSE(t.same_data(row));
  EXPECT_EQ(row.rank(), 1u);
  EXPECT_EQ(row.size(), 2u);
  EXPECT_DOUBLE_EQ(row.at<double>({1}), 4.0);

  UniTensor cell = t({{1}, {0}});
  EXPECT_DOUBLE_EQ(cell.item(), 3.0);
  EXPECT_FALSE(t.same_data(cell));
}

TEST(FacadeUniTensorAccess, LabelOrderedAtMatchesReorderedLocator) {
  UniTensor t;
  t.init({2, 2}, Dtype::Float64);
  t.fill(0.0);
  t.set({{0}, {1}}, 4.0);
  t.set_labels({"row", "col"});
  EXPECT_DOUBLE_EQ(t.at<double>({"col", "row"}, {1, 0}), 4.0);
  UniTensor cell = t[std::vector<cytnx::Accessor>{cytnx::Accessor::index(0), cytnx::Accessor::index(1)}];
  EXPECT_DOUBLE_EQ(cell.item(), 4.0);
  EXPECT_FALSE(t.same_data(cell));
}

TEST(FacadeUniTensorAccess, PermutedAtUsesInvmapper) {
  UniTensor t;
  t.init({2, 2}, Dtype::Int64);
  auto* p = static_cast<std::int64_t*>(t.storage());
  p[0] = 1;
  p[1] = 2;
  p[2] = 3;
  p[3] = 4;
  t.permute_({1, 0});
  EXPECT_EQ(t.at<std::int64_t>({0, 1}), 3);
  EXPECT_EQ(t.at<std::int64_t>({1, 0}), 2);
}
