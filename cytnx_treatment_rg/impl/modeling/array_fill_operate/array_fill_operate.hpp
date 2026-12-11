#pragma once
#include <cstdint>
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"

namespace cytnx {
namespace modeling {

// Channel A-style Dtype dispatch. First-cut body = Float64; else ErrorCode::Dtype.
// eye: n x n row-major identity, caller owns out with n*n elements.
// ones: length-n all-ones.
// normal: length-n Gaussian fill; seed-stable Box-Muller.
// uniform_: std::mt19937 plus uniform_real_distribution, same call as
// random_internal_cpu/Uniform_internal.cpp. A same-seed self-compare is not parity.
ssot::ErrorCode eye(ssot::Dtype dtype, void* out, std::uint64_t n);
ssot::ErrorCode ones(ssot::Dtype dtype, void* out, std::uint64_t n);
ssot::ErrorCode normal(ssot::Dtype dtype, void* out, std::uint64_t n,
                       double mean, double stddev, std::uint64_t seed);
ssot::ErrorCode uniform_(ssot::Dtype dtype, void* out, std::uint64_t n,
                         double low, double high, unsigned int seed);

}  // namespace modeling
}  // namespace cytnx
