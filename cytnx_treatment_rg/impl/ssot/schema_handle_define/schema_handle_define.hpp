#pragma once
#include <cstdint>
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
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

inline BufferHandle buffer_from_lease(const ArenaLease& lease) {
  return BufferHandle{lease.id, lease.data, lease.nbytes};
}

}}  // namespace cytnx::ssot
