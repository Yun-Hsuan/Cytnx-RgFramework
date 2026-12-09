#pragma once
#include "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
#include "impl/modeling/array_gemm_operate/array_gemm_operate.hpp"
#include "impl/modeling/array_det_operate/array_det_operate.hpp"
#include "impl/modeling/array_invm_operate/array_invm_operate.hpp"
#include "impl/modeling/array_qr_operate/array_qr_operate.hpp"
#include "impl/modeling/array_gesvd_operate/array_gesvd_operate.hpp"
#include "impl/modeling/array_svd_operate/array_svd_operate.hpp"
#include "impl/modeling/array_eigh_operate/array_eigh_operate.hpp"
#include "impl/modeling/array_eig_operate/array_eig_operate.hpp"
#include "impl/modeling/array_lstsq_operate/array_lstsq_operate.hpp"
#include "impl/modeling/array_pair_compose/array_pair_compose.hpp"
#include "impl/modeling/array_sv_truncate/array_sv_truncate.hpp"
namespace cytnx { namespace modeling {
inline ssot::ErrorCode wire_matmul(const ssot::OpRequestSpec& req) { return matmul(req); }
inline GemmOwnedResult wire_gemm(const ssot::OpRequestSpec& req, double alpha, double beta) { return gemm_owned(req, alpha, beta); }
inline DetOwnedResult wire_det(const ssot::OpRequestSpec& req) { return det_owned(req); }
inline InvmOwnedResult wire_invm(const ssot::OpRequestSpec& req) { return invm_owned(req); }
inline QrOwnedResult wire_qr(const ssot::OpRequestSpec& req) { return qr_owned(req); }
inline GesvdOwnedResult wire_gesvd(const ssot::OpRequestSpec& req, bool economy = true) { return gesvd_owned(req, economy); }
inline SvdOwnedResult wire_svd(const ssot::OpRequestSpec& req, bool economy = true) { return svd_owned(req, economy); }
inline EighOwnedResult wire_eigh(const ssot::OpRequestSpec& req, bool compute_v = true) { return eigh_owned(req, compute_v); }
inline EigOwnedResult wire_eig(const ssot::OpRequestSpec& req, bool compute_v = true) { return eig_owned(req, compute_v); }
inline LstsqOwnedResult wire_lstsq(const ssot::OpRequestSpec& req) { return lstsq_owned(req); }
inline MatmulOwnedResult wire_pair(const ssot::OpRequestSpec& req) { return pair_compose(req); }
inline ssot::ErrorCode wire_sv_truncate(double* s, std::size_t n, double tol, std::uint64_t* kept) { return sv_truncate(s, n, tol, kept); }
}}  // namespace cytnx::modeling
