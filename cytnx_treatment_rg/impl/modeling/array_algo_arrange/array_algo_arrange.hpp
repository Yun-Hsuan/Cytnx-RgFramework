#pragma once
#include <cstdint>
#include <vector>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"

namespace cytnx {
namespace modeling {
namespace array_algo_arrange {

// Host surface from src/algo. Float64 only.
// Mixed-dtype Concatenate is the body of DtypePromotion.ConcatenateComplexfloatDouble
// and stays a written gap. GPU sort is out.
struct HostBuf {
  ssot::ErrorCode code;
  std::vector<double> data;
  std::uint64_t rows;
  std::uint64_t cols;
};

struct SplitBuf {
  ssot::ErrorCode code;
  std::vector<HostBuf> parts;
};

// rank 0 returns the scalar. Last axis is sorted ascending with operator<.
// A null buffer is ErrorCode::Invalid.
HostBuf sort_last_f64(const double* a, std::uint64_t rank,
                      const std::uint64_t* shape);

// Rank other than 1 is ErrorCode::Extent.
HostBuf concatenate_1d_f64(const double* a, std::uint64_t rank_a, std::uint64_t na,
                           const double* b, std::uint64_t rank_b, std::uint64_t nb);

HostBuf vstack_f64(const double* a, std::uint64_t rows_a, std::uint64_t cols_a,
                   const double* b, std::uint64_t rows_b, std::uint64_t cols_b);
HostBuf hstack_f64(const double* a, std::uint64_t rows_a, std::uint64_t cols_a,
                   const double* b, std::uint64_t rows_b, std::uint64_t cols_b);

SplitBuf vsplit_f64(const double* a, std::uint64_t rows, std::uint64_t cols,
                    const std::uint64_t* dims, std::uint64_t n_dims);
SplitBuf hsplit_f64(const double* a, std::uint64_t rows, std::uint64_t cols,
                    const std::uint64_t* dims, std::uint64_t n_dims);

}  // namespace array_algo_arrange
}  // namespace modeling
}  // namespace cytnx
