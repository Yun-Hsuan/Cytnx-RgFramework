#pragma once
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
namespace cytnx { namespace memory {
inline ssot::LayoutDesc make_dense(std::uint64_t rows, std::uint64_t cols) {
  return ssot::LayoutDesc{rows, cols, true};
}
}}  // namespace cytnx::memory
