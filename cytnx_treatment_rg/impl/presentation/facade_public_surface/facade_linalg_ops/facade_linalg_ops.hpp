#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_arith/facade_unitensor_arith.hpp"
#include "impl/presentation/facade_public_surface/facade_linalg_matmul/facade_linalg_matmul.hpp"
#include "impl/presentation/facade_public_surface/facade_linop_apply/facade_linop_apply.hpp"

namespace cytnx {
namespace linalg {

UniTensor gemm(double alpha, const UniTensor& left, const UniTensor& right);
UniTensor gemm(const Scalar& a, const UniTensor& x, const UniTensor& y);
void gemm_(const Scalar& a, const UniTensor& x, const UniTensor& y, const Scalar& b, UniTensor& c);
void gemm_batch(const std::vector<Scalar>& alpha_array, const std::vector<UniTensor>& a_tensors,
                const std::vector<UniTensor>& b_tensors, const std::vector<Scalar>& beta_array,
                std::vector<UniTensor>& c_tensors, const std::vector<std::uint64_t>& group_size);

UniTensor det(const UniTensor& value);
UniTensor kron(const UniTensor& left, const UniTensor& right, bool lhs_pad_left = false,
               bool rhs_pad_left = false);
UniTensor dot(const UniTensor& left, const UniTensor& right);
UniTensor inv_m(const UniTensor& value);
void inv_m_(UniTensor& value);
UniTensor matmul_dg(const UniTensor& left, const UniTensor& diagonal);

UniTensor inv(const UniTensor& value, double clip = -1.0);
UniTensor& inv_(UniTensor& value, double clip = -1.0);
UniTensor conj(const UniTensor& value);
UniTensor& conj_(UniTensor& value);
UniTensor exp(const UniTensor& value);
UniTensor& exp_(UniTensor& value);
UniTensor expf(const UniTensor& value);
UniTensor& expf_(UniTensor& value);
UniTensor pow(const UniTensor& value, double exponent);
UniTensor pow(const UniTensor& value, const Scalar& exponent);
UniTensor& pow_(UniTensor& value, double exponent);
UniTensor& pow_(UniTensor& value, const Scalar& exponent);
UniTensor abs(const UniTensor& value);
UniTensor& abs_(UniTensor& value);
UniTensor norm_tensor(const UniTensor& value);
Scalar norm(const UniTensor& value);
UniTensor trace(const UniTensor& value, std::int64_t a = 0, std::int64_t b = 1);
UniTensor trace(const UniTensor& value, const std::string& a, const std::string& b);
UniTensor min(const UniTensor& value);
UniTensor max(const UniTensor& value);
UniTensor sum(const UniTensor& value);

UniTensor diag(const UniTensor& value);
UniTensor tensordot(const UniTensor& left, const UniTensor& right,
                    const std::vector<std::int64_t>& left_axes,
                    const std::vector<std::int64_t>& right_axes);
UniTensor tensordot_dg(const UniTensor& left, const UniTensor& right,
                       const std::vector<std::int64_t>& left_axes,
                       const std::vector<std::int64_t>& right_axes);
UniTensor outer(const UniTensor& left, const UniTensor& right);
UniTensor directsum(const UniTensor& left, const UniTensor& right,
                    const std::vector<std::int64_t>& shared_axes);
UniTensor vectordot(const UniTensor& left, const UniTensor& right, bool is_conj = false);
UniTensor ger(const UniTensor& x, const UniTensor& y, const Scalar& scale = Scalar(1.0));

std::vector<UniTensor> svd(const UniTensor& Tin, bool is_UvT = true);
std::vector<UniTensor> gesvd(const UniTensor& Tin, bool is_U = true, bool is_vT = true);
std::vector<UniTensor> svd_truncate(const UniTensor& Tin, std::uint64_t keepdim, double err = 0.0,
                                    bool is_UvT = true, unsigned int return_err = 0,
                                    std::uint64_t mindim = 1);
std::vector<UniTensor> gesvd_truncate(const UniTensor& Tin, std::uint64_t keepdim, double err = 0.0,
                                      bool is_U = true, bool is_vT = true,
                                      unsigned int return_err = 0, std::uint64_t mindim = 1);
std::vector<UniTensor> qr(const UniTensor& Tin, bool is_tau = false);
std::vector<UniTensor> qdr(const UniTensor& Tin, bool is_tau = false);
std::vector<UniTensor> eigh(const UniTensor& Tin, bool is_V = true, bool row_v = false);
std::vector<UniTensor> eigh_truncate(const UniTensor& Tin, std::uint64_t keepdim, double err = 0.0,
                                     bool is_V = true, bool row_v = false,
                                     unsigned int return_err = 0, std::uint64_t mindim = 1);
std::vector<UniTensor> eig(const UniTensor& Tin, bool is_V = true, bool row_v = false);

UniTensor exp_h(const UniTensor& in, double a = 1.0, double b = 0.0);
UniTensor exp_m(const UniTensor& in, double a = 1.0, double b = 0.0);
std::vector<UniTensor> tridiag(const UniTensor& diag, const UniTensor& sub_diag, bool is_V = false,
                               bool is_row = false, bool throw_excp = false);
UniTensor rand_isometry(const UniTensor& Tin, std::uint64_t keepdim,
                        std::uint64_t power_iteration = 0, unsigned int seed = 0);
std::vector<UniTensor> lstsq(const UniTensor& a, const UniTensor& b, float rcond = -1.0f);
std::vector<UniTensor> rsvd(const UniTensor& Tin, std::uint64_t keepdim, double err = 0.0,
                            bool is_U = true, bool is_vT = true, unsigned int return_err = 0,
                            std::uint64_t n_oversamples = 2, std::uint64_t power_iteration = 2,
                            unsigned int seed = 0);
std::vector<UniTensor> hosvd(const UniTensor& Tin, const std::vector<std::uint64_t>& mode,
                             bool is_core = true, bool is_Ls = false,
                             const std::vector<std::int64_t>& truncate_dim = {});

std::vector<UniTensor> arnoldi(LinOp* Hop, const UniTensor& Tin = UniTensor(),
                               const std::string& which = "LM", std::uint64_t maxiter = 10000,
                               double cvg_crit = 0.0, std::uint64_t k = 1, bool is_V = true,
                               std::int32_t ncv = 0, bool verbose = false);
std::vector<UniTensor> lanczos(LinOp* Hop, const UniTensor& Tin = UniTensor(),
                               const std::string& which = "SA", std::uint64_t maxiter = 10000,
                               double cvg_crit = 0.0, std::uint64_t k = 1, bool is_V = true,
                               bool is_row = false, bool verbose = false);
std::vector<UniTensor> lanczos(LinOp* Hop, const UniTensor& Tin, const std::string& method,
                               double cvg_crit, unsigned int maxiter, std::uint64_t k, bool is_V,
                               bool is_row, std::uint32_t max_krydim, bool verbose);
std::vector<UniTensor> lanczos_er(LinOp* Hop, std::uint64_t k = 1, bool is_V = true,
                                  std::uint64_t maxiter = 10000, double cvg_crit = 1.0e-14,
                                  bool is_row = false, const UniTensor& Tin = UniTensor(),
                                  std::uint32_t max_krydim = 4, bool verbose = false);
std::vector<UniTensor> lanczos_gnd(LinOp* Hop, double cvg_crit = 1.0e-14, bool is_V = true,
                                   const UniTensor& Tin = UniTensor(), bool verbose = false,
                                   unsigned int maxiter = 100000);
std::vector<UniTensor> lanczos_gnd_ut(LinOp* Hop, const UniTensor& Tin, double cvg_crit = 1.0e-14,
                                      bool is_V = true, bool verbose = false,
                                      unsigned int maxiter = 100000);
UniTensor lanczos_exp(LinOp* Hop, const UniTensor& v, double tau, double cvg_crit = 1.0e-10,
                      unsigned int maxiter = 100000, bool verbose = false);

}  // namespace linalg
}  // namespace cytnx
