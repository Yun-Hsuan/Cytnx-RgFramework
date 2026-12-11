#pragma once
#include <cstddef>
#include <cstdint>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx {
namespace modeling {

// Band1: tol policy — zero entries with |s| < tol; returns kept count.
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

// Band1: keep-chi pack — retain leading min(chi,n) singular values (LAPACK
// descending order assumed); zero the tail; *kept = min(chi,n).
inline ssot::ErrorCode sv_keep_chi(double* s, std::size_t n, std::uint64_t chi,
                                   std::uint64_t* kept) {
  if (!s || !kept) return ssot::ErrorCode::Invalid;
  if (chi == 0) {
    for (std::size_t i = 0; i < n; ++i) s[i] = 0.0;
    *kept = 0;
    return ssot::ErrorCode::Ok;
  }
  const std::uint64_t k =
      chi < static_cast<std::uint64_t>(n) ? chi : static_cast<std::uint64_t>(n);
  for (std::size_t i = static_cast<std::size_t>(k); i < n; ++i) s[i] = 0.0;
  *kept = k;
  return ssot::ErrorCode::Ok;
}

}  // namespace modeling
}  // namespace cytnx
