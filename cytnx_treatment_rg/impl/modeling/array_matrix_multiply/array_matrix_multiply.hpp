#pragma once
#include <memory>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {

// Caller-supplied out buffer path (hot-friendly when out already leased).
ssot::ErrorCode matmul(const ssot::OpRequestSpec& req);

// Owned result: bytes live in @P_memory_layout ArenaLease; view is SSOT POD.
// keep_alive type-erases WorkspacePool so modeling header stays plane-clean.
struct MatmulOwnedResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView view;
  std::shared_ptr<void> keep_alive;
};

MatmulOwnedResult matmul_owned(const ssot::OpRequestSpec& req);

}}  // namespace cytnx::modeling
