#include "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.hpp"
#include "impl/kernel_backend/kernel_dense_blas/kernel_dense_blas.hpp"
#include "impl/kernel_backend/kernel_host_native/kernel_host_native.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode execute(const ssot::KernelScheduleSpec& sched,
                        const ssot::OpRequestSpec& req,
                        const ssot::ArenaLease& lease) {
  const std::size_t m = sched.layout_a.rows;
  const std::size_t k = sched.layout_a.cols;
  const std::size_t n = sched.layout_b.cols;
  if (m == 0 || n == 0 || k == 0) return ssot::ErrorCode::Ok;
  if (!req.a || !req.b) return ssot::ErrorCode::Invalid;
  void* out = req.out ? req.out : lease.data;
  if (!out) return ssot::ErrorCode::Invalid;
  if (sched.layout_b.rows != k) return ssot::ErrorCode::Extent;
  if (sched.exec_dtype == ssot::Dtype::Float64) {
    return gemm_f64(static_cast<const double*>(req.a),
                    static_cast<const double*>(req.b),
                    static_cast<double*>(out), m, n, k);
  }
  if (sched.exec_dtype == ssot::Dtype::Float32) {
    return gemm_f32(static_cast<const float*>(req.a),
                    static_cast<const float*>(req.b),
                    static_cast<float*>(out), m, n, k);
  }
  if (sched.exec_dtype == ssot::Dtype::Int64) {
    return matmul_i64(static_cast<const std::int64_t*>(req.a),
                      static_cast<const std::int64_t*>(req.b),
                      static_cast<std::int64_t*>(out), m, n, k);
  }
  return ssot::ErrorCode::Dtype;
}
}}  // namespace cytnx::kernel
