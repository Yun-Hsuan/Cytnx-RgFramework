#include "impl/presentation/facade_public_surface/facade_array_factory/facade_array_factory.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
#include "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include <cmath>

namespace cytnx {

UniTensor zeros(const std::vector<std::uint64_t>& shape, ssot::Dtype dtype) {
  UniTensor out;
  out.init(shape, dtype, k_device_cpu, true);
  return out;
}

UniTensor ones(const std::vector<std::uint64_t>& shape, ssot::Dtype dtype) {
  UniTensor out;
  out.init(shape, dtype, k_device_cpu, true);
  if (dtype == ssot::Dtype::Float64) {
    const ssot::ErrorCode code =
        conn_presentation_modeling::adapt_forward_ones(dtype, out.storage(), out.size());
    if (code != ssot::ErrorCode::Ok) throw error("ones rejected the request.");
    return out;
  }
  out.fill(1.0);
  return out;
}

UniTensor eye(std::uint64_t n, ssot::Dtype dtype) {
  UniTensor out;
  out.init({n, n}, dtype, k_device_cpu, true);
  if (dtype == ssot::Dtype::Float64) {
    const ssot::ErrorCode code =
        conn_presentation_modeling::adapt_forward_eye(dtype, out.storage(), n);
    if (code != ssot::ErrorCode::Ok) throw error("eye rejected the request.");
    return out;
  }
  out.fill(0.0);
  for (std::uint64_t i = 0; i < n; ++i) out.set({{static_cast<std::int64_t>(i)}, {static_cast<std::int64_t>(i)}}, 1.0);
  return out;
}

UniTensor identity(std::uint64_t n, ssot::Dtype dtype) { return eye(n, dtype); }

UniTensor arange(double start, double end, double step, ssot::Dtype dtype) {
  if (step == 0.0) throw error("arange step must be nonzero.");
  std::uint64_t count = 0;
  if (step > 0.0) {
    for (double v = start; v < end; v += step) ++count;
  } else {
    for (double v = start; v > end; v += step) ++count;
  }
  UniTensor out;
  out.init({count}, dtype, k_device_cpu, true);
  double v = start;
  for (std::uint64_t i = 0; i < count; ++i) {
    if (dtype == ssot::Dtype::Float64) static_cast<double*>(out.storage())[i] = v;
    else if (dtype == ssot::Dtype::Int64) static_cast<std::int64_t*>(out.storage())[i] = static_cast<std::int64_t>(v);
    else out.set({{static_cast<std::int64_t>(i)}}, v);
    v += step;
  }
  return out;
}

UniTensor linspace(double start, double end, std::uint64_t count, ssot::Dtype dtype) {
  UniTensor out;
  out.init({count}, dtype, k_device_cpu, true);
  if (count == 0) return out;
  if (count == 1) {
    out.set({{0}}, start);
    return out;
  }
  const double step = (end - start) / static_cast<double>(count - 1);
  for (std::uint64_t i = 0; i < count; ++i) {
    out.set({{static_cast<std::int64_t>(i)}}, start + step * static_cast<double>(i));
  }
  if (dtype == ssot::Dtype::Float64) static_cast<double*>(out.storage())[count - 1] = end;
  return out;
}

}  // namespace cytnx
