#include <gtest/gtest.h>
#include <cstdint>
#include "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.hpp"
#include "impl/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_handler_api.hpp"

using cytnx::kernel::k_fastpath_table;
using cytnx::kernel::k_op_kind_count;
using cytnx::kernel::execute;
using cytnx::ssot::ArenaLease;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::KernelScheduleSpec;
using cytnx::ssot::OpKind;
using cytnx::ssot::OpRequestSpec;
using cytnx::ssot::VendorKind;

TEST(OpFastpathTable, AllOpKindSlotsRegistered) {
  EXPECT_EQ(k_op_kind_count, static_cast<std::size_t>(OpKind::Contract) + 1u);
  for (std::size_t i = 0; i < k_op_kind_count; ++i) {
    EXPECT_NE(k_fastpath_table[i], nullptr) << "null slot at OpKind index " << i;
  }
}

TEST(OpFastpathTable, OutOfRangeOpKindInternalNotMatmulExtent) {
  KernelScheduleSpec sched{};
  sched.op_kind = static_cast<OpKind>(255);
  sched.exec_dtype = Dtype::Float64;
  // Deliberately Matmul-illegal shapes: if fallthrough existed would be Extent.
  sched.layout_a = cytnx::ssot::contiguous_rank2(6, 1);
  sched.layout_b = cytnx::ssot::contiguous_rank2(6, 1);
  OpRequestSpec req{};
  ArenaLease lease{};
  double outv = 0.0;
  req.out = &outv;
  EXPECT_EQ(execute(sched, req, lease), ErrorCode::Internal);
}

TEST(OpFastpathTable, PermuteIgnoresMatmulShapeGuards) {
  KernelScheduleSpec sched{};
  sched.op_kind = OpKind::Permute;
  sched.exec_dtype = Dtype::Float64;
  sched.layout_a = cytnx::ssot::contiguous_rank2(3, 2);
  sched.layout_a.contiguous = false;
  sched.layout_a.mapper[0] = 1;
  sched.layout_a.mapper[1] = 0;
  sched.layout_a.invmapper[0] = 1;
  sched.layout_a.invmapper[1] = 0;
  sched.layout_b = cytnx::ssot::contiguous_rank2(6, 1);

  const double src[6] = {0, 1, 2, 3, 4, 5};
  double dst[6] = {};
  OpRequestSpec req{};
  req.a = src;
  req.out = dst;
  ArenaLease lease{};
  EXPECT_EQ(execute(sched, req, lease), ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(dst[0], 0.0);
  EXPECT_DOUBLE_EQ(dst[1], 3.0);
  EXPECT_DOUBLE_EQ(dst[5], 5.0);
}
