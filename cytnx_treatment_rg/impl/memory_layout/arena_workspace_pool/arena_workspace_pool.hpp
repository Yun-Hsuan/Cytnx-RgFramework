#pragma once
#include <cstdint>
#include <cstdlib>
#include <vector>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace memory {
class WorkspacePool {
 public:
  void* acquire(std::uint64_t nbytes) {
    buffers_.emplace_back(nbytes);
    return buffers_.back().data();
  }
 private:
  std::vector<std::vector<std::uint8_t>> buffers_;
};
}}  // namespace cytnx::memory
