#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
#include "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"

namespace cytnx {
namespace linalg_hub {


UniTensor gemm(double alpha, const UniTensor& left, const UniTensor& right);
UniTensor gemm(const Scalar& a, const UniTensor& x, const UniTensor& y);
void gemm_(const Scalar& a, const UniTensor& x, const UniTensor& y, const Scalar& b, UniTensor& c);
void gemm_batch(const std::vector<Scalar>& alpha_array, const std::vector<UniTensor>& a_tensors,
                const std::vector<UniTensor>& b_tensors, const std::vector<Scalar>& beta_array,
                std::vector<UniTensor>& c_tensors, const std::vector<std::uint64_t>& group_size);
UniTensor det(const UniTensor& value);
UniTensor inv_m(const UniTensor& value);
void inv_m_(UniTensor& value);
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

}  // namespace linalg_hub
}  // namespace cytnx
