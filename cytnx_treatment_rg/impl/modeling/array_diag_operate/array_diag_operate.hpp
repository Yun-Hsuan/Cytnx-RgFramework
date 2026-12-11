#pragma once
#include <cmath>
#include <cstddef>
#include <cstdint>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx {
namespace modeling {

// Band2 linalg: L2-normalize a real diagonal (singular-value) vector in place.
inline ssot::ErrorCode normalize_diag(double* s, std::size_t n) {
  if (!s || n == 0) return ssot::ErrorCode::Invalid;
  double acc = 0.0;
  for (std::size_t i = 0; i < n; ++i) acc += s[i] * s[i];
  const double norm = std::sqrt(acc);
  if (!(norm > 0.0)) return ssot::ErrorCode::Invalid;
  for (std::size_t i = 0; i < n; ++i) s[i] /= norm;
  return ssot::ErrorCode::Ok;
}

// Band2 linalg: elementwise 1/s with |s| < eps => Invalid (no silent Inf).
inline ssot::ErrorCode diag_inv(double* s, std::size_t n, double eps) {
  if (!s || n == 0) return ssot::ErrorCode::Invalid;
  if (!(eps >= 0.0)) return ssot::ErrorCode::Invalid;
  for (std::size_t i = 0; i < n; ++i) {
    const double a = s[i] < 0.0 ? -s[i] : s[i];
    if (a <= eps) return ssot::ErrorCode::Invalid;
    s[i] = 1.0 / s[i];
  }
  return ssot::ErrorCode::Ok;
}

}  // namespace modeling
}  // namespace cytnx
