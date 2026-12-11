#pragma once
#include <complex>
#include <cstddef>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode gemm_f64(const double* a, const double* b, double* c,
                         std::size_t m, std::size_t n, std::size_t k,
                         double alpha = 1.0, double beta = 0.0);
ssot::ErrorCode gemm_f32(const float* a, const float* b, float* c,
                         std::size_t m, std::size_t n, std::size_t k,
                         float alpha = 1.0f, float beta = 0.0f);
ssot::ErrorCode gemm_c64(const std::complex<float>* a,
                         const std::complex<float>* b, std::complex<float>* c,
                         std::size_t m, std::size_t n, std::size_t k,
                         std::complex<float> alpha = {1.0f, 0.0f},
                         std::complex<float> beta = {0.0f, 0.0f});
ssot::ErrorCode gemm_c128(const std::complex<double>* a,
                          const std::complex<double>* b, std::complex<double>* c,
                          std::size_t m, std::size_t n, std::size_t k,
                          std::complex<double> alpha = {1.0, 0.0},
                          std::complex<double> beta = {0.0, 0.0});
// Row-major A (rows x cols) times x. Fortran gemv("T", cols, rows, ld=cols).
ssot::ErrorCode gemv_f64(const double* a, const double* x, double* y,
                         std::size_t rows, std::size_t cols);
}}  // namespace cytnx::kernel
