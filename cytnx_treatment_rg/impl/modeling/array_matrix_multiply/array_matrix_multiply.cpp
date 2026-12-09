#include "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
#include "impl/modeling/dtype_promote_resolve/dtype_promote_resolve.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_memory_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
#include "impl/memory_layout/layout_format_contract/layout_format_contract.hpp"
#include <cstdint>
#include <cstring>

namespace cytnx { namespace modeling {
namespace {

bool is_zero_extent(const ssot::LayoutDesc& a, const ssot::LayoutDesc& b) {
  return a.rows == 0 || a.cols == 0 || b.rows == 0 || b.cols == 0;
}

template <typename Src, typename Dst>
void cast_copy(const Src* src, Dst* dst, std::uint64_t n) {
  for (std::uint64_t i = 0; i < n; ++i) dst[i] = static_cast<Dst>(src[i]);
}

ssot::ErrorCode maybe_promote_operands(ssot::OpRequestSpec* req,
                                       memory::WorkspacePool& pool,
                                       const void** a_exec,
                                       const void** b_exec) {
  *a_exec = req->a;
  *b_exec = req->b;
  if (req->dtype_a == req->dtype_out && req->dtype_b == req->dtype_out) {
    return ssot::ErrorCode::Ok;
  }
  if (req->dtype_out != ssot::Dtype::Float64) {
    // Slice-2b only converts into Float64 for mixed float promote-matmul.
    return ssot::ErrorCode::Dtype;
  }
  const std::uint64_t na = req->layout_a.rows * req->layout_a.cols;
  const std::uint64_t nb = req->layout_b.rows * req->layout_b.cols;
  auto* a64 = static_cast<double*>(pool.acquire(na * sizeof(double)));
  auto* b64 = static_cast<double*>(pool.acquire(nb * sizeof(double)));
  if ((na > 0 && a64 == nullptr) || (nb > 0 && b64 == nullptr)) {
    return ssot::ErrorCode::Internal;
  }
  if (req->dtype_a == ssot::Dtype::Float64) {
    if (na > 0) std::memcpy(a64, req->a, static_cast<std::size_t>(na * sizeof(double)));
  } else if (req->dtype_a == ssot::Dtype::Float32) {
    cast_copy(static_cast<const float*>(req->a), a64, na);
  } else {
    return ssot::ErrorCode::Dtype;
  }
  if (req->dtype_b == ssot::Dtype::Float64) {
    if (nb > 0) std::memcpy(b64, req->b, static_cast<std::size_t>(nb * sizeof(double)));
  } else if (req->dtype_b == ssot::Dtype::Float32) {
    cast_copy(static_cast<const float*>(req->b), b64, nb);
  } else {
    return ssot::ErrorCode::Dtype;
  }
  *a_exec = a64;
  *b_exec = b64;
  req->dtype_a = ssot::Dtype::Float64;
  req->dtype_b = ssot::Dtype::Float64;
  return ssot::ErrorCode::Ok;
}

MatmulOwnedResult run_owned(const ssot::OpRequestSpec& req_in) {
  MatmulOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  out.view = ssot::DenseBufferView{};

  auto pool = std::make_shared<memory::WorkspacePool>();
  out.keep_alive = pool;

  ssot::OpRequestSpec req = req_in;
  out.code = resolve_out(req.dtype_a, req.dtype_b, &req.dtype_out);
  if (out.code != ssot::ErrorCode::Ok) return out;
  if (req.layout_a.cols != req.layout_b.rows) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }
  req.layout_out.rows = req.layout_a.rows;
  req.layout_out.cols = req.layout_b.cols;
  req.layout_out.row_major = true;

  planner::ColdPlanResult cold{};
  out.code = conn_modeling_planner::adapt_forward_cold(req, &cold);
  if (out.code != ssot::ErrorCode::Ok) return out;

  ssot::ArenaLease lease{};
  const bool zero_ext = is_zero_extent(cold.req.layout_a, cold.req.layout_b);
  if (zero_ext) {
    out.code = conn_planner_memory::adapt_forward_materialize_zero(
        cold.arena, *pool, &lease);
  } else {
    out.code = conn_planner_memory::adapt_forward_materialize(
        cold.arena, *pool, &lease);
  }
  if (out.code != ssot::ErrorCode::Ok) return out;
  lease = conn_memory_backend::adapt_forward_lease(lease);

  out.view.dtype = cold.req.dtype_out;
  out.view.layout = cold.req.layout_out;
  out.view.buffer = ssot::buffer_from_lease(lease);

  if (zero_ext) {
    out.code = ssot::ErrorCode::Ok;
    return out;
  }

  const void* a_exec = nullptr;
  const void* b_exec = nullptr;
  out.code = maybe_promote_operands(&cold.req, *pool, &a_exec, &b_exec);
  if (out.code != ssot::ErrorCode::Ok) return out;
  cold.req.a = a_exec;
  cold.req.b = b_exec;
  cold.req.out = lease.data;
  out.code = conn_modeling_backend::adapt_forward_hot(cold.req, lease);
  return out;
}

}  // namespace

ssot::ErrorCode matmul(const ssot::OpRequestSpec& req_in) {
  MatmulOwnedResult owned = run_owned(req_in);
  if (owned.code != ssot::ErrorCode::Ok) return owned.code;
  if (req_in.out != nullptr && owned.view.buffer.data != nullptr &&
      owned.view.buffer.nbytes > 0) {
    std::memcpy(req_in.out, owned.view.buffer.data,
                static_cast<std::size_t>(owned.view.buffer.nbytes));
  }
  return owned.code;
}

MatmulOwnedResult matmul_owned(const ssot::OpRequestSpec& req) {
  return run_owned(req);
}

}}  // namespace cytnx::modeling
