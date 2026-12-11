#include "impl/modeling/linop_matvec_apply/linop_matvec_apply.hpp"
#include "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_network_define/schema_network_define.hpp"

namespace cytnx {
namespace modeling {

LinOpMatvecResult matvec_dense_f64(const ssot::RankNLayout& a_layout, const void* a,
                                   std::uint64_t a_nbytes, const void* x,
                                   std::uint64_t x_nbytes) {
  LinOpMatvecResult out{};
  out.code = ssot::ErrorCode::Invalid;
  out.y = ssot::DenseBufferView{};

  if (a == nullptr || x == nullptr) return out;
  if (a_layout.dims[0] == 0 || a_layout.dims[1] == 0) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }

  const std::uint64_t elem = ssot::dtype_nbytes(ssot::Dtype::Float64);
  const std::uint64_t need_a = ssot::dim_product(a_layout) * elem;
  const std::uint64_t need_x = a_layout.dims[1] * elem;
  if (a_nbytes < need_a || x_nbytes < need_x) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }

  ssot::OpRequestSpec req{};
  req.dtype_a = ssot::Dtype::Float64;
  req.dtype_b = ssot::Dtype::Float64;
  req.layout_a = a_layout;
  req.layout_b = ssot::contiguous_rank2(a_layout.dims[1], 1);
  req.a = a;
  req.b = x;
  req.out = nullptr;
  req.nbytes_out = 0;

  MatmulOwnedResult owned = matmul_owned(req);
  out.code = owned.code;
  out.y = owned.view;
  out.keep_alive = std::move(owned.keep_alive);
  return out;
}

}  // namespace modeling
}  // namespace cytnx
