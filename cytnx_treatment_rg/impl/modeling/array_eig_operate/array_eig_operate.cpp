#include "impl/modeling/array_eig_operate/array_eig_operate.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include <cstdint>
namespace cytnx { namespace modeling {
namespace {
struct Hold {
  std::shared_ptr<void> cold;
  std::vector<std::uint8_t> a_c;
  std::uint8_t* buf = nullptr;
};
}  // namespace
EigOwnedResult eig_owned(const ssot::OpRequestSpec& req_in, bool compute_v) {
  EigOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  ssot::OpRequestSpec req = req_in;
  if (!req.a || req.layout_a.dims[0] == 0 || req.layout_a.dims[0] != req.layout_a.dims[1]) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }
  const std::size_t n = req.layout_a.dims[0];
  auto hold = std::make_shared<Hold>();
  ssot::Dtype exec = req.dtype_a;
  if (req.dtype_a == ssot::Dtype::Float32) {
    exec = ssot::Dtype::Complex64;
    hold->a_c.resize(n * n * 8);
    auto* src = static_cast<const float*>(req.a);
    auto* dst = reinterpret_cast<std::complex<float>*>(hold->a_c.data());
    for (std::size_t i = 0; i < n * n; ++i) dst[i] = std::complex<float>(src[i], 0.f);
    req.a = hold->a_c.data();
  } else if (req.dtype_a == ssot::Dtype::Float64) {
    exec = ssot::Dtype::Complex128;
    hold->a_c.resize(n * n * 16);
    auto* src = static_cast<const double*>(req.a);
    auto* dst = reinterpret_cast<std::complex<double>*>(hold->a_c.data());
    for (std::size_t i = 0; i < n * n; ++i) dst[i] = std::complex<double>(src[i], 0.0);
    req.a = hold->a_c.data();
  } else if (req.dtype_a != ssot::Dtype::Complex64 && req.dtype_a != ssot::Dtype::Complex128) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  req.dtype_a = exec; req.dtype_b = exec; req.dtype_out = exec;
  req.layout_b = req.layout_a; req.b = req.a; req.layout_out = req.layout_a;
  ssot::ColdPlanResult cold{};
  std::shared_ptr<void> cold_keep;
  req.has_op_kind_seed = true;
  req.op_kind_seed = ssot::OpKind::Eig;
  out.code = conn_modeling_planner::adapt_forward_cold(req, &cold, &cold_keep);
  if (out.code != ssot::ErrorCode::Ok) return out;
  hold->cold = cold_keep;
  const std::size_t ec = (exec == ssot::Dtype::Complex64) ? 8 : 16;
  hold->buf = static_cast<std::uint8_t*>(conn_modeling_planner::acquire_scratch(hold->cold, n * ec + (compute_v ? n * n * ec : 0)));
  if (hold->buf == nullptr && (n * ec + (compute_v ? n * n * ec : 0)) > 0) { out.code = ssot::ErrorCode::Internal; return out; }
  out.keep_alive = hold;
  cold.schedule.op_kind = ssot::OpKind::Eig;
  cold.schedule.use_blas = true;
  cold.schedule.exec_dtype = exec;
  cold.schedule.compute_uv = compute_v;
  cold.schedule.decomp.w = hold->buf;
  cold.schedule.decomp.u = compute_v ? hold->buf + n * ec : nullptr;
  out.w = ssot::DenseBufferView{exec, ssot::contiguous_rank2(1, n),
    ssot::BufferHandle{cold.lease.id, cold.schedule.decomp.w, n * ec}};
  if (compute_v) {
    out.v = ssot::DenseBufferView{exec, ssot::contiguous_rank2(n, n),
      ssot::BufferHandle{cold.lease.id, cold.schedule.decomp.u, n * n * ec}};
  }
  out.code = conn_modeling_backend::adapt_forward_hot(cold.req, cold.lease, cold.schedule);
  return out;
}
}}  // namespace cytnx::modeling
