#pragma once
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {

// Slice-2b Matmul subset locked to baseline Type.type_promote spirit for
// {Float32, Float64, Int64}. Complex/Bool deferred.
inline ssot::Dtype promote(ssot::Dtype a, ssot::Dtype b) {
  if (a == b) return a;
  const bool a_f64 = (a == ssot::Dtype::Float64);
  const bool b_f64 = (b == ssot::Dtype::Float64);
  const bool a_f32 = (a == ssot::Dtype::Float32);
  const bool b_f32 = (b == ssot::Dtype::Float32);
  if ((a_f32 && b_f64) || (a_f64 && b_f32) || a_f64 || b_f64) {
    return ssot::Dtype::Float64;
  }
  if (a_f32 || b_f32) return ssot::Dtype::Float32;
  if (a == ssot::Dtype::Int64 || b == ssot::Dtype::Int64) return ssot::Dtype::Int64;
  return a;
}

inline ssot::ErrorCode resolve_out(ssot::Dtype a, ssot::Dtype b, ssot::Dtype* out) {
  if (!out) return ssot::ErrorCode::Invalid;
  *out = promote(a, b);
  return ssot::ErrorCode::Ok;
}

}}  // namespace cytnx::modeling
