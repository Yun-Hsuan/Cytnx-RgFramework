#include "impl/modeling/array_kron_operate/array_kron_operate.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include <cstdint>
#include <vector>
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"

namespace cytnx {
namespace modeling {

KronOwnedResult kron_owned(const ssot::OpRequestSpec& req) {
  KronOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  out.view = ssot::DenseBufferView{};
  if (req.dtype_a != ssot::Dtype::Float64 || req.dtype_b != ssot::Dtype::Float64) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  if (req.a == nullptr || req.b == nullptr) return out;
  if (req.layout_a.dims[0] == 0 || req.layout_a.dims[1] == 0 || req.layout_b.dims[0] == 0 ||
      req.layout_b.dims[1] == 0) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }
  const std::uint64_t ar = req.layout_a.dims[0];
  const std::uint64_t ac = req.layout_a.dims[1];
  const std::uint64_t br = req.layout_b.dims[0];
  const std::uint64_t bc = req.layout_b.dims[1];
  const std::uint64_t orows = ar * br;
  const std::uint64_t ocols = ac * bc;
  const std::uint64_t nbytes = orows * ocols * sizeof(double);
  ssot::ArenaLease lease{};
  out.code = conn_modeling_planner::allocate_owned(nbytes, true, &lease, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  auto* outp = static_cast<double*>(lease.data);
  const double* A = static_cast<const double*>(req.a);
  const double* B = static_cast<const double*>(req.b);
  for (std::uint64_t i = 0; i < ar; ++i) {
    for (std::uint64_t j = 0; j < ac; ++j) {
      for (std::uint64_t k = 0; k < br; ++k) {
        for (std::uint64_t l = 0; l < bc; ++l) {
          const double aval = A[i * ac + j];
          const double bval = B[k * bc + l];
          const std::uint64_t rr = i * br + k;
          const std::uint64_t cc = j * bc + l;
          outp[static_cast<std::size_t>(rr * ocols + cc)] = aval * bval;
        }
      }
    }
  }
  out.view.dtype = ssot::Dtype::Float64;
  out.view.layout = ssot::contiguous_rank2(orows, ocols);
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, nbytes};
  out.code = ssot::ErrorCode::Ok;
  return out;
}

}  // namespace modeling
}  // namespace cytnx
