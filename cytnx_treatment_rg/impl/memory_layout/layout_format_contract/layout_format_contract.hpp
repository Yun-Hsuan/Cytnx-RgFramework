#pragma once
#include "impl/memory_layout/layout_dense_contiguous/layout_dense_contiguous.hpp"
namespace cytnx { namespace memory {
inline ssot::ErrorCode nbytes_of(const ssot::RankNLayout& layout, ssot::Dtype dt,
                                 std::uint64_t* out_bytes) {
  return ssot::dense_byte_count(layout, dt, out_bytes);
}
}}  // namespace cytnx::memory
