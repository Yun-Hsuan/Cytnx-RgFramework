#pragma once
#include <cstdint>
#include <vector>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"

namespace cytnx {
namespace modeling {
namespace array_stat_histogram {

// 1d Histogram from include/stat.hpp. Counts plus edges, not a class.
// The 2d histogram class stays a written gap.
struct HistBuf {
  ssot::ErrorCode code;
  std::vector<double> counts;
  std::vector<double> edges;
};

HistBuf histogram_1d_f64(const double* data, std::uint64_t n,
                         std::uint64_t nbins, double min_val, double max_val);

}  // namespace array_stat_histogram
}  // namespace modeling
}  // namespace cytnx
