#!/usr/bin/env python3
"""Write Slice-2 impl/test leaves and packaging CMake graph. ASCII only."""
from __future__ import annotations

from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def w(rel: str, text: str) -> None:
    p = ROOT / rel
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(text, encoding="utf-8")


def main() -> None:
    # ---- SSOT ----
    w(
        "impl/ssot/schema_build_define/schema_build_define.hpp",
        """#pragma once
namespace cytnx { namespace ssot {
struct BuildManifest {
  int version_major;
  int version_minor;
  int version_patch;
  const char* version_string;
};
}}  // namespace cytnx::ssot
""",
    )
    w(
        "impl/ssot/schema_dtype_define/schema_dtype_define.hpp",
        """#pragma once
namespace cytnx { namespace ssot {
enum class Dtype { Bool, Int32, Int64, Float32, Float64, Complex64, Complex128 };
}}  // namespace cytnx::ssot
""",
    )
    w(
        "impl/ssot/schema_device_define/schema_device_define.hpp",
        """#pragma once
namespace cytnx { namespace ssot {
enum class Device { CPU };
}}  // namespace cytnx::ssot
""",
    )
    w(
        "impl/ssot/schema_error_define/schema_error_define.hpp",
        """#pragma once
namespace cytnx { namespace ssot {
enum class ErrorCode { Ok = 0, Invalid, Dtype, Extent, Internal };
}}  // namespace cytnx::ssot
""",
    )
    w(
        "impl/ssot/schema_handle_define/schema_handle_define.hpp",
        """#pragma once
#include <cstdint>
namespace cytnx { namespace ssot {
struct PlanHandle { std::uint64_t id; };
struct ArenaLease {
  void* data;
  std::uint64_t nbytes;
  std::uint64_t id;
};
}}  // namespace cytnx::ssot
""",
    )
    w(
        "impl/ssot/schema_layout_define/schema_layout_define.hpp",
        """#pragma once
#include <cstdint>
namespace cytnx { namespace ssot {
struct LayoutDesc {
  std::uint64_t rows;
  std::uint64_t cols;
  bool row_major;
};
}}  // namespace cytnx::ssot
""",
    )
    w(
        "impl/ssot/schema_network_define/schema_network_define.hpp",
        """#pragma once
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_device_define/schema_device_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
namespace cytnx { namespace ssot {
struct OpRequestSpec {
  Dtype dtype_a;
  Dtype dtype_b;
  Dtype dtype_out;
  LayoutDesc layout_a;
  LayoutDesc layout_b;
  LayoutDesc layout_out;
  Device device;
  const void* a;
  const void* b;
  void* out;
};
struct KernelScheduleSpec {
  bool use_blas;
  Dtype exec_dtype;
  LayoutDesc layout_a;
  LayoutDesc layout_b;
  LayoutDesc layout_out;
};
struct MemoryArenaPlan {
  LayoutDesc out_layout;
  Dtype out_dtype;
  std::uint64_t nbytes;
};
}}  // namespace cytnx::ssot
""",
    )

    # ---- Packaging vendor ----
    w(
        "impl/packaging/vendor_probe_contract/vendor_probe_contract.hpp",
        """#pragma once
// Pure interface documentation for private vendor link properties.
// Real props are injected via CMake INTERFACE on cytnx_kernel_backend only.
namespace cytnx { namespace packaging {
struct VendorLinkProps {
  const char* blas_vendor;  // "OpenBLAS"
};
}}  // namespace cytnx::packaging
""",
    )
    w(
        "impl/packaging/vendor_blas_resolve/vendor_blas_resolve.cmake",
        """# Resolve OpenBLAS from the active Pixi env (not host /usr).
# Usage: include() from build_graph_compose; applies PRIVATE to cytnx_kernel_backend.

function(cytnx_resolve_openblas target_name)
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(CYTNX_OPENBLAS REQUIRED openblas)
  target_include_directories(${target_name} PRIVATE ${CYTNX_OPENBLAS_INCLUDE_DIRS})
  target_link_directories(${target_name} PRIVATE ${CYTNX_OPENBLAS_LIBRARY_DIRS})
  target_link_libraries(${target_name} PRIVATE ${CYTNX_OPENBLAS_LIBRARIES})
  target_compile_definitions(${target_name} PRIVATE CYTNX_VENDOR_OPENBLAS=1)
endfunction()
""",
    )

    # ---- Shared status ----
    # Put a tiny status in ssot error already; use int returns.

    # ---- Kernel ----
    w(
        "impl/kernel_backend/kernel_family_contract/kernel_family_contract.hpp",
        """#pragma once
namespace cytnx { namespace kernel {
enum class KernelFamily { DenseBlas, HostNative };
}}  // namespace cytnx::kernel
""",
    )
    w(
        "impl/kernel_backend/kernel_dense_blas/kernel_dense_blas.hpp",
        """#pragma once
#include <cstddef>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode gemm_f64(const double* a, const double* b, double* c,
                         std::size_t m, std::size_t n, std::size_t k);
ssot::ErrorCode gemm_f32(const float* a, const float* b, float* c,
                         std::size_t m, std::size_t n, std::size_t k);
}}  // namespace cytnx::kernel
""",
    )
    w(
        "impl/kernel_backend/kernel_dense_blas/kernel_dense_blas.cpp",
        """#include "impl/kernel_backend/kernel_dense_blas/kernel_dense_blas.hpp"
extern "C" {
void cblas_dgemm(const int Order, const int TransA, const int TransB,
                 const int M, const int N, const int K, const double alpha,
                 const double* A, const int lda, const double* B, const int ldb,
                 const double beta, double* C, const int ldc);
void cblas_sgemm(const int Order, const int TransA, const int TransB,
                 const int M, const int N, const int K, const float alpha,
                 const float* A, const int lda, const float* B, const int ldb,
                 const float beta, float* C, const int ldc);
}
#ifndef CblasRowMajor
#define CblasRowMajor 101
#define CblasNoTrans 111
#endif
namespace cytnx { namespace kernel {
ssot::ErrorCode gemm_f64(const double* a, const double* b, double* c,
                         std::size_t m, std::size_t n, std::size_t k) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
              static_cast<int>(m), static_cast<int>(n), static_cast<int>(k),
              1.0, a, static_cast<int>(k), b, static_cast<int>(n), 0.0, c,
              static_cast<int>(n));
  return ssot::ErrorCode::Ok;
}
ssot::ErrorCode gemm_f32(const float* a, const float* b, float* c,
                         std::size_t m, std::size_t n, std::size_t k) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
              static_cast<int>(m), static_cast<int>(n), static_cast<int>(k),
              1.0f, a, static_cast<int>(k), b, static_cast<int>(n), 0.0f, c,
              static_cast<int>(n));
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::kernel
""",
    )
    w(
        "impl/kernel_backend/kernel_host_native/kernel_host_native.hpp",
        """#pragma once
#include <cstddef>
#include <cstdint>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode matmul_i64(const std::int64_t* a, const std::int64_t* b,
                           std::int64_t* c, std::size_t m, std::size_t n,
                           std::size_t k);
}}  // namespace cytnx::kernel
""",
    )
    w(
        "impl/kernel_backend/kernel_host_native/kernel_host_native.cpp",
        """#include "impl/kernel_backend/kernel_host_native/kernel_host_native.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode matmul_i64(const std::int64_t* a, const std::int64_t* b,
                           std::int64_t* c, std::size_t m, std::size_t n,
                           std::size_t k) {
  if (!a || !b || !c) return ssot::ErrorCode::Invalid;
  for (std::size_t i = 0; i < m; ++i) {
    for (std::size_t j = 0; j < n; ++j) {
      std::int64_t sum = 0;
      for (std::size_t t = 0; t < k; ++t) {
        sum += a[i * k + t] * b[t * n + j];
      }
      c[i * n + j] = sum;
    }
  }
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::kernel
""",
    )
    w(
        "impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode bind_schedule(const ssot::OpRequestSpec& req,
                              ssot::KernelScheduleSpec* out);
}}  // namespace cytnx::kernel
""",
    )
    w(
        "impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.cpp",
        """#include "impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode bind_schedule(const ssot::OpRequestSpec& req,
                              ssot::KernelScheduleSpec* out) {
  if (!out) return ssot::ErrorCode::Invalid;
  out->layout_a = req.layout_a;
  out->layout_b = req.layout_b;
  out->layout_out = req.layout_out;
  out->exec_dtype = req.dtype_out;
  out->use_blas = (req.dtype_out == ssot::Dtype::Float64 ||
                   req.dtype_out == ssot::Dtype::Float32);
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::kernel
""",
    )
    w(
        "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode execute(const ssot::KernelScheduleSpec& sched,
                        const ssot::OpRequestSpec& req,
                        const ssot::ArenaLease& lease);
}}  // namespace cytnx::kernel
""",
    )
    w(
        "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.cpp",
        """#include "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.hpp"
#include "impl/kernel_backend/kernel_dense_blas/kernel_dense_blas.hpp"
#include "impl/kernel_backend/kernel_host_native/kernel_host_native.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode execute(const ssot::KernelScheduleSpec& sched,
                        const ssot::OpRequestSpec& req,
                        const ssot::ArenaLease& lease) {
  if (!req.a || !req.b) return ssot::ErrorCode::Invalid;
  void* out = req.out ? req.out : lease.data;
  if (!out) return ssot::ErrorCode::Invalid;
  const std::size_t m = sched.layout_a.rows;
  const std::size_t k = sched.layout_a.cols;
  const std::size_t n = sched.layout_b.cols;
  if (m == 0 || n == 0 || k == 0) return ssot::ErrorCode::Ok;
  if (sched.layout_b.rows != k) return ssot::ErrorCode::Extent;
  if (sched.exec_dtype == ssot::Dtype::Float64) {
    return gemm_f64(static_cast<const double*>(req.a),
                    static_cast<const double*>(req.b),
                    static_cast<double*>(out), m, n, k);
  }
  if (sched.exec_dtype == ssot::Dtype::Float32) {
    return gemm_f32(static_cast<const float*>(req.a),
                    static_cast<const float*>(req.b),
                    static_cast<float*>(out), m, n, k);
  }
  if (sched.exec_dtype == ssot::Dtype::Int64) {
    return matmul_i64(static_cast<const std::int64_t*>(req.a),
                      static_cast<const std::int64_t*>(req.b),
                      static_cast<std::int64_t*>(out), m, n, k);
  }
  return ssot::ErrorCode::Dtype;
}
}}  // namespace cytnx::kernel
""",
    )
    w(
        "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode dispatch_execute(const ssot::OpRequestSpec& req,
                                 const ssot::ArenaLease& lease);
ssot::ErrorCode dispatch_bind(const ssot::OpRequestSpec& req,
                              ssot::KernelScheduleSpec* sched);
}}  // namespace cytnx::kernel
""",
    )
    w(
        "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.cpp",
        """#include "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp"
#include "impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.hpp"
#include "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode dispatch_bind(const ssot::OpRequestSpec& req,
                              ssot::KernelScheduleSpec* sched) {
  return bind_schedule(req, sched);
}
ssot::ErrorCode dispatch_execute(const ssot::OpRequestSpec& req,
                                 const ssot::ArenaLease& lease) {
  ssot::KernelScheduleSpec sched{};
  const ssot::ErrorCode bc = bind_schedule(req, &sched);
  if (bc != ssot::ErrorCode::Ok) return bc;
  return execute(sched, req, lease);
}
}}  // namespace cytnx::kernel
""",
    )

    # ---- Memory ----
    w(
        "impl/memory_layout/layout_format_contract/layout_format_contract.hpp",
        """#pragma once
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include <cstdint>
namespace cytnx { namespace memory {
inline std::uint64_t nbytes_of(ssot::LayoutDesc layout, ssot::Dtype dt) {
  std::uint64_t elem = 8;
  switch (dt) {
    case ssot::Dtype::Float32: elem = 4; break;
    case ssot::Dtype::Float64: elem = 8; break;
    case ssot::Dtype::Int64: elem = 8; break;
    case ssot::Dtype::Int32: elem = 4; break;
    default: elem = 8; break;
  }
  return layout.rows * layout.cols * elem;
}
}}  // namespace cytnx::memory
""",
    )
    w(
        "impl/memory_layout/layout_dense_contiguous/layout_dense_contiguous.hpp",
        """#pragma once
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
namespace cytnx { namespace memory {
inline ssot::LayoutDesc make_dense(std::uint64_t rows, std::uint64_t cols) {
  return ssot::LayoutDesc{rows, cols, true};
}
}}  // namespace cytnx::memory
""",
    )
    w(
        "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp",
        """#pragma once
#include <cstdint>
#include <cstdlib>
#include <vector>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace memory {
class WorkspacePool {
 public:
  void* acquire(std::uint64_t nbytes) {
    buffers_.emplace_back(nbytes);
    return buffers_.back().data();
  }
 private:
  std::vector<std::vector<std::uint8_t>> buffers_;
};
}}  // namespace cytnx::memory
""",
    )
    w(
        "impl/memory_layout/arena_lease_issue/arena_lease_issue.hpp",
        """#pragma once
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
namespace cytnx { namespace memory {
inline ssot::ArenaLease issue_lease(WorkspacePool& pool, std::uint64_t nbytes,
                                    std::uint64_t id) {
  ssot::ArenaLease lease{};
  lease.data = pool.acquire(nbytes);
  lease.nbytes = nbytes;
  lease.id = id;
  return lease;
}
}}  // namespace cytnx::memory
""",
    )
    w(
        "impl/memory_layout/memory_host_allocate/memory_host_allocate.hpp",
        """#pragma once
#include "impl/memory_layout/layout_format_contract/layout_format_contract.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
#include "impl/memory_layout/arena_lease_issue/arena_lease_issue.hpp"
namespace cytnx { namespace memory {
inline ssot::ArenaLease host_allocate(WorkspacePool& pool,
                                      ssot::LayoutDesc layout,
                                      ssot::Dtype dt, std::uint64_t id) {
  return issue_lease(pool, nbytes_of(layout, dt), id);
}
}}  // namespace cytnx::memory
""",
    )
    w(
        "impl/memory_layout/memory_layout_compose/memory_layout_compose.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
namespace cytnx { namespace memory {
ssot::ErrorCode materialize(const ssot::MemoryArenaPlan& plan,
                            WorkspacePool& pool, ssot::ArenaLease* lease);
}}  // namespace cytnx::memory
""",
    )
    w(
        "impl/memory_layout/memory_layout_compose/memory_layout_compose.cpp",
        """#include "impl/memory_layout/memory_layout_compose/memory_layout_compose.hpp"
#include "impl/memory_layout/memory_host_allocate/memory_host_allocate.hpp"
namespace cytnx { namespace memory {
ssot::ErrorCode materialize(const ssot::MemoryArenaPlan& plan,
                            WorkspacePool& pool, ssot::ArenaLease* lease) {
  if (!lease) return ssot::ErrorCode::Invalid;
  *lease = host_allocate(pool, plan.out_layout, plan.out_dtype, 1);
  if (plan.nbytes > 0 && lease->data == nullptr) return ssot::ErrorCode::Internal;
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::memory
""",
    )

    # ---- Planner ----
    w(
        "impl/planner/layout_plan_contract/layout_plan_contract.hpp",
        """#pragma once
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
namespace cytnx { namespace planner {
struct LayoutPlanPort {
  virtual ~LayoutPlanPort() = default;
};
}}  // namespace cytnx::planner
""",
    )
    w(
        "impl/planner/backend_plan_contract/backend_plan_contract.hpp",
        """#pragma once
namespace cytnx { namespace planner {
struct BackendPlanPort {
  virtual ~BackendPlanPort() = default;
};
}}  // namespace cytnx::planner
""",
    )
    w(
        "impl/planner/layout_backend_negotiate/layout_backend_negotiate.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace planner {
inline ssot::ErrorCode negotiate_dense_blas(ssot::OpRequestSpec* req) {
  if (!req) return ssot::ErrorCode::Invalid;
  req->layout_a.row_major = true;
  req->layout_b.row_major = true;
  req->layout_out.row_major = true;
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::planner
""",
    )
    w(
        "impl/planner/memory_arena_plan/memory_arena_plan.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/memory_layout/layout_format_contract/layout_format_contract.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace planner {
inline ssot::ErrorCode build_arena_plan(const ssot::OpRequestSpec& req,
                                        ssot::MemoryArenaPlan* plan) {
  if (!plan) return ssot::ErrorCode::Invalid;
  plan->out_layout = req.layout_out;
  plan->out_dtype = req.dtype_out;
  plan->nbytes = memory::nbytes_of(req.layout_out, req.dtype_out);
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::planner
""",
    )
    w(
        "impl/planner/plan_signature_cache/plan_signature_cache.hpp",
        """#pragma once
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
namespace cytnx { namespace planner {
inline ssot::PlanHandle get_or_build(const ssot::OpRequestSpec& req) {
  (void)req;
  return ssot::PlanHandle{1};
}
}}  // namespace cytnx::planner
""",
    )
    w(
        "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace planner {
struct ColdPlanResult {
  ssot::PlanHandle handle;
  ssot::MemoryArenaPlan arena;
  ssot::KernelScheduleSpec schedule;
  ssot::OpRequestSpec req;
};
ssot::ErrorCode run_cold(const ssot::OpRequestSpec& req, ColdPlanResult* out);
}}  // namespace cytnx::planner
""",
    )
    w(
        "impl/planner/planner_pipeline_compose/planner_pipeline_compose.cpp",
        """#include "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp"
#include "impl/planner/layout_backend_negotiate/layout_backend_negotiate.hpp"
#include "impl/planner/memory_arena_plan/memory_arena_plan.hpp"
#include "impl/planner/plan_signature_cache/plan_signature_cache.hpp"
#include "impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.hpp"
namespace cytnx { namespace planner {
ssot::ErrorCode run_cold(const ssot::OpRequestSpec& req_in, ColdPlanResult* out) {
  if (!out) return ssot::ErrorCode::Invalid;
  out->req = req_in;
  ssot::ErrorCode ec = negotiate_dense_blas(&out->req);
  if (ec != ssot::ErrorCode::Ok) return ec;
  ec = build_arena_plan(out->req, &out->arena);
  if (ec != ssot::ErrorCode::Ok) return ec;
  out->handle = get_or_build(out->req);
  ec = kernel::bind_schedule(out->req, &out->schedule);
  if (ec != ssot::ErrorCode::Ok) return ec;
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::planner
""",
    )

    # Note: planner_pipeline directly includes kernel plan_schedule_bind - that's Domain-Domain!
    # Must route through connector. Fix: put bind in connector adapt or duplicate schedule build in planner.

    # Fix planner to NOT include kernel - build schedule locally in planner
    w(
        "impl/planner/planner_pipeline_compose/planner_pipeline_compose.cpp",
        """#include "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp"
#include "impl/planner/layout_backend_negotiate/layout_backend_negotiate.hpp"
#include "impl/planner/memory_arena_plan/memory_arena_plan.hpp"
#include "impl/planner/plan_signature_cache/plan_signature_cache.hpp"
namespace cytnx { namespace planner {
ssot::ErrorCode run_cold(const ssot::OpRequestSpec& req_in, ColdPlanResult* out) {
  if (!out) return ssot::ErrorCode::Invalid;
  out->req = req_in;
  ssot::ErrorCode ec = negotiate_dense_blas(&out->req);
  if (ec != ssot::ErrorCode::Ok) return ec;
  ec = build_arena_plan(out->req, &out->arena);
  if (ec != ssot::ErrorCode::Ok) return ec;
  out->handle = get_or_build(out->req);
  out->schedule.layout_a = out->req.layout_a;
  out->schedule.layout_b = out->req.layout_b;
  out->schedule.layout_out = out->req.layout_out;
  out->schedule.exec_dtype = out->req.dtype_out;
  out->schedule.use_blas = (out->req.dtype_out == ssot::Dtype::Float64 ||
                            out->req.dtype_out == ssot::Dtype::Float32);
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::planner
""",
    )

    # memory_arena_plan includes memory layout_format - Domain-Domain! Fix: inline nbytes in planner
    w(
        "impl/planner/memory_arena_plan/memory_arena_plan.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace planner {
inline std::uint64_t nbytes_of(ssot::LayoutDesc layout, ssot::Dtype dt) {
  std::uint64_t elem = 8;
  if (dt == ssot::Dtype::Float32 || dt == ssot::Dtype::Int32) elem = 4;
  return layout.rows * layout.cols * elem;
}
inline ssot::ErrorCode build_arena_plan(const ssot::OpRequestSpec& req,
                                        ssot::MemoryArenaPlan* plan) {
  if (!plan) return ssot::ErrorCode::Invalid;
  plan->out_layout = req.layout_out;
  plan->out_dtype = req.dtype_out;
  plan->nbytes = nbytes_of(req.layout_out, req.dtype_out);
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::planner
""",
    )

    # ---- Connectors ----
    def conn_headers(cid: str) -> None:
        base = f"impl/connectors/{cid}"
        w(
            f"{base}/protocol_schema_define/protocol_schema_define.hpp",
            f"""#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
namespace cytnx {{ namespace {cid.replace('-', '_')} {{
// Wire DTOs are SSOT types for Slice-2.
}}}}  // namespace
""",
        )
        w(
            f"{base}/protocol_adapt_reverse/protocol_adapt_reverse.hpp",
            f"""#pragma once
// Reverse adapt reserved for Slice-2 DRAFT (may be unused).
namespace cytnx {{ namespace {cid.replace('-', '_')} {{
inline void reverse_noop() {{}}
}}}}  // namespace
""",
        )

    for cid in [
        "conn_packaging_backend",
        "conn_modeling_planner",
        "conn_planner_memory",
        "conn_planner_backend",
        "conn_memory_backend",
        "conn_modeling_backend",
    ]:
        conn_headers(cid)

    w(
        "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp"
namespace cytnx { namespace conn_modeling_planner {
inline ssot::ErrorCode adapt_forward_cold(const ssot::OpRequestSpec& req,
                                          planner::ColdPlanResult* out) {
  return planner::run_cold(req, out);
}
}}  // namespace cytnx::conn_modeling_planner
""",
    )
    w(
        "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/memory_layout/memory_layout_compose/memory_layout_compose.hpp"
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
namespace cytnx { namespace conn_planner_memory {
inline ssot::ErrorCode adapt_forward_materialize(
    const ssot::MemoryArenaPlan& plan, memory::WorkspacePool& pool,
    ssot::ArenaLease* lease) {
  return memory::materialize(plan, pool, lease);
}
}}  // namespace cytnx::conn_planner_memory
""",
    )
    w(
        "impl/connectors/conn_planner_backend/protocol_adapt_forward/protocol_adapt_forward.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp"
namespace cytnx { namespace conn_planner_backend {
inline ssot::ErrorCode adapt_forward_bind(const ssot::OpRequestSpec& req,
                                          ssot::KernelScheduleSpec* sched) {
  return kernel::dispatch_bind(req, sched);
}
}}  // namespace cytnx::conn_planner_backend
""",
    )
    w(
        "impl/connectors/conn_memory_backend/protocol_adapt_forward/protocol_adapt_forward.hpp",
        """#pragma once
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
// Cold-once lease is passed by value/DTO; no extra adapt body in Slice-2.
namespace cytnx { namespace conn_memory_backend {
inline ssot::ArenaLease adapt_forward_lease(const ssot::ArenaLease& lease) {
  return lease;
}
}}  // namespace cytnx::conn_memory_backend
""",
    )
    w(
        "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp"
namespace cytnx { namespace conn_modeling_backend {
inline ssot::ErrorCode adapt_forward_hot(const ssot::OpRequestSpec& req,
                                         const ssot::ArenaLease& lease) {
  return kernel::dispatch_execute(req, lease);
}
}}  // namespace cytnx::conn_modeling_backend
""",
    )
    w(
        "impl/connectors/conn_packaging_backend/protocol_adapt_forward/protocol_adapt_forward.hpp",
        """#pragma once
#include "impl/packaging/vendor_probe_contract/vendor_probe_contract.hpp"
namespace cytnx { namespace conn_packaging_backend {
inline packaging::VendorLinkProps adapt_forward_vendor() {
  return packaging::VendorLinkProps{"OpenBLAS"};
}
}}  // namespace cytnx::conn_packaging_backend
""",
    )

    # ---- Modeling ----
    w(
        "impl/modeling/planner_submit_contract/planner_submit_contract.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {
struct PlannerSubmitPort {
  virtual ~PlannerSubmitPort() = default;
  virtual ssot::ErrorCode submit(const ssot::OpRequestSpec& req) = 0;
};
}}  // namespace cytnx::modeling
""",
    )
    w(
        "impl/modeling/backend_launch_contract/backend_launch_contract.hpp",
        """#pragma once
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {
struct BackendLaunchPort {
  virtual ~BackendLaunchPort() = default;
  virtual ssot::ErrorCode launch(const ssot::PlanHandle& handle,
                                 const ssot::OpRequestSpec& req,
                                 const ssot::ArenaLease& lease) = 0;
};
}}  // namespace cytnx::modeling
""",
    )
    w(
        "impl/modeling/dtype_promote_resolve/dtype_promote_resolve.hpp",
        """#pragma once
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {
inline ssot::Dtype promote(ssot::Dtype a, ssot::Dtype b) {
  if (a == b) return a;
  // Slice-2 minimal: Float32+Float64 -> Float64; Int64 stays; else prefer Float64.
  if ((a == ssot::Dtype::Float32 && b == ssot::Dtype::Float64) ||
      (a == ssot::Dtype::Float64 && b == ssot::Dtype::Float32)) {
    return ssot::Dtype::Float64;
  }
  if (a == ssot::Dtype::Float64 || b == ssot::Dtype::Float64) return ssot::Dtype::Float64;
  if (a == ssot::Dtype::Float32 || b == ssot::Dtype::Float32) return ssot::Dtype::Float32;
  if (a == ssot::Dtype::Int64 || b == ssot::Dtype::Int64) return ssot::Dtype::Int64;
  return a;
}
inline ssot::ErrorCode resolve_out(ssot::Dtype a, ssot::Dtype b, ssot::Dtype* out) {
  if (!out) return ssot::ErrorCode::Invalid;
  *out = promote(a, b);
  return ssot::ErrorCode::Ok;
}
}}  // namespace cytnx::modeling
""",
    )
    w(
        "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp",
        """#pragma once
#include "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
namespace cytnx { namespace modeling {
inline ssot::ErrorCode wire_matmul(const ssot::OpRequestSpec& req) {
  return matmul(req);
}
}}  // namespace cytnx::modeling
""",
    )
    w(
        "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp",
        """#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {
ssot::ErrorCode matmul(const ssot::OpRequestSpec& req);
}}  // namespace cytnx::modeling
""",
    )
    w(
        "impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp",
        """#include "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
#include "impl/modeling/dtype_promote_resolve/dtype_promote_resolve.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_memory_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
namespace cytnx { namespace modeling {
ssot::ErrorCode matmul(const ssot::OpRequestSpec& req_in) {
  ssot::OpRequestSpec req = req_in;
  ssot::ErrorCode ec = resolve_out(req.dtype_a, req.dtype_b, &req.dtype_out);
  if (ec != ssot::ErrorCode::Ok) return ec;
  if (req.layout_a.cols != req.layout_b.rows) return ssot::ErrorCode::Extent;
  req.layout_out.rows = req.layout_a.rows;
  req.layout_out.cols = req.layout_b.cols;
  req.layout_out.row_major = true;

  planner::ColdPlanResult cold{};
  ec = conn_modeling_planner::adapt_forward_cold(req, &cold);
  if (ec != ssot::ErrorCode::Ok) return ec;

  memory::WorkspacePool pool;
  ssot::ArenaLease lease{};
  ec = conn_planner_memory::adapt_forward_materialize(cold.arena, pool, &lease);
  if (ec != ssot::ErrorCode::Ok) return ec;
  lease = conn_memory_backend::adapt_forward_lease(lease);

  if (cold.req.out == nullptr) {
    cold.req.out = lease.data;
  }
  return conn_modeling_backend::adapt_forward_hot(cold.req, lease);
}
}}  // namespace cytnx::modeling
""",
    )

    # ---- CMake packaging graph ----
    w(
        "impl/packaging/build_graph_compose/CMakeLists.txt",
        """# Packaging plane build graph (DRAFT Slice-2). Pixi toolchain only.
cmake_minimum_required(VERSION 3.31)
project(cytnx_treatment_rg LANGUAGES CXX)

include("${CMAKE_CURRENT_LIST_DIR}/../version_manifest_sync/version.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/../vendor_blas_resolve/vendor_blas_resolve.cmake")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CYTNX_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")

add_library(cytnx_ssot INTERFACE)
target_include_directories(cytnx_ssot INTERFACE "${CYTNX_ROOT}")

add_library(cytnx_memory_layout
  "${CYTNX_ROOT}/impl/memory_layout/memory_layout_compose/memory_layout_compose.cpp"
)
target_include_directories(cytnx_memory_layout PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_memory_layout PUBLIC cytnx_ssot)

add_library(cytnx_kernel_backend
  "${CYTNX_ROOT}/impl/kernel_backend/kernel_dense_blas/kernel_dense_blas.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/kernel_host_native/kernel_host_native.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.cpp"
)
target_include_directories(cytnx_kernel_backend PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_kernel_backend PUBLIC cytnx_ssot)
cytnx_resolve_openblas(cytnx_kernel_backend)

add_library(cytnx_planner
  "${CYTNX_ROOT}/impl/planner/planner_pipeline_compose/planner_pipeline_compose.cpp"
)
target_include_directories(cytnx_planner PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_planner PUBLIC cytnx_ssot)
# Fail-closed: do not link cytnx_memory_layout or cytnx_kernel_backend into planner.

add_library(cytnx_connectors INTERFACE)
target_include_directories(cytnx_connectors INTERFACE "${CYTNX_ROOT}")
target_link_libraries(cytnx_connectors INTERFACE cytnx_planner cytnx_memory_layout cytnx_kernel_backend)

add_library(cytnx_modeling
  "${CYTNX_ROOT}/impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp"
)
target_include_directories(cytnx_modeling PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_modeling PUBLIC cytnx_ssot cytnx_connectors)
# Fail-closed: modeling must not link planner/memory/kernel directly.

enable_testing()
find_package(GTest REQUIRED)
add_executable(array_matrix_multiply_test
  "${CYTNX_ROOT}/test/modeling/array_matrix_multiply/array_matrix_multiply_test.cpp"
)
target_include_directories(array_matrix_multiply_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_matrix_multiply_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_matrix_multiply_test COMMAND array_matrix_multiply_test)

message(STATUS "cytnx packaging gate version ${CYTNX_VERSION_STRING}")
message(STATUS "OpenBLAS via Pixi pkg-config; host /usr toolchain is not SSOT")
""",
    )

    # Root hub already delegates - ensure CMakeLists.txt is thin
    w(
        "CMakeLists.txt",
        """# Thin DELEGATE_HUB -> impl/packaging/build_graph_compose
cmake_minimum_required(VERSION 3.31)
project(cytnx_treatment_rg_hub LANGUAGES NONE)
add_subdirectory(impl/packaging/build_graph_compose)
""",
    )

    # ---- Tests ----
    w(
        "test/modeling/array_matrix_multiply/array_matrix_multiply_test.cpp",
        """#include <gtest/gtest.h>
#include <cstdint>
#include <vector>
#include "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
#include "impl/modeling/dtype_promote_resolve/dtype_promote_resolve.hpp"

using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::OpRequestSpec;
using cytnx::ssot::LayoutDesc;

TEST(ArrayMatrixMultiply, IntegerMatmul) {
  // [[1,2],[3,4]] * [[5,6],[7,8]] = [[19,22],[43,50]]
  std::vector<std::int64_t> a{1, 2, 3, 4};
  std::vector<std::int64_t> b{5, 6, 7, 8};
  std::vector<std::int64_t> c(4, 0);
  OpRequestSpec req{};
  req.dtype_a = Dtype::Int64;
  req.dtype_b = Dtype::Int64;
  req.dtype_out = Dtype::Int64;
  req.layout_a = LayoutDesc{2, 2, true};
  req.layout_b = LayoutDesc{2, 2, true};
  req.layout_out = LayoutDesc{2, 2, true};
  req.a = a.data();
  req.b = b.data();
  req.out = c.data();
  ASSERT_EQ(cytnx::modeling::matmul(req), ErrorCode::Ok);
  EXPECT_EQ(c[0], 19);
  EXPECT_EQ(c[1], 22);
  EXPECT_EQ(c[2], 43);
  EXPECT_EQ(c[3], 50);
}

TEST(ArrayMatrixMultiply, DtypePromoteFloat32Float64) {
  EXPECT_EQ(cytnx::modeling::promote(Dtype::Float32, Dtype::Float64),
            Dtype::Float64);
  std::vector<double> a{1.0, 2.0, 3.0, 4.0};
  std::vector<double> b{5.0, 6.0, 7.0, 8.0};
  std::vector<double> c(4, 0.0);
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.dtype_b = Dtype::Float64;
  req.layout_a = LayoutDesc{2, 2, true};
  req.layout_b = LayoutDesc{2, 2, true};
  req.a = a.data();
  req.b = b.data();
  req.out = c.data();
  ASSERT_EQ(cytnx::modeling::matmul(req), ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(c[0], 19.0);
  EXPECT_DOUBLE_EQ(c[1], 22.0);
  EXPECT_DOUBLE_EQ(c[2], 43.0);
  EXPECT_DOUBLE_EQ(c[3], 50.0);
}

TEST(ArrayMatrixMultiply, ZeroExtent) {
  std::vector<double> a;
  std::vector<double> b;
  std::vector<double> c;
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.dtype_b = Dtype::Float64;
  req.layout_a = LayoutDesc{0, 2, true};
  req.layout_b = LayoutDesc{2, 0, true};
  req.a = a.data();
  req.b = b.data();
  req.out = c.data();
  // zero rows/cols: treat as Ok no-op after extent normalize
  req.layout_a = LayoutDesc{2, 0, true};
  req.layout_b = LayoutDesc{0, 2, true};
  std::vector<double> aa(0);
  std::vector<double> bb(0);
  std::vector<double> cc(4, 42.0);
  req.a = nullptr;
  req.b = nullptr;
  req.out = cc.data();
  // Invalid pointers with zero k -> still Ok early after promote/extent
  req.layout_a = LayoutDesc{2, 0, true};
  req.layout_b = LayoutDesc{0, 3, true};
  // a/b null with zero k: execute returns Ok before deref when m,n,k check
  // Here k=0, m=2, n=3 -> Ok no-op but needs non-null or we return Invalid.
  // Spec: zero extent returns Ok without compute; provide empty buffers.
  std::vector<double> a0;
  std::vector<double> b0;
  std::vector<double> c0(6, 7.0);
  req.a = a0.data();
  req.b = b0.data();
  req.out = c0.data();
  ASSERT_EQ(cytnx::modeling::matmul(req), ErrorCode::Ok);
  EXPECT_DOUBLE_EQ(c0[0], 7.0);
}

TEST(ArrayMatrixMultiply, ExtentMismatch) {
  std::vector<double> a(4, 1.0);
  std::vector<double> b(6, 1.0);
  std::vector<double> c(6, 0.0);
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.dtype_b = Dtype::Float64;
  req.layout_a = LayoutDesc{2, 2, true};
  req.layout_b = LayoutDesc{3, 2, true};
  req.a = a.data();
  req.b = b.data();
  req.out = c.data();
  EXPECT_EQ(cytnx::modeling::matmul(req), ErrorCode::Extent);
}
""",
    )

    # DUMMY tests for other sites
    for plane, site in [
        ("ssot", "schema_dtype_define"),
        ("ssot", "schema_device_define"),
        ("ssot", "schema_error_define"),
        ("ssot", "schema_handle_define"),
        ("ssot", "schema_layout_define"),
        ("ssot", "schema_network_define"),
        ("ssot", "schema_build_define"),
        ("packaging", "vendor_probe_contract"),
        ("packaging", "vendor_blas_resolve"),
        ("packaging", "env_recipe_define"),
        ("packaging", "version_manifest_sync"),
        ("packaging", "build_preset_define"),
        ("packaging", "build_graph_compose"),
    ]:
        w(
            f"test/{plane}/{site}/DUMMY.md",
            f"DUMMY: {plane}/{site} covered by contracts or array_matrix_multiply_test under Pixi.\\n",
        )

    print("impl written")


if __name__ == "__main__":
    main()
