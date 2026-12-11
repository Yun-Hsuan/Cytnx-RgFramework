#pragma once
#include <cstdint>
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_device_define/schema_device_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
namespace cytnx { namespace ssot {

// Vendor subplane selection for @P_kernel_backend control dispatch.
// Reserved Mkl/Cublas values exist for schedule stability; no code paths yet.
enum class VendorKind : std::uint8_t {
  HostNative = 0,
  OpenBlas = 1,
  Mkl = 2,
  Cublas = 3
};

enum class OpKind : std::uint8_t {
  Matmul = 0,
  Gemm = 1,
  Det = 2,
  InvM = 3,
  Qr = 4,
  Gesvd = 5,
  Svd = 6,
  Eigh = 7,
  Eig = 8,
  Lstsq = 9,
  Permute = 10,
  Contract = 11
};

struct OpRequestSpec {
  Dtype dtype_a;
  Dtype dtype_b;
  Dtype dtype_out;
  RankNLayout layout_a;
  RankNLayout layout_b;
  RankNLayout layout_out;
  Device device;
  const void* a;
  const void* b;
  void* out;
  // 0 => derive arena bytes from layout_out (legacy Matmul-shaped cold).
  std::uint64_t nbytes_out;
  // When true, cold copies op_kind_seed into schedule (no silent Matmul seed).
  bool has_op_kind_seed;
  OpKind op_kind_seed;
};

// Hot-path multi-buffer descriptor for LAPACK decompositions (nullable pointers).
struct DecompBufferSpec {
  void* u;
  void* s;
  void* vt;
  void* q;
  void* r;
  void* w;
  void* x;
  RankNLayout layout_u;
  RankNLayout layout_s;
  RankNLayout layout_vt;
  RankNLayout layout_q;
  RankNLayout layout_r;
  RankNLayout layout_w;
  RankNLayout layout_x;
};

struct KernelScheduleSpec {
  bool use_blas;
  Dtype exec_dtype;
  RankNLayout layout_a;
  RankNLayout layout_b;
  RankNLayout layout_out;
  VendorKind vendor_kind;
  OpKind op_kind;
  double alpha;  // real Gemm scale; Matmul uses 1.0
  double beta;   // real Gemm scale; Matmul uses 0.0
  bool compute_uv;  // Gesvd/Svd/Eigh eigenvectors
  bool economy;     // thin/economy factors when applicable
  DecompBufferSpec decomp;
};

struct MemoryArenaPlan {
  RankNLayout out_layout;
  Dtype out_dtype;
  std::uint64_t nbytes;
};
}}  // namespace cytnx::ssot
