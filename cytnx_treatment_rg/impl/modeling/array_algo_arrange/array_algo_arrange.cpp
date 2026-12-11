#include "impl/modeling/array_algo_arrange/array_algo_arrange.hpp"
#include <algorithm>
#include <cstdint>

namespace cytnx {
namespace modeling {
namespace array_algo_arrange {
namespace {

HostBuf fail_host(ssot::ErrorCode code) {
  HostBuf out;
  out.code = code;
  out.rows = 0;
  out.cols = 0;
  return out;
}

SplitBuf fail_split(ssot::ErrorCode code) {
  SplitBuf out;
  out.code = code;
  return out;
}

}  // namespace

HostBuf sort_last_f64(const double* a, std::uint64_t rank,
                      const std::uint64_t* shape) {
  if (a == nullptr) return fail_host(ssot::ErrorCode::Invalid);
  if (rank == 0) {
    HostBuf out;
    out.code = ssot::ErrorCode::Ok;
    out.data = {a[0]};
    out.rows = 1;
    out.cols = 1;
    return out;
  }
  if (shape == nullptr) return fail_host(ssot::ErrorCode::Invalid);
  std::uint64_t nelem = 1;
  for (std::uint64_t i = 0; i < rank; ++i) {
    if (shape[i] == 0) {
      HostBuf out;
      out.code = ssot::ErrorCode::Ok;
      out.rows = rank == 1 ? 0 : shape[0];
      out.cols = 0;
      return out;
    }
    nelem *= shape[i];
  }
  HostBuf out;
  out.code = ssot::ErrorCode::Ok;
  out.data.assign(a, a + nelem);
  const std::uint64_t stride = shape[rank - 1];
  const std::uint64_t niter = nelem / stride;
  for (std::uint64_t i = 0; i < niter; ++i) {
    double* p = out.data.data() + i * stride;
    std::sort(p, p + stride);
  }
  if (rank == 1) {
    out.rows = 1;
    out.cols = stride;
  } else {
    out.rows = nelem / stride;
    out.cols = stride;
  }
  return out;
}

HostBuf concatenate_1d_f64(const double* a, std::uint64_t rank_a, std::uint64_t na,
                           const double* b, std::uint64_t rank_b, std::uint64_t nb) {
  if (rank_a != 1 || rank_b != 1) return fail_host(ssot::ErrorCode::Extent);
  if (a == nullptr || b == nullptr) return fail_host(ssot::ErrorCode::Invalid);
  HostBuf out;
  out.code = ssot::ErrorCode::Ok;
  out.rows = 1;
  out.cols = na + nb;
  out.data.resize(static_cast<std::size_t>(na + nb));
  for (std::uint64_t i = 0; i < na; ++i) out.data[static_cast<std::size_t>(i)] = a[i];
  for (std::uint64_t i = 0; i < nb; ++i) {
    out.data[static_cast<std::size_t>(na + i)] = b[i];
  }
  return out;
}

HostBuf vstack_f64(const double* a, std::uint64_t rows_a, std::uint64_t cols_a,
                   const double* b, std::uint64_t rows_b, std::uint64_t cols_b) {
  if (a == nullptr || b == nullptr) return fail_host(ssot::ErrorCode::Invalid);
  if (rows_a == 0 || rows_b == 0 || cols_a == 0 || cols_b == 0) {
    return fail_host(ssot::ErrorCode::Invalid);
  }
  if (cols_a != cols_b) return fail_host(ssot::ErrorCode::Extent);
  HostBuf out;
  out.code = ssot::ErrorCode::Ok;
  out.rows = rows_a + rows_b;
  out.cols = cols_a;
  out.data.resize(static_cast<std::size_t>(out.rows * out.cols));
  const std::uint64_t na = rows_a * cols_a;
  const std::uint64_t nb = rows_b * cols_b;
  for (std::uint64_t i = 0; i < na; ++i) out.data[static_cast<std::size_t>(i)] = a[i];
  for (std::uint64_t i = 0; i < nb; ++i) {
    out.data[static_cast<std::size_t>(na + i)] = b[i];
  }
  return out;
}

HostBuf hstack_f64(const double* a, std::uint64_t rows_a, std::uint64_t cols_a,
                   const double* b, std::uint64_t rows_b, std::uint64_t cols_b) {
  if (a == nullptr || b == nullptr) return fail_host(ssot::ErrorCode::Invalid);
  if (rows_a == 0 || rows_b == 0 || cols_a == 0 || cols_b == 0) {
    return fail_host(ssot::ErrorCode::Invalid);
  }
  if (rows_a != rows_b) return fail_host(ssot::ErrorCode::Extent);
  HostBuf out;
  out.code = ssot::ErrorCode::Ok;
  out.rows = rows_a;
  out.cols = cols_a + cols_b;
  out.data.resize(static_cast<std::size_t>(out.rows * out.cols));
  for (std::uint64_t r = 0; r < rows_a; ++r) {
    for (std::uint64_t c = 0; c < cols_a; ++c) {
      out.data[static_cast<std::size_t>(r * out.cols + c)] = a[r * cols_a + c];
    }
    for (std::uint64_t c = 0; c < cols_b; ++c) {
      out.data[static_cast<std::size_t>(r * out.cols + cols_a + c)] =
          b[r * cols_b + c];
    }
  }
  return out;
}

SplitBuf vsplit_f64(const double* a, std::uint64_t rows, std::uint64_t cols,
                    const std::uint64_t* dims, std::uint64_t n_dims) {
  if (a == nullptr || dims == nullptr || n_dims == 0 || rows == 0 || cols == 0) {
    return fail_split(ssot::ErrorCode::Invalid);
  }
  std::uint64_t sum = 0;
  for (std::uint64_t i = 0; i < n_dims; ++i) {
    if (dims[i] == 0) return fail_split(ssot::ErrorCode::Invalid);
    sum += dims[i];
  }
  if (sum != rows) return fail_split(ssot::ErrorCode::Extent);
  SplitBuf out;
  out.code = ssot::ErrorCode::Ok;
  std::uint64_t row0 = 0;
  for (std::uint64_t i = 0; i < n_dims; ++i) {
    HostBuf part;
    part.code = ssot::ErrorCode::Ok;
    part.rows = dims[i];
    part.cols = cols;
    part.data.resize(static_cast<std::size_t>(dims[i] * cols));
    for (std::uint64_t r = 0; r < dims[i]; ++r) {
      for (std::uint64_t c = 0; c < cols; ++c) {
        part.data[static_cast<std::size_t>(r * cols + c)] =
            a[(row0 + r) * cols + c];
      }
    }
    row0 += dims[i];
    out.parts.push_back(std::move(part));
  }
  return out;
}

SplitBuf hsplit_f64(const double* a, std::uint64_t rows, std::uint64_t cols,
                    const std::uint64_t* dims, std::uint64_t n_dims) {
  if (a == nullptr || dims == nullptr || n_dims == 0 || rows == 0 || cols == 0) {
    return fail_split(ssot::ErrorCode::Invalid);
  }
  std::uint64_t sum = 0;
  for (std::uint64_t i = 0; i < n_dims; ++i) {
    if (dims[i] == 0) return fail_split(ssot::ErrorCode::Invalid);
    sum += dims[i];
  }
  if (sum != cols) return fail_split(ssot::ErrorCode::Extent);
  SplitBuf out;
  out.code = ssot::ErrorCode::Ok;
  std::uint64_t col0 = 0;
  for (std::uint64_t i = 0; i < n_dims; ++i) {
    HostBuf part;
    part.code = ssot::ErrorCode::Ok;
    part.rows = rows;
    part.cols = dims[i];
    part.data.resize(static_cast<std::size_t>(rows * dims[i]));
    for (std::uint64_t r = 0; r < rows; ++r) {
      for (std::uint64_t c = 0; c < dims[i]; ++c) {
        part.data[static_cast<std::size_t>(r * dims[i] + c)] =
            a[r * cols + col0 + c];
      }
    }
    col0 += dims[i];
    out.parts.push_back(std::move(part));
  }
  return out;
}

}  // namespace array_algo_arrange
}  // namespace modeling
}  // namespace cytnx
