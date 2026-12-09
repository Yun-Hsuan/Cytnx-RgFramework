#pragma once
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include <cstdint>
namespace cytnx { namespace memory {
inline std::uint64_t nbytes_of(ssot::LayoutDesc layout, ssot::Dtype dt) {
  std::uint64_t elem = 8;
  switch (dt) {
    case ssot::Dtype::Float32: elem = 4; break;
    case ssot::Dtype::Float64: elem = 8; break;
    case ssot::Dtype::Int64: elem = 8; break;
    case ssot::Dtype::Int32: elem = 4; break;
    default: elem = 8; break;
  }
  return layout.rows * layout.cols * elem;
}
}}  // namespace cytnx::memory
