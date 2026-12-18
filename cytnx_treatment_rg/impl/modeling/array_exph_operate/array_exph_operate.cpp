#include "impl/modeling/array_exph_operate/array_exph_operate.hpp"
#include "impl/modeling/array_eigh_operate/array_eigh_operate.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include <cmath>
#include <cstdint>
#include <vector>
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"

namespace cytnx {
namespace modeling {

ExpHOwnedResult exph_owned(const ssot::OpRequestSpec& req, double a) {
  ExpHOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  out.view = ssot::DenseBufferView{};
  if (req.dtype_a != ssot::Dtype::Float64) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  if (req.a == nullptr || req.layout_a.dims[0] == 0 ||
      req.layout_a.dims[0] != req.layout_a.dims[1]) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }
  EighOwnedResult ev = eigh_owned(req, true);
  if (ev.code != ssot::ErrorCode::Ok) {
    out.code = ev.code;
    return out;
  }
  if (ev.w.buffer.data == nullptr || ev.v.buffer.data == nullptr) {
    out.code = ssot::ErrorCode::Internal;
    return out;
  }
  const std::uint64_t n = req.layout_a.dims[0];
  const double* w = static_cast<const double*>(ev.w.buffer.data);
  const double* V = static_cast<const double*>(ev.v.buffer.data);
  const std::uint64_t nbytes = n * n * sizeof(double);
  ssot::ArenaLease lease{};
  // Keep eigh factors alive by chaining keep_alive under a Hold.
  struct Hold { std::shared_ptr<void> eig; std::shared_ptr<void> outb; };
  auto hold = std::make_shared<Hold>();
  hold->eig = ev.keep_alive;
  out.code = conn_modeling_planner::allocate_owned(nbytes, true, &lease, &hold->outb);
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.keep_alive = hold;
  auto* outp = static_cast<double*>(lease.data);
  // COL_MAJOR syev stores eigenvector k as row k of this buffer.
  // expH[r,c] = sum_k exp(a*w[k]) * V[k,r] * V[k,c]
  for (std::uint64_t r = 0; r < n; ++r) {
    for (std::uint64_t c = 0; c < n; ++c) {
      double acc = 0.0;
      for (std::uint64_t k = 0; k < n; ++k) {
        acc += std::exp(a * w[k]) * V[k * n + r] * V[k * n + c];
      }
      outp[static_cast<std::size_t>(r * n + c)] = acc;
    }
  }
  out.view.dtype = ssot::Dtype::Float64;
  out.view.layout = ssot::contiguous_rank2(n, n);
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, nbytes};
  out.code = ssot::ErrorCode::Ok;
  return out;
}

}  // namespace modeling
}  // namespace cytnx
