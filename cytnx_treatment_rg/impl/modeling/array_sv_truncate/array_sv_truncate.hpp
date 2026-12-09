#pragma once
#include <cstddef>
#include <cstdint>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {

// Truncate singular values in-place: zero entries with |s| < tol; returns kept count.
inline ssot::ErrorCode sv_truncate(double* s, std::size_t n, double tol,
                                   std::uint64_t* kept) {
  if (!s || !kept) return ssot::ErrorCode::Invalid;
  std::uint64_t k = 0;
  for (std::size_t i = 0; i < n; ++i) {
    if (s[i] < 0) s[i] = -s[i];
    if (s[i] < tol) {
      s[i] = 0.0;
    } else {
      ++k;
    }
  }
  *kept = k;
  return ssot::ErrorCode::Ok;
}

}}  // namespace cytnx::modeling
