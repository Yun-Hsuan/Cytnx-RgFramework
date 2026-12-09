#include "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp"
#include "impl/planner/layout_backend_negotiate/layout_backend_negotiate.hpp"
#include "impl/planner/memory_arena_plan/memory_arena_plan.hpp"
#include "impl/planner/plan_signature_cache/plan_signature_cache.hpp"
namespace cytnx { namespace planner {
ssot::ErrorCode run_cold(const ssot::OpRequestSpec& req_in, ColdPlanResult* out) {
  if (!out) return ssot::ErrorCode::Invalid;
  out->req = req_in;
  ssot::ErrorCode ec = negotiate_dense_blas(&out->req);
  if (ec != ssot::ErrorCode::Ok) return ec;
  ec = build_arena_plan(out->req, &out->arena);
  if (ec != ssot::ErrorCode::Ok) return ec;
  out->handle = get_or_build(out->req);
  out->schedule.layout_a = out->req.layout_a;
  out->schedule.layout_b = out->req.layout_b;
  out->schedule.layout_out = out->req.layout_out;
  out->schedule.exec_dtype = out->req.dtype_out;
  out->schedule.use_blas = (out->req.dtype_out == ssot::Dtype::Float64 ||
                            out->req.dtype_out == ssot::Dtype::Float32);
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::planner
