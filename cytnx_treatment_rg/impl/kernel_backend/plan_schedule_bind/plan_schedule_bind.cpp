#include "impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode bind_schedule(const ssot::OpRequestSpec& req,
                              ssot::KernelScheduleSpec* out) {
  if (!out) return ssot::ErrorCode::Invalid;
  out->layout_a = req.layout_a;
  out->layout_b = req.layout_b;
  out->layout_out = req.layout_out;
  out->exec_dtype = req.dtype_out;
  out->use_blas = (req.dtype_out == ssot::Dtype::Float64 ||
                   req.dtype_out == ssot::Dtype::Float32);
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::kernel
