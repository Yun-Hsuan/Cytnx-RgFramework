#include "impl/presentation/facade_public_surface/facade_random_fill/facade_random_fill.hpp"
#include "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"

namespace cytnx {
namespace random {

UniTensor normal(const std::vector<std::uint64_t>& shape, double mean, double stddev,
                 std::uint64_t seed, ssot::Dtype dtype) {
  UniTensor out;
  out.init(shape, dtype, k_device_cpu, true);
  const ssot::ErrorCode code = conn_presentation_modeling::adapt_forward_normal(
      dtype, out.storage(), out.size(), mean, stddev, seed);
  if (code != ssot::ErrorCode::Ok) throw error("normal is defined for Float64 on this door.");
  return out;
}

void normal_(UniTensor& value, double mean, double stddev, std::uint64_t seed) {
  const ssot::ErrorCode code = conn_presentation_modeling::adapt_forward_normal(
      value.dtype(), value.storage(), value.size(), mean, stddev, seed);
  if (code != ssot::ErrorCode::Ok) throw error("normal_ is defined for Float64 on this door.");
}

UniTensor uniform(const std::vector<std::uint64_t>& shape, double low, double high,
                  unsigned int seed, ssot::Dtype dtype) {
  UniTensor out;
  out.init(shape, dtype, k_device_cpu, true);
  uniform_(out, low, high, seed);
  return out;
}

void uniform_(UniTensor& value, double low, double high, unsigned int seed) {
  const ssot::ErrorCode code = conn_presentation_modeling::adapt_forward_uniform(
      value.dtype(), value.storage(), value.size(), low, high, seed);
  if (code != ssot::ErrorCode::Ok) throw error("uniform_ is defined for Float64 on this door.");
}

}  // namespace random
}  // namespace cytnx
