#include "impl/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_handler_api.hpp"
#include "impl/kernel_backend/kernel_family_contract/kernel_family_contract.hpp"
#include "impl/kernel_backend/vendor_dense_host/kernel_dense_blas/kernel_dense_blas.hpp"
#include "impl/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.hpp"
#include "impl/kernel_backend/vendor_host_native/kernel_host_native/kernel_host_native.hpp"
#include <complex>

namespace cytnx {
namespace kernel {
namespace {

bool openblas(const ssot::KernelScheduleSpec& sched) {
  return sched.vendor_kind == ssot::VendorKind::OpenBlas;
}

ssot::ErrorCode gemm_like(const ssot::KernelScheduleSpec& sched,
                          const ssot::OpRequestSpec& req, void* out) {
  if (!out) return ssot::ErrorCode::Invalid;
  const std::size_t m = sched.layout_a.dims[0];
  const std::size_t k = sched.layout_a.dims[1];
  const std::size_t n = sched.layout_b.dims[1];
  if (m == 0 || n == 0 || k == 0) return ssot::ErrorCode::Ok;
  if (!req.a || !req.b) return ssot::ErrorCode::Invalid;
  if (sched.layout_b.dims[0] != k) return ssot::ErrorCode::Extent;

  const KernelFamily family = family_from_vendor(sched.vendor_kind);
  if (family == KernelFamily::DenseBlas && openblas(sched)) {
    if (sched.exec_dtype == ssot::Dtype::Float64) {
      if (n == 1 && sched.alpha == 1.0 && sched.beta == 0.0) {
        return gemv_f64(static_cast<const double*>(req.a),
                        static_cast<const double*>(req.b),
                        static_cast<double*>(out), m, k);
      }
      return gemm_f64(static_cast<const double*>(req.a),
                      static_cast<const double*>(req.b),
                      static_cast<double*>(out), m, n, k, sched.alpha,
                      sched.beta);
    }
    if (sched.exec_dtype == ssot::Dtype::Float32) {
      return gemm_f32(static_cast<const float*>(req.a),
                      static_cast<const float*>(req.b),
                      static_cast<float*>(out), m, n, k,
                      static_cast<float>(sched.alpha),
                      static_cast<float>(sched.beta));
    }
    if (sched.exec_dtype == ssot::Dtype::Complex64) {
      const std::complex<float> alpha{static_cast<float>(sched.alpha), 0.0f};
      const std::complex<float> beta{static_cast<float>(sched.beta), 0.0f};
      return gemm_c64(
          static_cast<const std::complex<float>*>(req.a),
          static_cast<const std::complex<float>*>(req.b),
          static_cast<std::complex<float>*>(out), m, n, k, alpha, beta);
    }
    if (sched.exec_dtype == ssot::Dtype::Complex128) {
      const std::complex<double> alpha{sched.alpha, 0.0};
      const std::complex<double> beta{sched.beta, 0.0};
      return gemm_c128(
          static_cast<const std::complex<double>*>(req.a),
          static_cast<const std::complex<double>*>(req.b),
          static_cast<std::complex<double>*>(out), m, n, k, alpha, beta);
    }
    return ssot::ErrorCode::Dtype;
  }
  if (family == KernelFamily::HostNative &&
      sched.vendor_kind == ssot::VendorKind::HostNative) {
    if (sched.exec_dtype == ssot::Dtype::Int64) {
      return matmul_i64(static_cast<const std::int64_t*>(req.a),
                        static_cast<const std::int64_t*>(req.b),
                        static_cast<std::int64_t*>(out), m, n, k);
    }
    return ssot::ErrorCode::Dtype;
  }
  return ssot::ErrorCode::Internal;
}

}  // namespace

ssot::ErrorCode handle_matmul(const ssot::KernelScheduleSpec& sched,
                              const ssot::OpRequestSpec& req,
                              const ssot::ArenaLease& /*lease*/, void* out) {
  return gemm_like(sched, req, out);
}

ssot::ErrorCode handle_gemm(const ssot::KernelScheduleSpec& sched,
                            const ssot::OpRequestSpec& req,
                            const ssot::ArenaLease& /*lease*/, void* out) {
  return gemm_like(sched, req, out);
}

ssot::ErrorCode handle_det(const ssot::KernelScheduleSpec& sched,
                           const ssot::OpRequestSpec& req,
                           const ssot::ArenaLease& /*lease*/, void* out) {
  if (!openblas(sched)) return ssot::ErrorCode::Internal;
  if (sched.exec_dtype != ssot::Dtype::Float64) return ssot::ErrorCode::Dtype;
  if (!req.a || !out) return ssot::ErrorCode::Invalid;
  const std::size_t n = sched.layout_a.dims[0];
  if (n == 0 || sched.layout_a.dims[1] != n) return ssot::ErrorCode::Extent;
  return det_f64(static_cast<const double*>(req.a), n, static_cast<double*>(out));
}

ssot::ErrorCode handle_invm(const ssot::KernelScheduleSpec& sched,
                            const ssot::OpRequestSpec& req,
                            const ssot::ArenaLease& /*lease*/, void* out) {
  if (!openblas(sched) || !req.a || !out) return ssot::ErrorCode::Invalid;
  const std::size_t n = sched.layout_a.dims[0];
  if (n == 0 || sched.layout_a.dims[1] != n) return ssot::ErrorCode::Extent;
  if (sched.exec_dtype == ssot::Dtype::Float64) {
    return invm_f64(static_cast<const double*>(req.a), n,
                    static_cast<double*>(out));
  }
  if (sched.exec_dtype == ssot::Dtype::Float32) {
    return invm_f32(static_cast<const float*>(req.a), n,
                    static_cast<float*>(out));
  }
  if (sched.exec_dtype == ssot::Dtype::Complex64) {
    return invm_c64(static_cast<const std::complex<float>*>(req.a), n,
                    static_cast<std::complex<float>*>(out));
  }
  if (sched.exec_dtype == ssot::Dtype::Complex128) {
    return invm_c128(static_cast<const std::complex<double>*>(req.a), n,
                     static_cast<std::complex<double>*>(out));
  }
  return ssot::ErrorCode::Dtype;
}

ssot::ErrorCode handle_qr(const ssot::KernelScheduleSpec& sched,
                          const ssot::OpRequestSpec& req,
                          const ssot::ArenaLease& /*lease*/, void* out) {
  if (!openblas(sched) || !req.a || !out || !sched.decomp.r) {
    return ssot::ErrorCode::Invalid;
  }
  const std::size_t m = sched.layout_a.dims[0];
  const std::size_t n = sched.layout_a.dims[1];
  if (m == 0 || n == 0) return ssot::ErrorCode::Extent;
  if (sched.exec_dtype == ssot::Dtype::Float64) {
    return qr_f64(static_cast<const double*>(req.a), m, n,
                  static_cast<double*>(out),
                  static_cast<double*>(sched.decomp.r));
  }
  if (sched.exec_dtype == ssot::Dtype::Float32) {
    return qr_f32(static_cast<const float*>(req.a), m, n,
                  static_cast<float*>(out),
                  static_cast<float*>(sched.decomp.r));
  }
  if (sched.exec_dtype == ssot::Dtype::Complex64) {
    return qr_c64(static_cast<const std::complex<float>*>(req.a), m, n,
                  static_cast<std::complex<float>*>(out),
                  static_cast<std::complex<float>*>(sched.decomp.r));
  }
  if (sched.exec_dtype == ssot::Dtype::Complex128) {
    return qr_c128(static_cast<const std::complex<double>*>(req.a), m, n,
                   static_cast<std::complex<double>*>(out),
                   static_cast<std::complex<double>*>(sched.decomp.r));
  }
  return ssot::ErrorCode::Dtype;
}

ssot::ErrorCode handle_gesvd(const ssot::KernelScheduleSpec& sched,
                             const ssot::OpRequestSpec& req,
                             const ssot::ArenaLease& /*lease*/, void* /*out*/) {
  if (!openblas(sched) || !req.a || !sched.decomp.u || !sched.decomp.s ||
      !sched.decomp.vt) {
    return ssot::ErrorCode::Invalid;
  }
  const std::size_t m = sched.layout_a.dims[0];
  const std::size_t n = sched.layout_a.dims[1];
  if (m == 0 || n == 0) return ssot::ErrorCode::Extent;
  const bool eco = sched.economy;
  if (sched.exec_dtype == ssot::Dtype::Float64) {
    return gesvd_f64(static_cast<const double*>(req.a), m, n,
                     static_cast<double*>(sched.decomp.u),
                     static_cast<double*>(sched.decomp.s),
                     static_cast<double*>(sched.decomp.vt), eco);
  }
  if (sched.exec_dtype == ssot::Dtype::Float32) {
    return gesvd_f32(static_cast<const float*>(req.a), m, n,
                     static_cast<float*>(sched.decomp.u),
                     static_cast<float*>(sched.decomp.s),
                     static_cast<float*>(sched.decomp.vt), eco);
  }
  if (sched.exec_dtype == ssot::Dtype::Complex64) {
    return gesvd_c64(static_cast<const std::complex<float>*>(req.a), m, n,
                     static_cast<std::complex<float>*>(sched.decomp.u),
                     static_cast<float*>(sched.decomp.s),
                     static_cast<std::complex<float>*>(sched.decomp.vt), eco);
  }
  if (sched.exec_dtype == ssot::Dtype::Complex128) {
    return gesvd_c128(static_cast<const std::complex<double>*>(req.a), m, n,
                      static_cast<std::complex<double>*>(sched.decomp.u),
                      static_cast<double*>(sched.decomp.s),
                      static_cast<std::complex<double>*>(sched.decomp.vt), eco);
  }
  return ssot::ErrorCode::Dtype;
}

ssot::ErrorCode handle_svd(const ssot::KernelScheduleSpec& sched,
                           const ssot::OpRequestSpec& req,
                           const ssot::ArenaLease& /*lease*/, void* /*out*/) {
  if (!openblas(sched) || !req.a || !sched.decomp.u || !sched.decomp.s ||
      !sched.decomp.vt) {
    return ssot::ErrorCode::Invalid;
  }
  const std::size_t m = sched.layout_a.dims[0];
  const std::size_t n = sched.layout_a.dims[1];
  if (m == 0 || n == 0) return ssot::ErrorCode::Extent;
  const bool eco = sched.economy;
  if (sched.exec_dtype == ssot::Dtype::Float64) {
    return gesdd_f64(static_cast<const double*>(req.a), m, n,
                     static_cast<double*>(sched.decomp.u),
                     static_cast<double*>(sched.decomp.s),
                     static_cast<double*>(sched.decomp.vt), eco);
  }
  if (sched.exec_dtype == ssot::Dtype::Float32) {
    return gesdd_f32(static_cast<const float*>(req.a), m, n,
                     static_cast<float*>(sched.decomp.u),
                     static_cast<float*>(sched.decomp.s),
                     static_cast<float*>(sched.decomp.vt), eco);
  }
  if (sched.exec_dtype == ssot::Dtype::Complex64) {
    return gesdd_c64(static_cast<const std::complex<float>*>(req.a), m, n,
                     static_cast<std::complex<float>*>(sched.decomp.u),
                     static_cast<float*>(sched.decomp.s),
                     static_cast<std::complex<float>*>(sched.decomp.vt), eco);
  }
  if (sched.exec_dtype == ssot::Dtype::Complex128) {
    return gesdd_c128(static_cast<const std::complex<double>*>(req.a), m, n,
                      static_cast<std::complex<double>*>(sched.decomp.u),
                      static_cast<double*>(sched.decomp.s),
                      static_cast<std::complex<double>*>(sched.decomp.vt), eco);
  }
  return ssot::ErrorCode::Dtype;
}

ssot::ErrorCode handle_eigh(const ssot::KernelScheduleSpec& sched,
                            const ssot::OpRequestSpec& req,
                            const ssot::ArenaLease& /*lease*/, void* out) {
  if (!openblas(sched) || !req.a || !sched.decomp.w) return ssot::ErrorCode::Invalid;
  const std::size_t n = sched.layout_a.dims[0];
  if (n == 0 || sched.layout_a.dims[1] != n) return ssot::ErrorCode::Extent;
  void* v = nullptr;
  if (sched.compute_uv) {
    v = sched.decomp.u ? sched.decomp.u : out;
  }
  if (sched.exec_dtype == ssot::Dtype::Float64) {
    return eigh_f64(static_cast<const double*>(req.a), n,
                    static_cast<double*>(sched.decomp.w),
                    static_cast<double*>(v), sched.compute_uv);
  }
  if (sched.exec_dtype == ssot::Dtype::Float32) {
    return eigh_f32(static_cast<const float*>(req.a), n,
                    static_cast<float*>(sched.decomp.w),
                    static_cast<float*>(v), sched.compute_uv);
  }
  if (sched.exec_dtype == ssot::Dtype::Complex64) {
    return eigh_c64(static_cast<const std::complex<float>*>(req.a), n,
                    static_cast<float*>(sched.decomp.w),
                    static_cast<std::complex<float>*>(v), sched.compute_uv);
  }
  if (sched.exec_dtype == ssot::Dtype::Complex128) {
    return eigh_c128(static_cast<const std::complex<double>*>(req.a), n,
                     static_cast<double*>(sched.decomp.w),
                     static_cast<std::complex<double>*>(v), sched.compute_uv);
  }
  return ssot::ErrorCode::Dtype;
}

ssot::ErrorCode handle_eig(const ssot::KernelScheduleSpec& sched,
                           const ssot::OpRequestSpec& req,
                           const ssot::ArenaLease& /*lease*/, void* out) {
  if (!openblas(sched) || !req.a || !sched.decomp.w) return ssot::ErrorCode::Invalid;
  const std::size_t n = sched.layout_a.dims[0];
  if (n == 0 || sched.layout_a.dims[1] != n) return ssot::ErrorCode::Extent;
  void* v = sched.compute_uv ? (sched.decomp.u ? sched.decomp.u : out) : nullptr;
  if (sched.exec_dtype == ssot::Dtype::Complex64) {
    return eig_c64(static_cast<const std::complex<float>*>(req.a), n,
                   static_cast<std::complex<float>*>(sched.decomp.w),
                   static_cast<std::complex<float>*>(v), sched.compute_uv);
  }
  if (sched.exec_dtype == ssot::Dtype::Complex128) {
    return eig_c128(static_cast<const std::complex<double>*>(req.a), n,
                    static_cast<std::complex<double>*>(sched.decomp.w),
                    static_cast<std::complex<double>*>(v), sched.compute_uv);
  }
  return ssot::ErrorCode::Dtype;
}

ssot::ErrorCode handle_lstsq(const ssot::KernelScheduleSpec& sched,
                             const ssot::OpRequestSpec& req,
                             const ssot::ArenaLease& /*lease*/, void* out) {
  if (!openblas(sched) || !req.a || !req.b || !out || !sched.decomp.s) {
    return ssot::ErrorCode::Invalid;
  }
  const std::size_t m = sched.layout_a.dims[0];
  const std::size_t n = sched.layout_a.dims[1];
  const std::size_t nrhs = sched.layout_b.dims[1] == 0 ? 1 : sched.layout_b.dims[1];
  std::size_t rank = 0;
  if (m == 0 || n == 0) return ssot::ErrorCode::Extent;
  if (sched.exec_dtype == ssot::Dtype::Float64) {
    return lstsq_f64(static_cast<const double*>(req.a), m, n,
                     static_cast<const double*>(req.b), nrhs,
                     static_cast<double*>(out),
                     static_cast<double*>(sched.decomp.s), &rank);
  }
  if (sched.exec_dtype == ssot::Dtype::Float32) {
    return lstsq_f32(static_cast<const float*>(req.a), m, n,
                     static_cast<const float*>(req.b), nrhs,
                     static_cast<float*>(out),
                     static_cast<float*>(sched.decomp.s), &rank);
  }
  if (sched.exec_dtype == ssot::Dtype::Complex64) {
    return lstsq_c64(static_cast<const std::complex<float>*>(req.a), m, n,
                     static_cast<const std::complex<float>*>(req.b), nrhs,
                     static_cast<std::complex<float>*>(out),
                     static_cast<float*>(sched.decomp.s), &rank);
  }
  if (sched.exec_dtype == ssot::Dtype::Complex128) {
    return lstsq_c128(static_cast<const std::complex<double>*>(req.a), m, n,
                      static_cast<const std::complex<double>*>(req.b), nrhs,
                      static_cast<std::complex<double>*>(out),
                      static_cast<double*>(sched.decomp.s), &rank);
  }
  return ssot::ErrorCode::Dtype;
}

ssot::ErrorCode handle_permute(const ssot::KernelScheduleSpec& sched,
                               const ssot::OpRequestSpec& req,
                               const ssot::ArenaLease& /*lease*/, void* out) {
  if (sched.vendor_kind != ssot::VendorKind::HostNative) {
    return ssot::ErrorCode::Internal;
  }
  if (sched.exec_dtype != ssot::Dtype::Float64) return ssot::ErrorCode::Dtype;
  if (!req.a || !out) return ssot::ErrorCode::Invalid;
  std::uint64_t old_shape[ssot::k_rank_n_cap];
  const ssot::RankNLayout& layout = sched.layout_a;
  if (layout.rank == 0 || layout.rank > ssot::k_rank_n_cap) return ssot::ErrorCode::Invalid;
  for (std::uint64_t i = 0; i < layout.rank; ++i) {
    old_shape[i] = layout.dims[layout.invmapper[i]];
  }
  return permute_nd_f64(static_cast<const double*>(req.a),
                        static_cast<double*>(out), old_shape,
                        layout.rank, layout.mapper);
}

ssot::ErrorCode handle_contract(const ssot::KernelScheduleSpec& sched,
                                const ssot::OpRequestSpec& req,
                                const ssot::ArenaLease& /*lease*/, void* out) {
  // Dense pairwise contract lowers to Gemm-shaped m,k,n in modeling.
  return gemm_like(sched, req, out);
}

}  // namespace kernel
}  // namespace cytnx
