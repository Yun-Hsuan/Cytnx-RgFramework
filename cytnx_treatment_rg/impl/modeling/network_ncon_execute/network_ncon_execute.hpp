#pragma once
#include <cstdint>
#include <vector>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"

namespace cytnx {
namespace modeling {
namespace network_ncon_execute {

// Positive labels contract. An empty order is the sorted unique positives.
// optimize=true is the Network search and stays a gap (ErrorCode::Internal).
struct NconIn {
  const double* data;
  std::uint64_t n;
  std::uint64_t rank;
  std::uint64_t shape[8];
  int labels[8];
};

struct NconOut {
  ssot::ErrorCode code;
  std::vector<double> data;
  std::uint64_t rank;
  std::uint64_t shape[8];
  int labels[8];
};

NconOut ncon_dense_f64(const NconIn* tensors, std::uint64_t n_tensors,
                      const int* cont_order, std::uint64_t n_order,
                      bool optimize, bool check_network);

}  // namespace network_ncon_execute
}  // namespace modeling
}  // namespace cytnx
