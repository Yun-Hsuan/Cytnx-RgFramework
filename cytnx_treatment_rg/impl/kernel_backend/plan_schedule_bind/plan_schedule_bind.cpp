#include "impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.hpp"
namespace cytnx { namespace kernel {
namespace {
ssot::VendorKind vendor_from_dtype(ssot::Dtype dtype_out) {
  if (dtype_out == ssot::Dtype::Float64 || dtype_out == ssot::Dtype::Float32 ||
      dtype_out == ssot::Dtype::Complex64 ||
      dtype_out == ssot::Dtype::Complex128) {
    return ssot::VendorKind::OpenBlas;
  }
  return ssot::VendorKind::HostNative;
}
}  // namespace

ssot::ErrorCode bind_schedule(const ssot::OpRequestSpec& req,
                              ssot::KernelScheduleSpec* out,
                              const ssot::KernelScheduleSpec* cold_sched) {
  if (!out) return ssot::ErrorCode::Invalid;
  out->layout_a = req.layout_a;
  out->layout_b = req.layout_b;
  out->layout_out = req.layout_out;
  out->exec_dtype = req.dtype_out;
  if (cold_sched) {
    out->vendor_kind = cold_sched->vendor_kind;
    out->op_kind = cold_sched->op_kind;
    out->alpha = cold_sched->alpha;
    out->beta = cold_sched->beta;
    out->compute_uv = cold_sched->compute_uv;
    out->economy = cold_sched->economy;
    out->decomp = cold_sched->decomp;
  } else {
    out->vendor_kind = vendor_from_dtype(req.dtype_out);
    out->op_kind = ssot::OpKind::Matmul;
    out->alpha = 1.0;
    out->beta = 0.0;
    out->compute_uv = false;
    out->economy = false;
    out->decomp = ssot::DecompBufferSpec{};
  }
  out->use_blas = (out->vendor_kind == ssot::VendorKind::OpenBlas);
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::kernel
