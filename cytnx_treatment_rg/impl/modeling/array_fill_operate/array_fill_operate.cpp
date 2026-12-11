#include "impl/modeling/array_fill_operate/array_fill_operate.hpp"
#include <cmath>
#include <cstdint>
#include <random>

namespace cytnx {
namespace modeling {
namespace {

constexpr double k_two_pi = 6.28318530717958647692;
constexpr double k_pi = 3.14159265358979323846;

std::uint64_t mix_seed(std::uint64_t seed, std::uint64_t i) {
  std::uint64_t x = seed + 0x9e3779b97f4a7c15ULL * (i + 1ULL);
  x ^= x >> 33;
  x *= 0xff51afd7ed558ccdULL;
  x ^= x >> 33;
  return x;
}

double uniform_open(std::uint64_t bits) {
  const double u = (static_cast<double>(bits >> 11) + 1.0) * (1.0 / 9007199254740992.0);
  if (u <= 0.0) return 1.0 / 4294967296.0;
  if (u >= 1.0) return 1.0 - 1.0 / 4294967296.0;
  return u;
}

}  // namespace

ssot::ErrorCode eye(ssot::Dtype dtype, void* out, std::uint64_t n) {
  if (dtype != ssot::Dtype::Float64) return ssot::ErrorCode::Dtype;
  if (out == nullptr || n == 0) return ssot::ErrorCode::Invalid;
  double* m = static_cast<double*>(out);
  for (std::uint64_t i = 0; i < n; ++i) {
    for (std::uint64_t j = 0; j < n; ++j) {
      m[i * n + j] = (i == j) ? 1.0 : 0.0;
    }
  }
  return ssot::ErrorCode::Ok;
}

ssot::ErrorCode ones(ssot::Dtype dtype, void* out, std::uint64_t n) {
  if (dtype != ssot::Dtype::Float64) return ssot::ErrorCode::Dtype;
  if (out == nullptr || n == 0) return ssot::ErrorCode::Invalid;
  double* v = static_cast<double*>(out);
  for (std::uint64_t i = 0; i < n; ++i) v[i] = 1.0;
  return ssot::ErrorCode::Ok;
}

ssot::ErrorCode normal(ssot::Dtype dtype, void* out, std::uint64_t n,
                       double mean, double stddev, std::uint64_t seed) {
  if (dtype != ssot::Dtype::Float64) return ssot::ErrorCode::Dtype;
  if (out == nullptr || n == 0) return ssot::ErrorCode::Invalid;
  if (!(stddev >= 0.0)) return ssot::ErrorCode::Invalid;
  double* v = static_cast<double*>(out);
  for (std::uint64_t i = 0; i < n; ++i) {
    const std::uint64_t bits = mix_seed(seed, i);
    const double u1 = uniform_open(bits);
    const double u2 = uniform_open(mix_seed(seed, i + 17ULL));
    const double mag = std::sqrt(-2.0 * std::log(u1));
    const double z = mag * std::cos(k_two_pi * u2);
    v[i] = mean + stddev * z;
    (void)k_pi;
  }
  return ssot::ErrorCode::Ok;
}

ssot::ErrorCode uniform_(ssot::Dtype dtype, void* out, std::uint64_t n,
                         double low, double high, unsigned int seed) {
  if (dtype != ssot::Dtype::Float64) return ssot::ErrorCode::Dtype;
  if (out == nullptr || n == 0) return ssot::ErrorCode::Invalid;
  if (!(low < high)) return ssot::ErrorCode::Invalid;
  std::mt19937 eng(seed);
  std::uniform_real_distribution<double> distro(low, high);
  double* v = static_cast<double*>(out);
  for (std::uint64_t i = 0; i < n; ++i) v[i] = distro(eng);
  return ssot::ErrorCode::Ok;
}

}  // namespace modeling
}  // namespace cytnx
