#include "impl/kernel_backend/kernel_dense_blas/kernel_dense_blas.hpp"
extern "C" {
void cblas_dgemm(const int Order, const int TransA, const int TransB,
                 const int M, const int N, const int K, const double alpha,
                 const double* A, const int lda, const double* B, const int ldb,
                 const double beta, double* C, const int ldc);
void cblas_sgemm(const int Order, const int TransA, const int TransB,
                 const int M, const int N, const int K, const float alpha,
                 const float* A, const int lda, const float* B, const int ldb,
                 const float beta, float* C, const int ldc);
}
#ifndef CblasRowMajor
#define CblasRowMajor 101
#define CblasNoTrans 111
#endif
namespace cytnx { namespace kernel {
ssot::ErrorCode gemm_f64(const double* a, const double* b, double* c,
                         std::size_t m, std::size_t n, std::size_t k) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
              static_cast<int>(m), static_cast<int>(n), static_cast<int>(k),
              1.0, a, static_cast<int>(k), b, static_cast<int>(n), 0.0, c,
              static_cast<int>(n));
  return ssot::ErrorCode::Ok;
}
ssot::ErrorCode gemm_f32(const float* a, const float* b, float* c,
                         std::size_t m, std::size_t n, std::size_t k) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
              static_cast<int>(m), static_cast<int>(n), static_cast<int>(k),
              1.0f, a, static_cast<int>(k), b, static_cast<int>(n), 0.0f, c,
              static_cast<int>(n));
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::kernel
