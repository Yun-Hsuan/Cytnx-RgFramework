#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_unitensor_label/facade_unitensor_label.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

using cytnx::UniTensor;
using cytnx::error;
using cytnx::ssot::BondDir;
using cytnx::ssot::Dtype;

TEST(FacadeUniTensorLabel, DefaultLabelsAndQueries) {
  UniTensor t;
  t.init({2, 3, 4}, Dtype::Float64);
  ASSERT_EQ(t.labels().size(), 3u);
  EXPECT_EQ(t.labels()[0], "0");
  EXPECT_EQ(t.labels()[1], "1");
  EXPECT_EQ(t.flattened_dimension(), 24u);
  EXPECT_EQ(t.uten_type(), 0);
  EXPECT_EQ(t.n_blocks(), 1u);
}

TEST(FacadeUniTensorLabel, RelabelSharesAndKeepsBuffer) {
  UniTensor t;
  t.init({2, 2}, Dtype::Float64);
  const void* before = t.storage();
  t.relabel_({"a", "b"});
  EXPECT_EQ(t.storage(), before);
  UniTensor shared = t.relabel({"x", "y"});
  EXPECT_TRUE(t.same_data(shared));
  EXPECT_EQ(shared.labels()[0], "x");
  EXPECT_EQ(t.labels()[0], "a");
  EXPECT_THROW(t.relabel_({"z", "z"}), error);
}

TEST(FacadeUniTensorLabel, RowrankSplitAndTag) {
  UniTensor t;
  t.init({2, 2}, Dtype::Float64);
  t.set_rowrank_(1);
  EXPECT_EQ(t.rowrank(), 1u);
  UniTensor out = t.set_rowrank(0);
  EXPECT_EQ(t.rowrank(), 1u);
  EXPECT_EQ(out.rowrank(), 0u);
  t.tag_();
  EXPECT_TRUE(t.is_tag());
  EXPECT_EQ(t.bond(0).dir(), BondDir::Ket);
  EXPECT_EQ(t.bond(1).dir(), BondDir::Bra);
}
