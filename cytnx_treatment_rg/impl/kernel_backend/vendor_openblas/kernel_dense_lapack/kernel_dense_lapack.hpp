#pragma once
#include <cstddef>
#include <complex>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
// Square det via LAPACKE getrf (OpenBLAS vendor subplane only).
ssot::ErrorCode det_f64(const double* a, std::size_t n, double* out_det);

// Square InvM: copies a -> out then getrf+getri in place (COL_MAJOR view).
ssot::ErrorCode invm_f64(const double* a, std::size_t n, double* out);
ssot::ErrorCode invm_f32(const float* a, std::size_t n, float* out);
ssot::ErrorCode invm_c64(const std::complex<float>* a, std::size_t n,
                         std::complex<float>* out);
ssot::ErrorCode invm_c128(const std::complex<double>* a, std::size_t n,
                          std::complex<double>* out);

// QR via gelqf + *orglq / *unglq under LAPACK_COL_MAJOR, args (N, M), ldA = N.
// The row-major buffer is the column-major view of A^T. gelqf tau on that view
// is the conjugate of geqrf tau for complex dtypes and is passed through.
ssot::ErrorCode qr_f64(const double* a, std::size_t m, std::size_t n, double* q,
                       double* r);
ssot::ErrorCode qr_f32(const float* a, std::size_t m, std::size_t n, float* q,
                       float* r);
ssot::ErrorCode qr_c64(const std::complex<float>* a, std::size_t m, std::size_t n,
                       std::complex<float>* q, std::complex<float>* r);
ssot::ErrorCode qr_c128(const std::complex<double>* a, std::size_t m,
                        std::size_t n, std::complex<double>* q,
                        std::complex<double>* r);

// Gesvd economy when economy=true (job 'S'), else full ('A' for both).
ssot::ErrorCode gesvd_f64(const double* a, std::size_t m, std::size_t n,
                          double* u, double* s, double* vt, bool economy);
ssot::ErrorCode gesvd_f32(const float* a, std::size_t m, std::size_t n, float* u,
                          float* s, float* vt, bool economy);
ssot::ErrorCode gesvd_c64(const std::complex<float>* a, std::size_t m,
                          std::size_t n, std::complex<float>* u, float* s,
                          std::complex<float>* vt, bool economy);
ssot::ErrorCode gesvd_c128(const std::complex<double>* a, std::size_t m,
                           std::size_t n, std::complex<double>* u, double* s,
                           std::complex<double>* vt, bool economy);

// Svd via gesdd (baseline Sdd).
ssot::ErrorCode gesdd_f64(const double* a, std::size_t m, std::size_t n,
                          double* u, double* s, double* vt, bool economy);
ssot::ErrorCode gesdd_f32(const float* a, std::size_t m, std::size_t n, float* u,
                          float* s, float* vt, bool economy);
ssot::ErrorCode gesdd_c64(const std::complex<float>* a, std::size_t m,
                          std::size_t n, std::complex<float>* u, float* s,
                          std::complex<float>* vt, bool economy);
ssot::ErrorCode gesdd_c128(const std::complex<double>* a, std::size_t m,
                           std::size_t n, std::complex<double>* u, double* s,
                           std::complex<double>* vt, bool economy);

// Eigh: symmetric/Hermitian; writes eigenvalues to w (real), vectors to v (optional).
ssot::ErrorCode eigh_f64(const double* a, std::size_t n, double* w, double* v,
                         bool compute_v);
ssot::ErrorCode eigh_f32(const float* a, std::size_t n, float* w, float* v,
                         bool compute_v);
ssot::ErrorCode eigh_c64(const std::complex<float>* a, std::size_t n, float* w,
                         std::complex<float>* v, bool compute_v);
ssot::ErrorCode eigh_c128(const std::complex<double>* a, std::size_t n, double* w,
                          std::complex<double>* v, bool compute_v);

// Eig: general eigen (complex LAPACKE only); w complex eigenvalues, v left evecs.
ssot::ErrorCode eig_c64(const std::complex<float>* a, std::size_t n,
                        std::complex<float>* w, std::complex<float>* v,
                        bool compute_v);
ssot::ErrorCode eig_c128(const std::complex<double>* a, std::size_t n,
                         std::complex<double>* w, std::complex<double>* v,
                         bool compute_v);

// Lstsq via gelsd ROW_MAJOR; writes x (n x nrhs), optional s singular values.
ssot::ErrorCode lstsq_f64(const double* a, std::size_t m, std::size_t n,
                          const double* b, std::size_t nrhs, double* x,
                          double* s, std::size_t* rank);
ssot::ErrorCode lstsq_f32(const float* a, std::size_t m, std::size_t n,
                          const float* b, std::size_t nrhs, float* x, float* s,
                          std::size_t* rank);
ssot::ErrorCode lstsq_c64(const std::complex<float>* a, std::size_t m,
                          std::size_t n, const std::complex<float>* b,
                          std::size_t nrhs, std::complex<float>* x, float* s,
                          std::size_t* rank);
ssot::ErrorCode lstsq_c128(const std::complex<double>* a, std::size_t m,
                           std::size_t n, const std::complex<double>* b,
                           std::size_t nrhs, std::complex<double>* x, double* s,
                           std::size_t* rank);

// Symmetric tridiagonal eigenproblem. LAPACKE_dstev, LAPACK_COL_MAJOR.
// sub length is k-1, or one 0 when k == 1. ldz is k when want_vec, else 1.
// Eigenvalues come back ascending in diag. The ground vector is the first k
// entries of z.
ssot::ErrorCode stev_f64(double* diag, double* sub, std::size_t k, double* z,
                         bool want_vec);
}}  // namespace cytnx::kernel
