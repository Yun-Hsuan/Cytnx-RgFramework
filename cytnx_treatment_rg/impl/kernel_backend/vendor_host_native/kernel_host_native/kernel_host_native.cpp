#include "impl/kernel_backend/vendor_host_native/kernel_host_native/kernel_host_native.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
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

ssot::ErrorCode permute_nd_f64(const double* src, double* dst,
                               const std::uint64_t* shape, std::uint64_t rank,
                               const std::uint64_t* axes) {
  if (!src || !dst || !shape || !axes) return ssot::ErrorCode::Invalid;
  if (rank == 0 || rank > ssot::k_rank_n_cap) return ssot::ErrorCode::Invalid;

  bool seen[ssot::k_rank_n_cap] = {};
  std::uint64_t newshape[ssot::k_rank_n_cap];
  for (std::uint64_t i = 0; i < rank; ++i) {
    const std::uint64_t a = axes[i];
    if (a >= rank || seen[a]) return ssot::ErrorCode::Invalid;
    seen[a] = true;
    newshape[i] = shape[a];
  }

  std::uint64_t shifter_old[ssot::k_rank_n_cap];
  std::uint64_t shifter_new[ssot::k_rank_n_cap];
  std::uint64_t accu_old = 1;
  std::uint64_t accu_new = 1;
  for (std::int64_t i = static_cast<std::int64_t>(rank) - 1; i >= 0; --i) {
    const std::uint64_t ui = static_cast<std::uint64_t>(i);
    shifter_old[ui] = accu_old;
    shifter_new[ui] = accu_new;
    accu_old *= shape[ui];
    accu_new *= newshape[ui];
  }

  std::uint64_t old_inds[ssot::k_rank_n_cap];
  for (std::uint64_t n = 0; n < accu_old; ++n) {
    std::uint64_t old_loc = n;
    for (std::uint64_t j = 0; j < rank; ++j) {
      old_inds[j] = old_loc / shifter_old[j];
      old_loc = old_loc % shifter_old[j];
    }
    std::uint64_t new_loc = 0;
    for (std::uint64_t j = 0; j < rank; ++j) {
      new_loc += shifter_new[j] * old_inds[axes[j]];
    }
    dst[new_loc] = src[n];
  }
  return ssot::ErrorCode::Ok;
}

}}  // namespace cytnx::kernel
