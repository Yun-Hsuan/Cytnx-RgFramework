#pragma once
#include <cstdint>
#include <memory>
#include "impl/modeling/linop_matvec_apply/linop_matvec_apply.hpp"
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"

namespace cytnx {
namespace modeling {

// POD Hop for DRAFT: function pointer matvec (no virtual UniTensor yet).
using MatvecFn = LinOpMatvecResult (*)(const void* ctx, const void* x,
                                       std::uint64_t x_nbytes);

struct KrylovHop {
  std::uint64_t nx;
  ssot::Dtype dtype;  // Float64 first cut
  MatvecFn matvec;
  const void* ctx;  // e.g. matrix buffer + layout
};

struct LanczosGndResult {
  ssot::ErrorCode code;
  double E0;
  ssot::DenseBufferView psi;  // length nx if is_V
  std::shared_ptr<void> keep_alive;
};

// Baseline Lanczos_Gnd_Ut knobs (narrow): CvgCrit, Maxiter, is_V.
LanczosGndResult lanczos_gnd_f64(const KrylovHop& hop, const double* tin,
                                 std::uint64_t tin_nbytes, double cvg_crit,
                                 std::uint64_t maxiter, bool is_v);

struct KrylovVecResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView y;
  std::shared_ptr<void> keep_alive;
};

// Header defaults from linalg.hpp Lanczos_Exp: CvgCrit 1.0e-10, Maxiter 100000.
KrylovVecResult lanczos_exp_f64(const KrylovHop& hop, const double* tin,
                                std::uint64_t tin_nbytes, double tau,
                                double cvg_crit = 1.0e-10,
                                std::uint64_t maxiter = 100000);

// Dense path of Arnoldi.cpp matvec. Copies v_in into the hop operand and
// the returned bytes into caller-owned v_out.
ssot::ErrorCode arnoldi_exchange_f64(const KrylovHop& hop, const double* v_in,
                                     std::uint64_t nbytes, double* v_out);

}  // namespace modeling
}  // namespace cytnx
