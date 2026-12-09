#include "impl/kernel_backend/vendor_host_native/kernel_host_native/kernel_host_native.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode matmul_i64(const std::int64_t* a, const std::int64_t* b,
                           std::int64_t* c, std::size_t m, std::size_t n,
                           std::size_t k) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  for (std::size_t i = 0; i < m; ++i) {
    for (std::size_t j = 0; j < n; ++j) {
      std::int64_t sum = 0;
      for (std::size_t t = 0; t < k; ++t) {
        sum += a[i * k + t] * b[t * n + j];
      }
      c[i * n + j] = sum;
    }
  }
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::kernel
