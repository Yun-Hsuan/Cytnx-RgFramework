#pragma once
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
namespace cytnx { namespace memory {

inline std::uint64_t dtype_nbytes(ssot::Dtype d) { return ssot::dtype_nbytes(d); }

inline std::uint64_t dim_product(const ssot::RankNLayout& layout) {
  return ssot::dim_product(layout);
}

inline ssot::ErrorCode fold_matrix_extents(const ssot::RankNLayout& layout,
                                           std::uint64_t rowrank,
                                           std::uint64_t* m, std::uint64_t* n) {
  return ssot::fold_matrix_extents(layout, rowrank, m, n);
}

inline ssot::ErrorCode dense_byte_count(const ssot::RankNLayout& layout, ssot::Dtype dtype,
                                        std::uint64_t* out_bytes) {
  return ssot::dense_byte_count(layout, dtype, out_bytes);
}

}}  // namespace cytnx::memory
