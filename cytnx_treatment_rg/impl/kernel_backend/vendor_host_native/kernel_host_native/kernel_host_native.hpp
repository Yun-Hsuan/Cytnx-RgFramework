#pragma once
#include <cstddef>
#include <cstdint>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode matmul_i64(const std::int64_t* a, const std::int64_t* b,
                           std::int64_t* c, std::size_t m, std::size_t n,
                           std::size_t k);

// Rank cap 8. axes[i] = source axis that lands in destination position i
// (baseline Movemem mapper spirit). Host-only; no HPTT.
ssot::ErrorCode permute_nd_f64(const double* src, double* dst,
                               const std::uint64_t* shape, std::uint64_t rank,
                               const std::uint64_t* axes);
}}  // namespace cytnx::kernel
