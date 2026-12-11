#include "impl/modeling/array_stat_histogram/array_stat_histogram.hpp"
#include <algorithm>
#include <cstdint>
#include <vector>

namespace cytnx {
namespace modeling {
namespace array_stat_histogram {

HistBuf histogram_1d_f64(const double* data, std::uint64_t n,
                         std::uint64_t nbins, double min_val, double max_val) {
  HistBuf out;
  out.code = ssot::ErrorCode::Invalid;
  if (data == nullptr || n == 0 || nbins == 0) return out;
  if (!(min_val < max_val)) return out;

  const double dx = (max_val - min_val) / static_cast<double>(nbins);
  out.edges.resize(static_cast<std::size_t>(nbins));
  out.counts.assign(static_cast<std::size_t>(nbins), 0.0);
  for (std::uint64_t i = 0; i < nbins; ++i) {
    out.edges[static_cast<std::size_t>(i)] = dx * static_cast<double>(i);
  }

  std::vector<double> tmp(data, data + n);
  std::sort(tmp.begin(), tmp.end());
  std::uint64_t cntr = 0;
  double curr_x = 0.0;
  for (std::uint64_t i = 0; i < tmp.size(); ++i) {
    while (cntr <= nbins) {
      if (tmp[static_cast<std::size_t>(i)] < curr_x) {
        if (cntr != 0) out.counts[static_cast<std::size_t>(cntr - 1)] += 1.0;
        break;
      }
      ++cntr;
      curr_x = static_cast<double>(cntr) * dx;
    }
  }
  out.code = ssot::ErrorCode::Ok;
  return out;
}

}  // namespace array_stat_histogram
}  // namespace modeling
}  // namespace cytnx
