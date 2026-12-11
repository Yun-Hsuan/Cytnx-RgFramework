#include "impl/presentation/facade_public_surface/facade_linalg_matmul/facade_linalg_matmul.hpp"
#include "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
#include <complex>
#include <cstdint>
#include <vector>

namespace cytnx {
namespace linalg {

namespace {

bool is_complex(ssot::Dtype dtype) {
  return dtype == ssot::Dtype::Complex64 || dtype == ssot::Dtype::Complex128;
}

int dtype_rank(ssot::Dtype dtype) {
  if (dtype == ssot::Dtype::Complex128) return 1;
  if (dtype == ssot::Dtype::Complex64) return 2;
  if (dtype == ssot::Dtype::Float64) return 3;
  if (dtype == ssot::Dtype::Float32) return 4;
  if (dtype == ssot::Dtype::Int64) return 5;
  if (dtype == ssot::Dtype::Int32) return 6;
  if (dtype == ssot::Dtype::Bool) return 7;
  return 8;
}

ssot::Dtype promote_dtype(ssot::Dtype left, ssot::Dtype right) {
  if (left == right) return left;
  if (is_complex(left) != is_complex(right)) {
    const ssot::Dtype real_left = left == ssot::Dtype::Complex128   ? ssot::Dtype::Float64
                                  : left == ssot::Dtype::Complex64 ? ssot::Dtype::Float32
                                                                   : left;
    const ssot::Dtype real_right = right == ssot::Dtype::Complex128   ? ssot::Dtype::Float64
                                   : right == ssot::Dtype::Complex64 ? ssot::Dtype::Float32
                                                                     : right;
    const ssot::Dtype real = promote_dtype(real_left, real_right);
    if (real == ssot::Dtype::Float32) return ssot::Dtype::Complex64;
    return ssot::Dtype::Complex128;
  }
  return dtype_rank(left) < dtype_rank(right) ? left : right;
}

double read_at(const UniTensor& t, std::uint64_t linear) {
  if (t.dtype() == ssot::Dtype::Float64) return static_cast<const double*>(t.storage())[linear];
  if (t.dtype() == ssot::Dtype::Float32) return static_cast<const float*>(t.storage())[linear];
  if (t.dtype() == ssot::Dtype::Int64) {
    return static_cast<double>(static_cast<const std::int64_t*>(t.storage())[linear]);
  }
  if (t.dtype() == ssot::Dtype::Int32) {
    return static_cast<double>(static_cast<const std::int32_t*>(t.storage())[linear]);
  }
  if (t.dtype() == ssot::Dtype::Bool) {
    return static_cast<const std::uint8_t*>(t.storage())[linear] ? 1.0 : 0.0;
  }
  throw error("matmul local path is defined for real dtypes.");
}

void write_at(UniTensor& t, std::uint64_t linear, double value) {
  if (t.dtype() == ssot::Dtype::Float64) {
    static_cast<double*>(t.storage())[linear] = value;
    return;
  }
  if (t.dtype() == ssot::Dtype::Float32) {
    static_cast<float*>(t.storage())[linear] = static_cast<float>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int64) {
    static_cast<std::int64_t*>(t.storage())[linear] = static_cast<std::int64_t>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int32) {
    static_cast<std::int32_t*>(t.storage())[linear] = static_cast<std::int32_t>(value);
    return;
  }
  throw error("matmul local write is defined for real dtypes.");
}

}  // namespace

UniTensor matmul(const UniTensor& left, const UniTensor& right) {
  if (left.rank() != 2) {
    throw error("[matmul] error, tensor left, matmul can only operate on rank-2 UniTensor.");
  }
  if (right.rank() != 2) {
    throw error("[matmul] error, tensor right, matmul can only operate on rank-2 UniTensor.");
  }
  if (left.device() != right.device()) {
    throw error("[matmul] error two tensors should be on same device.");
  }
  if (left.shape()[1] != right.shape()[0]) {
    throw error("[matmul] error, dimension not match.");
  }

  const ssot::Dtype out_dtype = promote_dtype(left.dtype(), right.dtype());
  const bool zero_inner = left.shape()[1] == 0;
  UniTensor out;
  out.init({left.shape()[0], right.shape()[1]}, out_dtype, left.device(), true);
  if (zero_inner || out.is_empty()) return out;

  UniTensor tl = left.is_contiguous() ? left : left.contiguous();
  UniTensor tr = right.is_contiguous() ? right : right.contiguous();
  if (tl.dtype() != out_dtype) tl = tl.astype(out_dtype);
  if (tr.dtype() != out_dtype) tr = tr.astype(out_dtype);

  if (tl.is_contiguous() && tr.is_contiguous() && !is_complex(out_dtype)) {
    const ssot::RankNLayout left_layout =
        tl.layout().rank == 2 ? tl.layout() : ssot::contiguous_rank2(tl.shape()[0], tl.shape()[1]);
    const ssot::RankNLayout right_layout =
        tr.layout().rank == 2 ? tr.layout() : ssot::contiguous_rank2(tr.shape()[0], tr.shape()[1]);
    conn_presentation_modeling::MatmulWire wire = conn_presentation_modeling::adapt_forward_matmul(
        tl.dtype(), tr.dtype(), left_layout, right_layout, tl.storage(), tr.storage());
    if (wire.code == ssot::ErrorCode::Ok) {
      UniTensor adopted;
      adopted.adopt_view(wire.dtype, left.device(), wire.layout, wire.data, wire.nbytes,
                         wire.keep_alive);
      if (adopted.dtype() == out_dtype) return adopted;
    }
    if (wire.code == ssot::ErrorCode::Extent) {
      throw error("[matmul] error, dimension not match.");
    }
  }

  for (std::uint64_t i = 0; i < tl.shape()[0]; ++i) {
    for (std::uint64_t j = 0; j < tr.shape()[1]; ++j) {
      double sum = 0.0;
      for (std::uint64_t k = 0; k < tl.shape()[1]; ++k) {
        sum += read_at(tl, i * tl.shape()[1] + k) * read_at(tr, k * tr.shape()[1] + j);
      }
      write_at(out, i * tr.shape()[1] + j, sum);
    }
  }
  return out;
}

}  // namespace linalg
}  // namespace cytnx
