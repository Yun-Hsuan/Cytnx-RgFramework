#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace planner {
inline ssot::ErrorCode negotiate_dense_blas(ssot::OpRequestSpec* req) {
  if (!req) return ssot::ErrorCode::Invalid;
  req->layout_a.row_major = true;
  req->layout_b.row_major = true;
  req->layout_out.row_major = true;
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::planner
