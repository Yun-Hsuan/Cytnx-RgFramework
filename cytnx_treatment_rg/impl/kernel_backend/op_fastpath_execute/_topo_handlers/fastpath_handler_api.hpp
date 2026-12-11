#pragma once
#include <cstddef>
#include <cstdint>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"

namespace cytnx {
namespace kernel {

using FastpathHandler = ssot::ErrorCode (*)(const ssot::KernelScheduleSpec& sched,
                                            const ssot::OpRequestSpec& req,
                                            const ssot::ArenaLease& lease,
                                            void* out);

// Last OpKind + 1. Bump when OpKind enum grows; static_assert in registry.
inline constexpr std::size_t k_op_kind_count =
    static_cast<std::size_t>(ssot::OpKind::Contract) + 1;

ssot::ErrorCode handle_matmul(const ssot::KernelScheduleSpec& sched,
                              const ssot::OpRequestSpec& req,
                              const ssot::ArenaLease& lease, void* out);
ssot::ErrorCode handle_gemm(const ssot::KernelScheduleSpec& sched,
                            const ssot::OpRequestSpec& req,
                            const ssot::ArenaLease& lease, void* out);
ssot::ErrorCode handle_det(const ssot::KernelScheduleSpec& sched,
                           const ssot::OpRequestSpec& req,
                           const ssot::ArenaLease& lease, void* out);
ssot::ErrorCode handle_invm(const ssot::KernelScheduleSpec& sched,
                            const ssot::OpRequestSpec& req,
                            const ssot::ArenaLease& lease, void* out);
ssot::ErrorCode handle_qr(const ssot::KernelScheduleSpec& sched,
                          const ssot::OpRequestSpec& req,
                          const ssot::ArenaLease& lease, void* out);
ssot::ErrorCode handle_gesvd(const ssot::KernelScheduleSpec& sched,
                             const ssot::OpRequestSpec& req,
                             const ssot::ArenaLease& lease, void* out);
ssot::ErrorCode handle_svd(const ssot::KernelScheduleSpec& sched,
                           const ssot::OpRequestSpec& req,
                           const ssot::ArenaLease& lease, void* out);
ssot::ErrorCode handle_eigh(const ssot::KernelScheduleSpec& sched,
                            const ssot::OpRequestSpec& req,
                            const ssot::ArenaLease& lease, void* out);
ssot::ErrorCode handle_eig(const ssot::KernelScheduleSpec& sched,
                           const ssot::OpRequestSpec& req,
                           const ssot::ArenaLease& lease, void* out);
ssot::ErrorCode handle_lstsq(const ssot::KernelScheduleSpec& sched,
                             const ssot::OpRequestSpec& req,
                             const ssot::ArenaLease& lease, void* out);
ssot::ErrorCode handle_permute(const ssot::KernelScheduleSpec& sched,
                               const ssot::OpRequestSpec& req,
                               const ssot::ArenaLease& lease, void* out);
ssot::ErrorCode handle_contract(const ssot::KernelScheduleSpec& sched,
                                const ssot::OpRequestSpec& req,
                                const ssot::ArenaLease& lease, void* out);

// Dense OpKind table; nullptr slot => Internal (undeclared / unoccupied).
extern const FastpathHandler k_fastpath_table[k_op_kind_count];

// Bounds + null guard live here so the hub file stays a pure trampoline.
ssot::ErrorCode dispatch_fastpath(const ssot::KernelScheduleSpec& sched,
                                  const ssot::OpRequestSpec& req,
                                  const ssot::ArenaLease& lease);

}  // namespace kernel
}  // namespace cytnx
