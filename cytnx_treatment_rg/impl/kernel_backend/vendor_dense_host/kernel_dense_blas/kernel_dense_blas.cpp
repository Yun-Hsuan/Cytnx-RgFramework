#include "impl/kernel_backend/vendor_dense_host/kernel_dense_blas/kernel_dense_blas.hpp"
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
#ifndef CblasColMajor
#define CblasRowMajor 101
#define CblasColMajor 102
#define CblasNoTrans 111
#define CblasTrans 112
#endif
extern "C" {
void cblas_dgemv(const int Order, const int Trans, const int M, const int N,
                 const double alpha, const double* A, const int lda,
                 const double* X, const int incX, const double beta, double* Y,
                 const int incY);
}
namespace cytnx { namespace kernel {
ssot::ErrorCode gemm_f64(const double* a, const double* b, double* c,
                         std::size_t m, std::size_t n, std::size_t k,
                         double alpha, double beta) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  // Column-major (AB)^T = B^T A^T: right matrix first, M/N swapped.
  cblas_dgemm(CblasColMajor, CblasNoTrans, CblasNoTrans,
              static_cast<int>(n), static_cast<int>(m), static_cast<int>(k),
              alpha, b, static_cast<int>(n), a, static_cast<int>(k), beta, c,
              static_cast<int>(n));
  return ssot::ErrorCode::Ok;
}
ssot::ErrorCode gemm_f32(const float* a, const float* b, float* c,
                         std::size_t m, std::size_t n, std::size_t k,
                         float alpha, float beta) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  cblas_sgemm(CblasColMajor, CblasNoTrans, CblasNoTrans,
              static_cast<int>(n), static_cast<int>(m), static_cast<int>(k),
              alpha, b, static_cast<int>(n), a, static_cast<int>(k), beta, c,
              static_cast<int>(n));
  return ssot::ErrorCode::Ok;
}
ssot::ErrorCode gemm_c64(const std::complex<float>* a,
                         const std::complex<float>* b, std::complex<float>* c,
                         std::size_t m, std::size_t n, std::size_t k,
                         std::complex<float> alpha, std::complex<float> beta) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  const float alpha_ab[2] = {alpha.real(), alpha.imag()};
  const float beta_ab[2] = {beta.real(), beta.imag()};
  cblas_cgemm(CblasColMajor, CblasNoTrans, CblasNoTrans,
              static_cast<int>(n), static_cast<int>(m), static_cast<int>(k),
              alpha_ab, b, static_cast<int>(n), a, static_cast<int>(k), beta_ab,
              c, static_cast<int>(n));
  return ssot::ErrorCode::Ok;
}
ssot::ErrorCode gemm_c128(const std::complex<double>* a,
                          const std::complex<double>* b, std::complex<double>* c,
                          std::size_t m, std::size_t n, std::size_t k,
                          std::complex<double> alpha, std::complex<double> beta) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  const double alpha_ab[2] = {alpha.real(), alpha.imag()};
  const double beta_ab[2] = {beta.real(), beta.imag()};
  cblas_zgemm(CblasColMajor, CblasNoTrans, CblasNoTrans,
              static_cast<int>(n), static_cast<int>(m), static_cast<int>(k),
              alpha_ab, b, static_cast<int>(n), a, static_cast<int>(k), beta_ab,
              c, static_cast<int>(n));
  return ssot::ErrorCode::Ok;
}
ssot::ErrorCode gemv_f64(const double* a, const double* x, double* y,
                         std::size_t rows, std::size_t cols) {
  if (!a || !x || !y || rows == 0 || cols == 0) return ssot::ErrorCode::Invalid;
  cblas_dgemv(CblasColMajor, CblasTrans, static_cast<int>(cols),
              static_cast<int>(rows), 1.0, a, static_cast<int>(cols), x, 1, 0.0,
              y, 1);
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::kernel
