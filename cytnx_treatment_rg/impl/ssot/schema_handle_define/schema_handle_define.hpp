#pragma once
#include <cstdint>
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
namespace cytnx { namespace ssot {

struct PlanHandle {
  std::uint64_t id;
};

// Bytes owned by @P_memory_layout (WorkspaceArena / ArenaLease issuer).
struct BufferHandle {
  std::uint64_t id;
  void* data;
  std::uint64_t nbytes;
};

struct ArenaLease {
  void* data;
  std::uint64_t nbytes;
  std::uint64_t id;
};

// Strangler Matmul result surface for gtest (not a modeling Tensor).
struct DenseBufferView {
  Dtype dtype;
  LayoutDesc layout;
  BufferHandle buffer;
};

// Inert POD cold-path bundle (no keep_alive; ownership stays off SSOT).
struct ColdPlanResult {
  PlanHandle handle;
  MemoryArenaPlan arena;
  KernelScheduleSpec schedule;
  OpRequestSpec req;
  ArenaLease lease;
};

}}  // namespace cytnx::ssot
