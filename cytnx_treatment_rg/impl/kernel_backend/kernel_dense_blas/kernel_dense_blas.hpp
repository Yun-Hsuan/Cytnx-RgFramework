#pragma once
#include <cstddef>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode gemm_f64(const double* a, const double* b, double* c,
                         std::size_t m, std::size_t n, std::size_t k);
ssot::ErrorCode gemm_f32(const float* a, const float* b, float* c,
                         std::size_t m, std::size_t n, std::size_t k);
}}  // namespace cytnx::kernel
