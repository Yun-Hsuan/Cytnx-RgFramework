#include <gtest/gtest.h>
#include <cstdint>
#include <cstring>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_label/facade_unitensor_label.hpp"

// reshape_owned currently returns Invalid when source_contiguous is false.
// Designed reshape follows the baseline Tensor materialize rule instead.
// That helper fault is recorded for human review if reshape_owned is reused.

using cytnx::UniTensor;
using cytnx::ssot::Dtype;

namespace {

UniTensor filled_2x3() {
  UniTensor t;
  t.init({2, 3}, Dtype::Int64);
  auto* p = static_cast<std::int64_t*>(t.storage());
  for (int i = 0; i < 6; ++i) p[i] = i + 1;
  return t;
}

}  // namespace

TEST(FacadeUniTensorLayout, PermuteSharesBufferAndSwapsShape) {
  UniTensor t = filled_2x3();
  const void* before = t.storage();
  t.permute_({1, 0});
  EXPECT_EQ(t.storage(), before);
  EXPECT_FALSE(t.is_contiguous());
  ASSERT_EQ(t.shape().size(), 2u);
  EXPECT_EQ(t.shape()[0], 3u);
  EXPECT_EQ(t.shape()[1], 2u);
  EXPECT_TRUE(t.same_data(t));
}

TEST(FacadeUniTensorLayout, PermuteLeavesSourceUnchanged) {
  UniTensor t = filled_2x3();
  UniTensor p = t.permute({1, 0});
  EXPECT_TRUE(t.same_data(p));
  EXPECT_TRUE(t.is_contiguous());
  EXPECT_EQ(t.shape()[0], 2u);
  EXPECT_FALSE(p.is_contiguous());
  EXPECT_EQ(p.shape()[0], 3u);
}

TEST(FacadeUniTensorLayout, ContiguousMaterializesPermutedView) {
  UniTensor t = filled_2x3();
  UniTensor same = t.contiguous();
  EXPECT_TRUE(t.same_data(same));

  t.permute_({1, 0});
  UniTensor c = t.contiguous();
  EXPECT_FALSE(t.same_data(c));
  EXPECT_TRUE(c.is_contiguous());
  EXPECT_EQ(c.shape()[0], 3u);
  EXPECT_EQ(c.shape()[1], 2u);
  auto* p = static_cast<std::int64_t*>(c.storage());
  // logical view after permute {1,0}: rows of the transposed matrix
  // original row-major: 1 2 3 / 4 5 6
  // permuted logical (0,0)=1, (0,1)=4, (1,0)=2, (1,1)=5, (2,0)=3, (2,1)=6
  EXPECT_EQ(p[0], 1);
  EXPECT_EQ(p[1], 4);
  EXPECT_EQ(p[2], 2);
  EXPECT_EQ(p[3], 5);
  EXPECT_EQ(p[4], 3);
  EXPECT_EQ(p[5], 6);
}

TEST(FacadeUniTensorLayout, ReshapeMaterializesNonContiguousView) {
  UniTensor t = filled_2x3();
  t.permute_({1, 0});
  UniTensor r = t.reshape({6});
  EXPECT_TRUE(r.is_contiguous());
  EXPECT_EQ(r.rank(), 1u);
  EXPECT_EQ(r.shape()[0], 6u);
  auto* p = static_cast<std::int64_t*>(r.storage());
  EXPECT_EQ(p[0], 1);
  EXPECT_EQ(p[1], 4);
  EXPECT_EQ(p[5], 6);
  EXPECT_EQ(t.shape()[0], 3u);
}

TEST(FacadeUniTensorLayout, LabeledPermuteSharesAndReordersLabels) {
  UniTensor t = filled_2x3();
  t.set_labels({"row", "col"});
  const void* before = t.storage();
  t.permute_({"col", "row"});
  EXPECT_EQ(t.storage(), before);
  EXPECT_EQ(t.labels()[0], "col");
  EXPECT_EQ(t.labels()[1], "row");
  EXPECT_EQ(t.shape()[0], 3u);
}

TEST(FacadeUniTensorLayout, LabelListPermuteKeepsSwappedLabelOrder) {
  UniTensor t = filled_2x3();
  t.set_labels({"row", "col"});
  t.permute_({"col", "row"});
  ASSERT_EQ(t.labels().size(), 2u);
  EXPECT_EQ(t.labels()[0], "col");
  EXPECT_EQ(t.labels()[1], "row");
  EXPECT_EQ(t.shape()[0], 3u);
  EXPECT_EQ(t.shape()[1], 2u);
  t.permute_({"row", "col"});
  EXPECT_EQ(t.labels()[0], "row");
  EXPECT_EQ(t.labels()[1], "col");
  EXPECT_EQ(t.shape()[0], 2u);
  EXPECT_EQ(t.shape()[1], 3u);
}

TEST(FacadeUniTensorLayout, ContiguousKeepsAlreadyContiguousBuffer) {
  UniTensor t = filled_2x3();
  const void* before = t.storage();
  t.contiguous_();
  EXPECT_EQ(t.storage(), before);
}

TEST(FacadeUniTensorLayout, DiagonalExpansion) {
  UniTensor t;
  t.init({3}, Dtype::Float64);
  t.init_by_tensor(t, true, 1, {});
  static_cast<double*>(t.storage())[0] = 1.0;
  static_cast<double*>(t.storage())[1] = 2.0;
  static_cast<double*>(t.storage())[2] = 3.0;
  EXPECT_TRUE(t.is_diag());
  EXPECT_EQ(t.shape()[0], 3u);
  EXPECT_EQ(t.shape()[1], 3u);
  EXPECT_EQ(t.flattened_dimension(), 3u);
  t.to_dense_();
  EXPECT_FALSE(t.is_diag());
  EXPECT_DOUBLE_EQ(t.at<double>({0, 0}), 1.0);
  EXPECT_DOUBLE_EQ(t.at<double>({1, 1}), 2.0);
  EXPECT_DOUBLE_EQ(t.at<double>({0, 1}), 0.0);
}

TEST(FacadeUniTensorLayout, FlattenReturnsRankOne) {
  UniTensor t = filled_2x3();
  t.permute_({1, 0});
  UniTensor f = t.flatten();
  EXPECT_EQ(f.rank(), 1u);
  EXPECT_EQ(f.size(), 6u);
  EXPECT_TRUE(f.is_contiguous());
  EXPECT_EQ(t.rank(), 2u);
}
