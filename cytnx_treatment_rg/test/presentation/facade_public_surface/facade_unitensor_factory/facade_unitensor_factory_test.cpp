#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_unitensor_factory/facade_unitensor_factory.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
#include "impl/presentation/facade_public_surface/facade_array_factory/facade_array_factory.hpp"

using cytnx::UniTensor;
using cytnx::ssot::Dtype;

TEST(FacadeUniTensorFactory, ValuesLabelsAndIdentity) {
  UniTensor z = UniTensor::zeros({2, 2}, {"a", "b"});
  EXPECT_DOUBLE_EQ(z.at<double>({1, 1}), 0.0);
  EXPECT_EQ(z.labels()[0], "a");
  EXPECT_EQ(z.labels()[1], "b");
  UniTensor o = UniTensor::ones({3}, {"v"});
  EXPECT_DOUBLE_EQ(o.at<double>({2}), 1.0);
  EXPECT_EQ(o.labels()[0], "v");
  UniTensor id = UniTensor::identity(2);
  EXPECT_DOUBLE_EQ(id.at<double>({0, 0}), 1.0);
  EXPECT_DOUBLE_EQ(id.at<double>({0, 1}), 0.0);
  EXPECT_DOUBLE_EQ(id.at<double>({1, 1}), 1.0);
  UniTensor eye = UniTensor::eye(2);
  EXPECT_DOUBLE_EQ(eye.at<double>({1, 1}), 1.0);
  UniTensor a = UniTensor::arange(3.0);
  EXPECT_EQ(a.size(), 3u);
  UniTensor ls = UniTensor::linspace(0.0, 1.0, 3);
  EXPECT_DOUBLE_EQ(ls.at<double>({2}), 1.0);
  UniTensor n1 = UniTensor::normal({4}, 0.0, 1.0, 7, {"n"});
  UniTensor n2 = UniTensor::normal({4}, 0.0, 1.0, 7, {"n"});
  EXPECT_DOUBLE_EQ(n1.at<double>({0}), n2.at<double>({0}));
  EXPECT_EQ(n1.labels()[0], "n");
  UniTensor u = UniTensor::uniform({4}, 0.0, 1.0, 7, {"u"});
  EXPECT_EQ(u.size(), 4u);
  UniTensor free_zeros = cytnx::zeros({2, 2});
  EXPECT_DOUBLE_EQ(free_zeros.at<double>({0, 0}), 0.0);
}
