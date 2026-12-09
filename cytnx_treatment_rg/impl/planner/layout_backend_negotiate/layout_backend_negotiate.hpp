#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace planner {

// Matmul Slice-2 policy (control layer VendorKind selection):
//   F32/F64 -> OpenBlas vendor subplane
//   I64     -> HostNative vendor subplane
inline ssot::VendorKind select_vendor_kind(ssot::Dtype dtype_out) {
  if (dtype_out == ssot::Dtype::Float64 || dtype_out == ssot::Dtype::Float32 ||
      dtype_out == ssot::Dtype::Complex64 ||
      dtype_out == ssot::Dtype::Complex128) {
    return ssot::VendorKind::OpenBlas;
  }
  return ssot::VendorKind::HostNative;
}

inline ssot::ErrorCode negotiate_dense_blas(ssot::OpRequestSpec* req) {
  if (!req) return ssot::ErrorCode::Invalid;
  req->layout_a.row_major = true;
  req->layout_b.row_major = true;
  req->layout_out.row_major = true;
  return ssot::ErrorCode::Ok;
}

}}  // namespace cytnx::planner
