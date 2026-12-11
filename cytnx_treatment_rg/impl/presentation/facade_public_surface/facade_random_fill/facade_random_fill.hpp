#pragma once
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

namespace cytnx {
namespace random {

UniTensor normal(const std::vector<std::uint64_t>& shape, double mean, double stddev,
                 std::uint64_t seed, ssot::Dtype dtype = ssot::Dtype::Float64);
void normal_(UniTensor& value, double mean, double stddev, std::uint64_t seed);
UniTensor uniform(const std::vector<std::uint64_t>& shape, double low, double high,
                  unsigned int seed, ssot::Dtype dtype = ssot::Dtype::Float64);
void uniform_(UniTensor& value, double low, double high, unsigned int seed);

}  // namespace random
}  // namespace cytnx
