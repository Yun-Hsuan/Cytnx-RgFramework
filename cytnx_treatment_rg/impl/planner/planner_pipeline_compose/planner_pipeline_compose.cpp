#include "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp"
#include "impl/planner/layout_backend_negotiate/layout_backend_negotiate.hpp"
#include "impl/planner/memory_arena_plan/memory_arena_plan.hpp"
#include "impl/planner/plan_signature_cache/plan_signature_cache.hpp"
#include "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include <cstdint>
#include <cstring>

namespace cytnx { namespace planner {
namespace {

bool is_zero_extent(const ssot::RankNLayout& a, const ssot::RankNLayout& b) {
  return ssot::dim_product(a) == 0 || ssot::dim_product(b) == 0;
}

template <typename Src, typename Dst>
void cast_copy(const Src* src, Dst* dst, std::uint64_t n) {
  for (std::uint64_t i = 0; i < n; ++i) dst[i] = static_cast<Dst>(src[i]);
}

ssot::ErrorCode maybe_promote_operands(ssot::OpRequestSpec* req,
                                       const std::shared_ptr<void>& keep_alive) {
  if (req->dtype_a == req->dtype_out && req->dtype_b == req->dtype_out) {
    return ssot::ErrorCode::Ok;
  }
  if (req->dtype_out != ssot::Dtype::Float64) {
    // Slice-2b only converts into Float64 for mixed float promote-matmul.
    return ssot::ErrorCode::Dtype;
  }
  const std::uint64_t na = ssot::dim_product(req->layout_a);
  const std::uint64_t nb = ssot::dim_product(req->layout_b);
  auto* a64 = static_cast<double*>(
      conn_planner_memory::acquire_scratch(keep_alive, na * sizeof(double)));
  auto* b64 = static_cast<double*>(
      conn_planner_memory::acquire_scratch(keep_alive, nb * sizeof(double)));
  if ((na > 0 && a64 == nullptr) || (nb > 0 && b64 == nullptr)) {
    return ssot::ErrorCode::Internal;
  }
  if (req->dtype_a == ssot::Dtype::Float64) {
    if (na > 0) {
      std::memcpy(a64, req->a, static_cast<std::size_t>(na * sizeof(double)));
    }
  } else if (req->dtype_a == ssot::Dtype::Float32) {
    cast_copy(static_cast<const float*>(req->a), a64, na);
  } else {
    return ssot::ErrorCode::Dtype;
  }
  if (req->dtype_b == ssot::Dtype::Float64) {
    if (nb > 0) {
      std::memcpy(b64, req->b, static_cast<std::size_t>(nb * sizeof(double)));
    }
  } else if (req->dtype_b == ssot::Dtype::Float32) {
    cast_copy(static_cast<const float*>(req->b), b64, nb);
  } else {
    return ssot::ErrorCode::Dtype;
  }
  req->a = a64;
  req->b = b64;
  req->dtype_a = ssot::Dtype::Float64;
  req->dtype_b = ssot::Dtype::Float64;
  return ssot::ErrorCode::Ok;
}

}  // namespace

ssot::ErrorCode run_cold(const ssot::OpRequestSpec& req_in,
                         ssot::ColdPlanResult* out,
                         std::shared_ptr<void>* keep_alive_out) {
  if (!out || !keep_alive_out) return ssot::ErrorCode::Invalid;
  out->req = req_in;
  out->lease = ssot::ArenaLease{};
  out->schedule = ssot::KernelScheduleSpec{};
  keep_alive_out->reset();

  if (!out->req.has_op_kind_seed) return ssot::ErrorCode::Invalid;

  const bool lease_primary = (out->req.nbytes_out != 0);

  if (!lease_primary) {
    ssot::ErrorCode ec = negotiate_dense_blas(&out->req);
    if (ec != ssot::ErrorCode::Ok) return ec;
  }

  ssot::ErrorCode ec = build_arena_plan(out->req, &out->arena);
  if (ec != ssot::ErrorCode::Ok) return ec;
  out->handle = get_or_build(out->req);
  out->schedule.layout_a = out->req.layout_a;
  out->schedule.layout_b = out->req.layout_b;
  out->schedule.layout_out = out->req.layout_out;
  out->schedule.exec_dtype = out->req.dtype_out;
  out->schedule.alpha = 1.0;
  out->schedule.beta = 0.0;
  out->schedule.op_kind = out->req.op_kind_seed;
  ssot::TensorMeta probe{};
  probe.dtype = out->req.dtype_out;
  NegotiateResult row{};
  ec = negotiate_seeded(out->schedule.op_kind, probe, false, &row);
  if (ec != ssot::ErrorCode::Ok) return ec;
  out->schedule.vendor_kind = row.vendor;
  out->schedule.use_blas = row.use_blas;

  *keep_alive_out = conn_planner_memory::create_workspace();

  bool zero_ext = false;
  if (lease_primary) {
    zero_ext = (out->arena.nbytes == 0);
  } else {
    zero_ext = is_zero_extent(out->req.layout_a, out->req.layout_b);
  }

  if (zero_ext) {
    ec = conn_planner_memory::adapt_forward_materialize_zero(
        out->arena, *keep_alive_out, &out->lease);
  } else {
    ec = conn_planner_memory::adapt_forward_materialize(
        out->arena, *keep_alive_out, &out->lease);
  }
  if (ec != ssot::ErrorCode::Ok) return ec;

  if (!zero_ext && !lease_primary) {
    ec = maybe_promote_operands(&out->req, *keep_alive_out);
    if (ec != ssot::ErrorCode::Ok) return ec;
  }
  if (!zero_ext) {
    out->req.out = out->lease.data;
  }
  return ssot::ErrorCode::Ok;
}

void* acquire_scratch(const std::shared_ptr<void>& keep_alive, std::uint64_t nbytes) {
  return conn_planner_memory::acquire_scratch(keep_alive, nbytes);
}
}}  // namespace cytnx::planner
