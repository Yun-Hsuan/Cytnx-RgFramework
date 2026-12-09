#include "impl/kernel_backend/vendor_openblas/kernel_dense_blas/kernel_dense_blas.hpp"
extern "C" {
void cblas_dgemm(const int Order, const int TransA, const int TransB,
                 const int M, const int N, const int K, const double alpha,
                 const double* A, const int lda, const double* B, const int ldb,
                 const double beta, double* C, const int ldc);
void cblas_sgemm(const int Order, const int TransA, const int TransB,
                 const int M, const int N, const int K, const float alpha,
                 const float* A, const int lda, const float* B, const int ldb,
                 const float beta, float* C, const int ldc);
void cblas_cgemm(const int Order, const int TransA, const int TransB,
                 const int M, const int N, const int K, const void* alpha,
                 const void* A, const int lda, const void* B, const int ldb,
                 const void* beta, void* C, const int ldc);
void cblas_zgemm(const int Order, const int TransA, const int TransB,
                 const int M, const int N, const int K, const void* alpha,
                 const void* A, const int lda, const void* B, const int ldb,
                 const void* beta, void* C, const int ldc);
}
#ifndef CblasRowMajor
#define CblasRowMajor 101
#define CblasNoTrans 111
#endif
namespace cytnx { namespace kernel {
ssot::ErrorCode gemm_f64(const double* a, const double* b, double* c,
                         std::size_t m, std::size_t n, std::size_t k,
                         double alpha, double beta) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
              static_cast<int>(m), static_cast<int>(n), static_cast<int>(k),
              alpha, a, static_cast<int>(k), b, static_cast<int>(n), beta, c,
              static_cast<int>(n));
  return ssot::ErrorCode::Ok;
}
ssot::ErrorCode gemm_f32(const float* a, const float* b, float* c,
                         std::size_t m, std::size_t n, std::size_t k,
                         float alpha, float beta) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
              static_cast<int>(m), static_cast<int>(n), static_cast<int>(k),
              alpha, a, static_cast<int>(k), b, static_cast<int>(n), beta, c,
              static_cast<int>(n));
  return ssot::ErrorCode::Ok;
}
ssot::ErrorCode gemm_c64(const std::complex<float>* a,
                         const std::complex<float>* b, std::complex<float>* c,
                         std::size_t m, std::size_t n, std::size_t k) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  const float alpha[2] = {1.0f, 0.0f};
  const float beta[2] = {0.0f, 0.0f};
  cblas_cgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
              static_cast<int>(m), static_cast<int>(n), static_cast<int>(k),
              alpha, a, static_cast<int>(k), b, static_cast<int>(n), beta, c,
              static_cast<int>(n));
  return ssot::ErrorCode::Ok;
}
ssot::ErrorCode gemm_c128(const std::complex<double>* a,
                          const std::complex<double>* b, std::complex<double>* c,
                          std::size_t m, std::size_t n, std::size_t k) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  const double alpha[2] = {1.0, 0.0};
  const double beta[2] = {0.0, 0.0};
  cblas_zgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
              static_cast<int>(m), static_cast<int>(n), static_cast<int>(k),
              alpha, a, static_cast<int>(k), b, static_cast<int>(n), beta, c,
              static_cast<int>(n));
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::kernel
