#include <gtest/gtest.h>
#include "impl/presentation/facade_public_surface/facade_linop_apply/facade_linop_apply.hpp"

using cytnx::LinOp;
using cytnx::UniTensor;
using cytnx::error;
using cytnx::ssot::Dtype;

TEST(facade_linop_apply, ConstructionAndQueries) {
  LinOp op("mv_elem", 3);
  EXPECT_EQ(op.nx(), 3u);
  EXPECT_EQ(op.dimension(), 3u);
  EXPECT_EQ(op.dtype(), Dtype::Float64);
  EXPECT_EQ(op.device(), cytnx::k_device_cpu);
  op.set_dtype(Dtype::Float64);
  op.set_device(cytnx::k_device_cpu);
  EXPECT_THROW(LinOp("bad", 2), error);
  EXPECT_THROW(LinOp("mv", 2, Dtype::Float64, 0), error);
}

TEST(facade_linop_apply, ElementStorageAndMatvec) {
  LinOp op("mv_elem", 2);
  op.set_elem(0, 0, 2.0);
  op.set_elem(0, 1, 3.0);
  op.set_elem(1, 1, 4.0);
  EXPECT_THROW(op.set_elem(0, 0, 9.0, true), error);
  op(1, 0) = 5.0;
  EXPECT_DOUBLE_EQ(op(1, 0), 5.0);
  EXPECT_DOUBLE_EQ(op(0, 1), 3.0);

  UniTensor in;
  in.init({2}, Dtype::Float64);
  static_cast<double*>(in.storage())[0] = 1.0;
  static_cast<double*>(in.storage())[1] = 2.0;
  UniTensor out = op.matvec(in);
  ASSERT_EQ(out.size(), 2u);
  EXPECT_DOUBLE_EQ(out.at<double>({0}), 2.0 * 1.0 + 3.0 * 2.0);
  EXPECT_DOUBLE_EQ(out.at<double>({1}), 5.0 * 1.0 + 4.0 * 2.0);

  UniTensor matrix;
  matrix.init({2, 2}, Dtype::Float64);
  EXPECT_THROW(op.matvec(matrix), error);
}

TEST(facade_linop_apply, MissingOverrideAndCallbackApply) {
  LinOp mv("mv", 2);
  UniTensor in;
  in.init({2}, Dtype::Float64);
  EXPECT_THROW(mv.matvec(in), error);
  EXPECT_THROW(LinOp("mv_elem", 2).set_func([](const UniTensor& x) { return x; }, Dtype::Float64,
                                           cytnx::k_device_cpu),
               error);

  LinOp op([](const UniTensor& x) { return x.clone(); }, 4);
  UniTensor n;
  n.init({4}, Dtype::Float64);
  UniTensor applied = op.apply(n);
  EXPECT_EQ(applied.size(), 4u);
}
