#include "impl/presentation/facade_public_surface/facade_unitensor_factory/facade_unitensor_factory.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
#include "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"

namespace cytnx {

namespace {

void attach_labels(UniTensor& out, const std::vector<std::string>& labels) {
  if (labels.empty()) return;
  out.set_labels(labels);
}

}  // namespace

UniTensor UniTensor::zeros(const std::vector<std::uint64_t>& shape,
                           const std::vector<std::string>& labels, ssot::Dtype dtype) {
  UniTensor out;
  out.init(shape, dtype, k_device_cpu, true);
  attach_labels(out, labels);
  return out;
}

UniTensor UniTensor::ones(const std::vector<std::uint64_t>& shape,
                          const std::vector<std::string>& labels, ssot::Dtype dtype) {
  UniTensor out;
  out.init(shape, dtype, k_device_cpu, true);
  if (dtype == ssot::Dtype::Float64) {
    const ssot::ErrorCode code =
        conn_presentation_modeling::adapt_forward_ones(dtype, out.storage(), out.size());
    if (code != ssot::ErrorCode::Ok) throw error("ones rejected the request.");
  } else {
    out.fill(1.0);
  }
  attach_labels(out, labels);
  return out;
}

UniTensor UniTensor::identity(std::uint64_t dim, bool is_diag, ssot::Dtype dtype) {
  UniTensor out;
  if (is_diag) {
    std::vector<Bond> bonds = {Bond(dim), Bond(dim)};
    out.init(bonds, {}, 1, dtype, k_device_cpu, true, "");
    out.fill(1.0);
    return out;
  }
  out.init({dim, dim}, dtype, k_device_cpu, true);
  if (dtype == ssot::Dtype::Float64) {
    const ssot::ErrorCode code =
        conn_presentation_modeling::adapt_forward_eye(dtype, out.storage(), dim);
    if (code != ssot::ErrorCode::Ok) throw error("identity rejected the request.");
    return out;
  }
  out.fill(0.0);
  for (std::uint64_t i = 0; i < dim; ++i) {
    out.set({{static_cast<std::int64_t>(i)}, {static_cast<std::int64_t>(i)}}, 1.0);
  }
  return out;
}

UniTensor UniTensor::eye(std::uint64_t dim, bool is_diag, ssot::Dtype dtype) {
  return identity(dim, is_diag, dtype);
}

UniTensor UniTensor::arange(double count, ssot::Dtype dtype) {
  return arange(0.0, count, 1.0, dtype);
}

UniTensor UniTensor::arange(double start, double end, double step, ssot::Dtype dtype) {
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

UniTensor UniTensor::linspace(double start, double end, std::uint64_t count, ssot::Dtype dtype) {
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

UniTensor UniTensor::normal(const std::vector<std::uint64_t>& shape, double mean, double stddev,
                            std::uint64_t seed, const std::vector<std::string>& labels,
                            ssot::Dtype dtype) {
  UniTensor out;
  out.init(shape, dtype, k_device_cpu, true);
  const ssot::ErrorCode code = conn_presentation_modeling::adapt_forward_normal(
      dtype, out.storage(), out.size(), mean, stddev, seed);
  if (code != ssot::ErrorCode::Ok) throw error("normal is defined for Float64 on this door.");
  attach_labels(out, labels);
  return out;
}

UniTensor UniTensor::uniform(const std::vector<std::uint64_t>& shape, double low, double high,
                             unsigned int seed, const std::vector<std::string>& labels,
                             ssot::Dtype dtype) {
  UniTensor out;
  out.init(shape, dtype, k_device_cpu, true);
  const ssot::ErrorCode code = conn_presentation_modeling::adapt_forward_uniform(
      dtype, out.storage(), out.size(), low, high, seed);
  if (code != ssot::ErrorCode::Ok) throw error("uniform is defined for Float64 on this door.");
  attach_labels(out, labels);
  return out;
}

}  // namespace cytnx
