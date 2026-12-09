#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace planner {
inline std::uint64_t nbytes_of(ssot::LayoutDesc layout, ssot::Dtype dt) {
  std::uint64_t elem = 8;
  if (dt == ssot::Dtype::Float32 || dt == ssot::Dtype::Int32) elem = 4;
  if (dt == ssot::Dtype::Complex64) elem = 8;
  if (dt == ssot::Dtype::Complex128) elem = 16;
  return layout.rows * layout.cols * elem;
}
inline ssot::ErrorCode build_arena_plan(const ssot::OpRequestSpec& req,
                                        ssot::MemoryArenaPlan* plan) {
  if (!plan) return ssot::ErrorCode::Invalid;
  plan->out_layout = req.layout_out;
  plan->out_dtype = req.dtype_out;
  plan->nbytes = nbytes_of(req.layout_out, req.dtype_out);
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::planner
