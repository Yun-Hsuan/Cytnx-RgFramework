#pragma once
#include <cstdint>
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace ssot {

inline constexpr std::uint64_t k_rank_n_cap = 32;

struct RankNLayout {
  std::uint64_t rank;
  std::uint64_t dims[k_rank_n_cap];
  std::uint64_t mapper[k_rank_n_cap];
  std::uint64_t invmapper[k_rank_n_cap];
  bool contiguous;
  bool row_major;
};

inline RankNLayout contiguous_rank2(std::uint64_t d0, std::uint64_t d1) {
  RankNLayout out{};
  out.rank = 2;
  out.dims[0] = d0;
  out.dims[1] = d1;
  out.mapper[0] = 0;
  out.mapper[1] = 1;
  out.invmapper[0] = 0;
  out.invmapper[1] = 1;
  out.contiguous = true;
  out.row_major = true;
  return out;
}

inline std::uint64_t dtype_nbytes(Dtype d) {
  switch (d) {
    case Dtype::Bool:
      return 1;
    case Dtype::Int32:
    case Dtype::Float32:
      return 4;
    case Dtype::Int64:
    case Dtype::Float64:
    case Dtype::Complex64:
      return 8;
    case Dtype::Complex128:
      return 16;
    case Dtype::Uint64:
      return 8;
    case Dtype::Uint32:
      return 4;
    case Dtype::Int16:
    case Dtype::Uint16:
      return 2;
  }
  return 0;
}

inline std::uint64_t dim_product(const RankNLayout& layout) {
  if (layout.rank > k_rank_n_cap) return 0;
  std::uint64_t n = 1;
  for (std::uint64_t i = 0; i < layout.rank; ++i) n *= layout.dims[i];
  return n;
}

inline ErrorCode fold_matrix_extents(const RankNLayout& layout, std::uint64_t rowrank,
                                     std::uint64_t* m, std::uint64_t* n) {
  if (!m || !n) return ErrorCode::Invalid;
  if (!layout.contiguous || layout.rank > k_rank_n_cap || rowrank > layout.rank) {
    return ErrorCode::Invalid;
  }
  std::uint64_t pm = 1;
  std::uint64_t pn = 1;
  for (std::uint64_t i = 0; i < rowrank; ++i) pm *= layout.dims[i];
  for (std::uint64_t i = rowrank; i < layout.rank; ++i) pn *= layout.dims[i];
  *m = pm;
  *n = pn;
  return ErrorCode::Ok;
}

inline ErrorCode dense_byte_count(const RankNLayout& layout, Dtype dtype,
                                  std::uint64_t* out_bytes) {
  if (!out_bytes) return ErrorCode::Invalid;
  const std::uint64_t nb = dtype_nbytes(dtype);
  if (nb == 0) return ErrorCode::Dtype;
  if (layout.rank > k_rank_n_cap) return ErrorCode::Invalid;
  *out_bytes = dim_product(layout) * nb;
  return ErrorCode::Ok;
}

}}  // namespace cytnx::ssot
