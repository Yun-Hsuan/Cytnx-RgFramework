#pragma once
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_device_define/schema_device_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
namespace cytnx { namespace ssot {
struct OpRequestSpec {
  Dtype dtype_a;
  Dtype dtype_b;
  Dtype dtype_out;
  LayoutDesc layout_a;
  LayoutDesc layout_b;
  LayoutDesc layout_out;
  Device device;
  const void* a;
  const void* b;
  void* out;
};
struct KernelScheduleSpec {
  bool use_blas;
  Dtype exec_dtype;
  LayoutDesc layout_a;
  LayoutDesc layout_b;
  LayoutDesc layout_out;
};
struct MemoryArenaPlan {
  LayoutDesc out_layout;
  Dtype out_dtype;
  std::uint64_t nbytes;
};
}}  // namespace cytnx::ssot
