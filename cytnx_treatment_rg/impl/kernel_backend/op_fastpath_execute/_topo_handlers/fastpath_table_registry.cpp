#include "impl/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_handler_api.hpp"

namespace cytnx {
namespace kernel {

static_assert(k_op_kind_count == 12,
              "Update k_fastpath_table when OpKind enum grows");

const FastpathHandler k_fastpath_table[k_op_kind_count] = {
    handle_matmul,   // OpKind::Matmul = 0
    handle_gemm,     // OpKind::Gemm = 1
    handle_det,      // OpKind::Det = 2
    handle_invm,     // OpKind::InvM = 3
    handle_qr,       // OpKind::Qr = 4
    handle_gesvd,    // OpKind::Gesvd = 5
    handle_svd,      // OpKind::Svd = 6
    handle_eigh,     // OpKind::Eigh = 7
    handle_eig,      // OpKind::Eig = 8
    handle_lstsq,    // OpKind::Lstsq = 9
    handle_permute,  // OpKind::Permute = 10
    handle_contract, // OpKind::Contract = 11
};

ssot::ErrorCode dispatch_fastpath(const ssot::KernelScheduleSpec& sched,
                                  const ssot::OpRequestSpec& req,
                                  const ssot::ArenaLease& lease) {
  void* out = req.out ? req.out : lease.data;
  const auto idx = static_cast<std::size_t>(sched.op_kind);
  if (idx >= k_op_kind_count) return ssot::ErrorCode::Internal;
  const FastpathHandler h = k_fastpath_table[idx];
  if (!h) return ssot::ErrorCode::Internal;  // undeclared: nobody occupies
  return h(sched, req, lease, out);
}

}  // namespace kernel
}  // namespace cytnx
