#include "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
#include "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_expm_free/linalg_expm_free.hpp"

namespace cytnx {
namespace linalg {

UniTensor gemm(double alpha, const UniTensor& left, const UniTensor& right) {
  return linalg_hub::gemm(alpha, left, right);
}

UniTensor gemm(const Scalar& a, const UniTensor& x, const UniTensor& y) {
  return linalg_hub::gemm(a, x, y);
}

void gemm_(const Scalar& a, const UniTensor& x, const UniTensor& y, const Scalar& b, UniTensor& c) {
  linalg_hub::gemm_(a, x, y, b, c);
}

void gemm_batch(const std::vector<Scalar>& alpha_array, const std::vector<UniTensor>& a_tensors,
                const std::vector<UniTensor>& b_tensors, const std::vector<Scalar>& beta_array,
                std::vector<UniTensor>& c_tensors, const std::vector<std::uint64_t>& group_size) {
  linalg_hub::gemm_batch(alpha_array, a_tensors, b_tensors, beta_array, c_tensors, group_size);
}

UniTensor det(const UniTensor& value) { return linalg_hub::det(value); }
UniTensor inv_m(const UniTensor& value) { return linalg_hub::inv_m(value); }
void inv_m_(UniTensor& value) { linalg_hub::inv_m_(value); }
UniTensor inv(const UniTensor& value, double clip) { return linalg_hub::inv(value, clip); }
UniTensor& inv_(UniTensor& value, double clip) { return linalg_hub::inv_(value, clip); }
UniTensor conj(const UniTensor& value) { return linalg_hub::conj(value); }
UniTensor& conj_(UniTensor& value) { return linalg_hub::conj_(value); }
UniTensor exp(const UniTensor& value) { return linalg_hub::exp(value); }
UniTensor& exp_(UniTensor& value) { return linalg_hub::exp_(value); }
UniTensor expf(const UniTensor& value) { return linalg_hub::expf(value); }
UniTensor& expf_(UniTensor& value) { return linalg_hub::expf_(value); }
UniTensor pow(const UniTensor& value, double exponent) { return linalg_hub::pow(value, exponent); }
UniTensor pow(const UniTensor& value, const Scalar& exponent) { return linalg_hub::pow(value, exponent); }
UniTensor& pow_(UniTensor& value, double exponent) { return linalg_hub::pow_(value, exponent); }
UniTensor& pow_(UniTensor& value, const Scalar& exponent) { return linalg_hub::pow_(value, exponent); }
UniTensor abs(const UniTensor& value) { return linalg_hub::abs(value); }
UniTensor& abs_(UniTensor& value) { return linalg_hub::abs_(value); }
UniTensor norm_tensor(const UniTensor& value) { return linalg_hub::norm_tensor(value); }
Scalar norm(const UniTensor& value) { return linalg_hub::norm(value); }
UniTensor trace(const UniTensor& value, std::int64_t a, std::int64_t b) {
  return linalg_hub::trace(value, a, b);
}
UniTensor trace(const UniTensor& value, const std::string& a, const std::string& b) {
  return linalg_hub::trace(value, a, b);
}
UniTensor min(const UniTensor& value) { return linalg_hub::min(value); }
UniTensor max(const UniTensor& value) { return linalg_hub::max(value); }
UniTensor sum(const UniTensor& value) { return linalg_hub::sum(value); }

}  // namespace linalg
}  // namespace cytnx
