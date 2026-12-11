#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
namespace cytnx { namespace planner {
inline ssot::ErrorCode build_arena_plan(const ssot::OpRequestSpec& req,
                                        ssot::MemoryArenaPlan* plan) {
  if (!plan) return ssot::ErrorCode::Invalid;
  plan->out_layout = req.layout_out;
  plan->out_dtype = req.dtype_out;
  if (req.nbytes_out != 0) {
    plan->nbytes = req.nbytes_out;
  } else {
    std::uint64_t nbytes = 0;
    const ssot::ErrorCode ec = ssot::dense_byte_count(req.layout_out, req.dtype_out, &nbytes);
    if (ec != ssot::ErrorCode::Ok) return ec;
    plan->nbytes = nbytes;
  }
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::planner
