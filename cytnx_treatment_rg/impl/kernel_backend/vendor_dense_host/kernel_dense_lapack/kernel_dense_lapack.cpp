#include "impl/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.hpp"
#include <lapacke.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>
namespace cytnx { namespace kernel {
namespace {
template <typename T>
ssot::ErrorCode invm_impl(const T* a, std::size_t n, T* out,
                          lapack_int (*getrf)(int, lapack_int, lapack_int, T*,
                                              lapack_int, lapack_int*),
                          lapack_int (*getri)(int, lapack_int, T*, lapack_int,
                                              const lapack_int*)) {
  if (!a || !out || n == 0) return ssot::ErrorCode::Invalid;
  std::memcpy(out, a, n * n * sizeof(T));
  std::vector<lapack_int> ipiv(n);
  const lapack_int ni = static_cast<lapack_int>(n);
  lapack_int info =
      getrf(LAPACK_COL_MAJOR, ni, ni, out, ni, ipiv.data());
  if (info < 0) return ssot::ErrorCode::Internal;
  if (info > 0) return ssot::ErrorCode::Invalid;
  info = getri(LAPACK_COL_MAJOR, ni, out, ni, ipiv.data());
  if (info != 0) return ssot::ErrorCode::Invalid;
  return ssot::ErrorCode::Ok;
}

template <typename T>
ssot::ErrorCode qr_impl(const T* a, std::size_t m, std::size_t n, T* q, T* r,
                        lapack_int (*gelqf)(int, lapack_int, lapack_int, T*,
                                            lapack_int, T*),
                        lapack_int (*orglq)(int, lapack_int, lapack_int,
                                            lapack_int, T*, lapack_int,
                                            const T*)) {
  if (!a || !q || !r || m == 0 || n == 0) return ssot::ErrorCode::Invalid;
  const std::size_t k = std::min(m, n);
  std::vector<T> work(a, a + m * n);
  std::vector<T> tau(k);
  const lapack_int mi = static_cast<lapack_int>(m);
  const lapack_int ni = static_cast<lapack_int>(n);
  const lapack_int ki = static_cast<lapack_int>(k);
  // Row-major M x N is column-major N x M. gelqf tau is passed through.
  lapack_int info =
      gelqf(LAPACK_COL_MAJOR, ni, mi, work.data(), ni, tau.data());
  if (info != 0) return ssot::ErrorCode::Internal;
  std::memset(r, 0, k * n * sizeof(T));
  for (std::size_t i = 0; i < k; ++i) {
    std::memcpy(r + i * n + i, work.data() + i * n + i, (n - i) * sizeof(T));
  }
  info = orglq(LAPACK_COL_MAJOR, ki, mi, ki, work.data(), ni, tau.data());
  if (info != 0) return ssot::ErrorCode::Internal;
  for (std::size_t i = 0; i < m; ++i) {
    std::memcpy(q + i * k, work.data() + i * n, k * sizeof(T));
  }
  return ssot::ErrorCode::Ok;
}
}  // namespace

ssot::ErrorCode det_f64(const double* a, std::size_t n, double* out_det) {
  if (!a || !out_det || n == 0) return ssot::ErrorCode::Invalid;
  std::vector<double> work(a, a + n * n);
  std::vector<lapack_int> ipiv(n);
  const lapack_int info = LAPACKE_dgetrf(
      LAPACK_COL_MAJOR, static_cast<lapack_int>(n), static_cast<lapack_int>(n),
      work.data(), static_cast<lapack_int>(n), ipiv.data());
  if (info < 0) return ssot::ErrorCode::Internal;
  if (info > 0) {
    *out_det = 0.0;
    return ssot::ErrorCode::Ok;
  }
  double det = 1.0;
  for (std::size_t i = 0; i < n; ++i) {
    det *= work[i * n + i];
    if (ipiv[i] != static_cast<lapack_int>(i + 1)) det = -det;
  }
  *out_det = det;
  return ssot::ErrorCode::Ok;
}

ssot::ErrorCode invm_f64(const double* a, std::size_t n, double* out) {
  return invm_impl<double>(a, n, out, LAPACKE_dgetrf, LAPACKE_dgetri);
}
ssot::ErrorCode invm_f32(const float* a, std::size_t n, float* out) {
  return invm_impl<float>(a, n, out, LAPACKE_sgetrf, LAPACKE_sgetri);
}
ssot::ErrorCode invm_c64(const std::complex<float>* a, std::size_t n,
                         std::complex<float>* out) {
  return invm_impl<lapack_complex_float>(
      reinterpret_cast<const lapack_complex_float*>(a), n,
      reinterpret_cast<lapack_complex_float*>(out), LAPACKE_cgetrf,
      LAPACKE_cgetri);
}
ssot::ErrorCode invm_c128(const std::complex<double>* a, std::size_t n,
                          std::complex<double>* out) {
  return invm_impl<lapack_complex_double>(
      reinterpret_cast<const lapack_complex_double*>(a), n,
      reinterpret_cast<lapack_complex_double*>(out), LAPACKE_zgetrf,
      LAPACKE_zgetri);
}

ssot::ErrorCode qr_f64(const double* a, std::size_t m, std::size_t n, double* q,
                       double* r) {
  return qr_impl<double>(a, m, n, q, r, LAPACKE_dgelqf, LAPACKE_dorglq);
}
ssot::ErrorCode qr_f32(const float* a, std::size_t m, std::size_t n, float* q,
                       float* r) {
  return qr_impl<float>(a, m, n, q, r, LAPACKE_sgelqf, LAPACKE_sorglq);
}
ssot::ErrorCode qr_c64(const std::complex<float>* a, std::size_t m, std::size_t n,
                       std::complex<float>* q, std::complex<float>* r) {
  return qr_impl<lapack_complex_float>(
      reinterpret_cast<const lapack_complex_float*>(a), m, n,
      reinterpret_cast<lapack_complex_float*>(q),
      reinterpret_cast<lapack_complex_float*>(r), LAPACKE_cgelqf,
      LAPACKE_cunglq);
}
ssot::ErrorCode qr_c128(const std::complex<double>* a, std::size_t m,
                        std::size_t n, std::complex<double>* q,
                        std::complex<double>* r) {
  return qr_impl<lapack_complex_double>(
      reinterpret_cast<const lapack_complex_double*>(a), m, n,
      reinterpret_cast<lapack_complex_double*>(q),
      reinterpret_cast<lapack_complex_double*>(r), LAPACKE_zgelqf,
      LAPACKE_zunglq);
}

namespace {
char svd_job(bool economy) { return economy ? 'S' : 'A'; }

template <typename T, typename S>
ssot::ErrorCode gesvd_impl(
    const T* a, std::size_t m, std::size_t n, T* u, S* s, T* vt, bool economy,
    lapack_int (*fn)(int, char, char, lapack_int, lapack_int, T*, lapack_int,
                     S*, T*, lapack_int, T*, lapack_int, S*)) {
  if (!a || !s || m == 0 || n == 0) return ssot::ErrorCode::Invalid;
  const std::size_t k = std::min(m, n);
  if (!u || !vt) return ssot::ErrorCode::Invalid;
  std::vector<T> work(a, a + m * n);
  const lapack_int mi = static_cast<lapack_int>(m);
  const lapack_int ni = static_cast<lapack_int>(n);
  const char job = svd_job(economy);
  // COL_MAJOR (N, M): first factor pointer is vT, second is U.
  const lapack_int ld_vt = ni;
  const lapack_int ld_u = economy ? static_cast<lapack_int>(k) : mi;
  std::vector<S> superb(k);
  const lapack_int info =
      fn(LAPACK_COL_MAJOR, job, job, ni, mi, work.data(), ni, s, vt, ld_vt, u,
         ld_u, superb.data());
  if (info != 0) return ssot::ErrorCode::Internal;
  return ssot::ErrorCode::Ok;
}

template <typename T, typename S>
ssot::ErrorCode gesdd_impl(
    const T* a, std::size_t m, std::size_t n, T* u, S* s, T* vt, bool economy,
    lapack_int (*fn)(int, char, lapack_int, lapack_int, T*, lapack_int, S*, T*,
                     lapack_int, T*, lapack_int)) {
  if (!a || !s || !u || !vt || m == 0 || n == 0) return ssot::ErrorCode::Invalid;
  std::vector<T> work(a, a + m * n);
  const lapack_int mi = static_cast<lapack_int>(m);
  const lapack_int ni = static_cast<lapack_int>(n);
  const std::size_t kk = std::min(m, n);
  const char job = svd_job(economy);
  const lapack_int ld_vt = ni;
  const lapack_int ld_u = economy ? static_cast<lapack_int>(kk) : mi;
  const lapack_int info =
      fn(LAPACK_COL_MAJOR, job, ni, mi, work.data(), ni, s, vt, ld_vt, u, ld_u);
  if (info != 0) return ssot::ErrorCode::Internal;
  return ssot::ErrorCode::Ok;
}
}  // namespace

ssot::ErrorCode gesvd_f64(const double* a, std::size_t m, std::size_t n,
                          double* u, double* s, double* vt, bool economy) {
  return gesvd_impl<double, double>(a, m, n, u, s, vt, economy, LAPACKE_dgesvd);
}
ssot::ErrorCode gesvd_f32(const float* a, std::size_t m, std::size_t n, float* u,
                          float* s, float* vt, bool economy) {
  return gesvd_impl<float, float>(a, m, n, u, s, vt, economy, LAPACKE_sgesvd);
}
ssot::ErrorCode gesvd_c64(const std::complex<float>* a, std::size_t m,
                          std::size_t n, std::complex<float>* u, float* s,
                          std::complex<float>* vt, bool economy) {
  return gesvd_impl<lapack_complex_float, float>(
      reinterpret_cast<const lapack_complex_float*>(a), m, n,
      reinterpret_cast<lapack_complex_float*>(u), s,
      reinterpret_cast<lapack_complex_float*>(vt), economy, LAPACKE_cgesvd);
}
ssot::ErrorCode gesvd_c128(const std::complex<double>* a, std::size_t m,
                           std::size_t n, std::complex<double>* u, double* s,
                           std::complex<double>* vt, bool economy) {
  return gesvd_impl<lapack_complex_double, double>(
      reinterpret_cast<const lapack_complex_double*>(a), m, n,
      reinterpret_cast<lapack_complex_double*>(u), s,
      reinterpret_cast<lapack_complex_double*>(vt), economy, LAPACKE_zgesvd);
}

ssot::ErrorCode gesdd_f64(const double* a, std::size_t m, std::size_t n,
                          double* u, double* s, double* vt, bool economy) {
  return gesdd_impl<double, double>(a, m, n, u, s, vt, economy, LAPACKE_dgesdd);
}
ssot::ErrorCode gesdd_f32(const float* a, std::size_t m, std::size_t n, float* u,
                          float* s, float* vt, bool economy) {
  return gesdd_impl<float, float>(a, m, n, u, s, vt, economy, LAPACKE_sgesdd);
}
ssot::ErrorCode gesdd_c64(const std::complex<float>* a, std::size_t m,
                          std::size_t n, std::complex<float>* u, float* s,
                          std::complex<float>* vt, bool economy) {
  return gesdd_impl<lapack_complex_float, float>(
      reinterpret_cast<const lapack_complex_float*>(a), m, n,
      reinterpret_cast<lapack_complex_float*>(u), s,
      reinterpret_cast<lapack_complex_float*>(vt), economy, LAPACKE_cgesdd);
}
ssot::ErrorCode gesdd_c128(const std::complex<double>* a, std::size_t m,
                           std::size_t n, std::complex<double>* u, double* s,
                           std::complex<double>* vt, bool economy) {
  return gesdd_impl<lapack_complex_double, double>(
      reinterpret_cast<const lapack_complex_double*>(a), m, n,
      reinterpret_cast<lapack_complex_double*>(u), s,
      reinterpret_cast<lapack_complex_double*>(vt), economy, LAPACKE_zgesdd);
}

namespace {
template <typename T, typename W>
ssot::ErrorCode eigh_impl(const T* a, std::size_t n, W* w, T* v, bool compute_v,
                          lapack_int (*fn)(int, char, char, lapack_int, T*,
                                           lapack_int, W*)) {
  if (!a || !w || n == 0) return ssot::ErrorCode::Invalid;
  if (compute_v && !v) return ssot::ErrorCode::Invalid;
  std::vector<T> work(a, a + n * n);
  const char job = compute_v ? 'V' : 'N';
  const lapack_int ni = static_cast<lapack_int>(n);
  const lapack_int info =
      fn(LAPACK_COL_MAJOR, job, 'U', ni, work.data(), ni, w);
  if (info != 0) return ssot::ErrorCode::Internal;
  if (compute_v) std::memcpy(v, work.data(), n * n * sizeof(T));
  return ssot::ErrorCode::Ok;
}
}  // namespace

ssot::ErrorCode eigh_f64(const double* a, std::size_t n, double* w, double* v,
                         bool compute_v) {
  return eigh_impl<double, double>(a, n, w, v, compute_v, LAPACKE_dsyev);
}
ssot::ErrorCode eigh_f32(const float* a, std::size_t n, float* w, float* v,
                         bool compute_v) {
  return eigh_impl<float, float>(a, n, w, v, compute_v, LAPACKE_ssyev);
}
ssot::ErrorCode eigh_c64(const std::complex<float>* a, std::size_t n, float* w,
                         std::complex<float>* v, bool compute_v) {
  return eigh_impl<lapack_complex_float, float>(
      reinterpret_cast<const lapack_complex_float*>(a), n, w,
      reinterpret_cast<lapack_complex_float*>(v), compute_v, LAPACKE_cheev);
}
ssot::ErrorCode eigh_c128(const std::complex<double>* a, std::size_t n, double* w,
                          std::complex<double>* v, bool compute_v) {
  return eigh_impl<lapack_complex_double, double>(
      reinterpret_cast<const lapack_complex_double*>(a), n, w,
      reinterpret_cast<lapack_complex_double*>(v), compute_v, LAPACKE_zheev);
}

namespace {
template <typename T>
ssot::ErrorCode eig_impl(const T* a, std::size_t n, T* w, T* v, bool compute_v,
                         lapack_int (*fn)(int, char, char, lapack_int, T*,
                                          lapack_int, T*, T*, lapack_int, T*,
                                          lapack_int)) {
  if (!a || !w || n == 0) return ssot::ErrorCode::Invalid;
  if (compute_v && !v) return ssot::ErrorCode::Invalid;
  std::vector<T> work(a, a + n * n);
  const lapack_int ni = static_cast<lapack_int>(n);
  const char jobvl = compute_v ? 'V' : 'N';
  T* vl = compute_v ? v : nullptr;
  const lapack_int info =
      fn(LAPACK_COL_MAJOR, jobvl, 'N', ni, work.data(), ni, w, vl, ni, nullptr,
         1);
  if (info != 0) return ssot::ErrorCode::Internal;
  return ssot::ErrorCode::Ok;
}
}  // namespace

ssot::ErrorCode eig_c64(const std::complex<float>* a, std::size_t n,
                        std::complex<float>* w, std::complex<float>* v,
                        bool compute_v) {
  return eig_impl<lapack_complex_float>(
      reinterpret_cast<const lapack_complex_float*>(a), n,
      reinterpret_cast<lapack_complex_float*>(w),
      reinterpret_cast<lapack_complex_float*>(v), compute_v, LAPACKE_cgeev);
}
ssot::ErrorCode eig_c128(const std::complex<double>* a, std::size_t n,
                         std::complex<double>* w, std::complex<double>* v,
                         bool compute_v) {
  return eig_impl<lapack_complex_double>(
      reinterpret_cast<const lapack_complex_double*>(a), n,
      reinterpret_cast<lapack_complex_double*>(w),
      reinterpret_cast<lapack_complex_double*>(v), compute_v, LAPACKE_zgeev);
}

namespace {
template <typename T, typename S>
ssot::ErrorCode lstsq_impl(
    const T* a, std::size_t m, std::size_t n, const T* b, std::size_t nrhs, T* x,
    S* s, std::size_t* rank,
    lapack_int (*fn)(int, lapack_int, lapack_int, lapack_int, T*, lapack_int, T*,
                     lapack_int, S*, S, lapack_int*)) {
  if (!a || !b || !x || !s || !rank || m == 0 || n == 0 || nrhs == 0) {
    return ssot::ErrorCode::Invalid;
  }
  const std::size_t maxmn = std::max(m, n);
  std::vector<T> aw(a, a + m * n);
  std::vector<T> bw(maxmn * nrhs);
  std::memset(bw.data(), 0, maxmn * nrhs * sizeof(T));
  for (std::size_t j = 0; j < nrhs; ++j) {
    for (std::size_t i = 0; i < m; ++i) bw[i * nrhs + j] = b[i * nrhs + j];
  }
  lapack_int rnk = 0;
  const S rcond = static_cast<S>(-1);
  const lapack_int info =
      fn(LAPACK_ROW_MAJOR, static_cast<lapack_int>(m),
         static_cast<lapack_int>(n), static_cast<lapack_int>(nrhs), aw.data(),
         static_cast<lapack_int>(n), bw.data(), static_cast<lapack_int>(nrhs), s,
         rcond, &rnk);
  if (info != 0) return ssot::ErrorCode::Internal;
  *rank = static_cast<std::size_t>(rnk);
  for (std::size_t j = 0; j < nrhs; ++j) {
    for (std::size_t i = 0; i < n; ++i) x[i * nrhs + j] = bw[i * nrhs + j];
  }
  return ssot::ErrorCode::Ok;
}
}  // namespace

ssot::ErrorCode lstsq_f64(const double* a, std::size_t m, std::size_t n,
                          const double* b, std::size_t nrhs, double* x,
                          double* s, std::size_t* rank) {
  return lstsq_impl<double, double>(a, m, n, b, nrhs, x, s, rank,
                                    LAPACKE_dgelsd);
}
ssot::ErrorCode lstsq_f32(const float* a, std::size_t m, std::size_t n,
                          const float* b, std::size_t nrhs, float* x, float* s,
                          std::size_t* rank) {
  return lstsq_impl<float, float>(a, m, n, b, nrhs, x, s, rank, LAPACKE_sgelsd);
}
ssot::ErrorCode lstsq_c64(const std::complex<float>* a, std::size_t m,
                          std::size_t n, const std::complex<float>* b,
                          std::size_t nrhs, std::complex<float>* x, float* s,
                          std::size_t* rank) {
  return lstsq_impl<lapack_complex_float, float>(
      reinterpret_cast<const lapack_complex_float*>(a), m, n,
      reinterpret_cast<const lapack_complex_float*>(b), nrhs,
      reinterpret_cast<lapack_complex_float*>(x), s, rank, LAPACKE_cgelsd);
}
ssot::ErrorCode lstsq_c128(const std::complex<double>* a, std::size_t m,
                           std::size_t n, const std::complex<double>* b,
                           std::size_t nrhs, std::complex<double>* x, double* s,
                           std::size_t* rank) {
  return lstsq_impl<lapack_complex_double, double>(
      reinterpret_cast<const lapack_complex_double*>(a), m, n,
      reinterpret_cast<const lapack_complex_double*>(b), nrhs,
      reinterpret_cast<lapack_complex_double*>(x), s, rank, LAPACKE_zgelsd);
}

ssot::ErrorCode stev_f64(double* diag, double* sub, std::size_t k, double* z,
                         bool want_vec) {
  if (diag == nullptr || sub == nullptr || z == nullptr || k == 0) {
    return ssot::ErrorCode::Invalid;
  }
  const lapack_int n = static_cast<lapack_int>(k);
  const lapack_int ldz = want_vec ? n : 1;
  const char job = want_vec ? 'V' : 'N';
  const lapack_int info =
      LAPACKE_dstev(LAPACK_COL_MAJOR, job, n, diag, sub, z, ldz);
  if (info != 0) return ssot::ErrorCode::Internal;
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::kernel
