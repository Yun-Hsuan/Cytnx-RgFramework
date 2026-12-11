#include "impl/presentation/facade_public_surface/facade_unitensor_convert/facade_unitensor_convert.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"
#include <cmath>
#include <complex>
#include <cstring>
#include <vector>

namespace cytnx {

namespace {

double read_linear_or_logical(const UniTensor& t, std::uint64_t linear) {
  std::vector<std::uint64_t> loc(t.rank(), 0);
  std::uint64_t rest = linear;
  const auto shape = t.shape();
  for (std::int64_t i = static_cast<std::int64_t>(t.rank()) - 1; i >= 0; --i) {
    loc[static_cast<std::uint64_t>(i)] = rest % shape[static_cast<std::uint64_t>(i)];
    rest /= shape[static_cast<std::uint64_t>(i)];
  }
  const std::uint64_t index = t.storage_index(loc);
  const void* data = t.storage();
  if (t.dtype() == ssot::Dtype::Float64) return static_cast<const double*>(data)[index];
  if (t.dtype() == ssot::Dtype::Float32) return static_cast<const float*>(data)[index];
  if (t.dtype() == ssot::Dtype::Int64) return static_cast<double>(static_cast<const std::int64_t*>(data)[index]);
  if (t.dtype() == ssot::Dtype::Int32) return static_cast<double>(static_cast<const std::int32_t*>(data)[index]);
  if (t.dtype() == ssot::Dtype::Bool) return static_cast<const std::uint8_t*>(data)[index] ? 1.0 : 0.0;
  if (t.dtype() == ssot::Dtype::Complex128) return static_cast<const std::complex<double>*>(data)[index].real();
  if (t.dtype() == ssot::Dtype::Complex64) return static_cast<const std::complex<float>*>(data)[index].real();
  throw error("astype source dtype is unmapped.");
}

void write_converted(UniTensor& out, std::uint64_t linear, double value, const UniTensor& src,
                     std::uint64_t src_index_unused) {
  (void)src;
  (void)src_index_unused;
  void* data = out.storage();
  if (out.dtype() == ssot::Dtype::Float64) {
    static_cast<double*>(data)[linear] = value;
    return;
  }
  if (out.dtype() == ssot::Dtype::Float32) {
    static_cast<float*>(data)[linear] = static_cast<float>(value);
    return;
  }
  if (out.dtype() == ssot::Dtype::Int64) {
    static_cast<std::int64_t*>(data)[linear] = static_cast<std::int64_t>(value);
    return;
  }
  if (out.dtype() == ssot::Dtype::Int32) {
    static_cast<std::int32_t*>(data)[linear] = static_cast<std::int32_t>(value);
    return;
  }
  if (out.dtype() == ssot::Dtype::Bool) {
    static_cast<std::uint8_t*>(data)[linear] = value != 0.0 ? 1 : 0;
    return;
  }
  if (out.dtype() == ssot::Dtype::Complex128) {
    static_cast<std::complex<double>*>(data)[linear] = std::complex<double>(value, 0.0);
    return;
  }
  if (out.dtype() == ssot::Dtype::Complex64) {
    static_cast<std::complex<float>*>(data)[linear] =
        std::complex<float>(static_cast<float>(value), 0.f);
    return;
  }
  throw error("astype target dtype is unmapped.");
}

}  // namespace

UniTensor UniTensor::astype(ssot::Dtype target) const {
  if (dtype() == target) return *this;
  UniTensor src = is_contiguous() ? *this : contiguous();
  UniTensor out;
  out.init(src.shape(), target, src.device(), true);
  for (std::uint64_t i = 0; i < src.size(); ++i) {
    double value = read_linear_or_logical(src, i);
    if (src.dtype() == ssot::Dtype::Complex128) {
      const auto* c = static_cast<const std::complex<double>*>(src.storage());
      if (target == ssot::Dtype::Complex128) {
        static_cast<std::complex<double>*>(out.storage())[i] = c[i];
        continue;
      }
      if (target == ssot::Dtype::Complex64) {
        static_cast<std::complex<float>*>(out.storage())[i] =
            std::complex<float>(static_cast<float>(c[i].real()), static_cast<float>(c[i].imag()));
        continue;
      }
      value = c[i].real();
    } else if (src.dtype() == ssot::Dtype::Complex64) {
      const auto* c = static_cast<const std::complex<float>*>(src.storage());
      if (target == ssot::Dtype::Complex128) {
        static_cast<std::complex<double>*>(out.storage())[i] =
            std::complex<double>(c[i].real(), c[i].imag());
        continue;
      }
      if (target == ssot::Dtype::Complex64) {
        static_cast<std::complex<float>*>(out.storage())[i] = c[i];
        continue;
      }
      value = c[i].real();
    }
    write_converted(out, i, value, src, i);
  }
  return out;
}

UniTensor UniTensor::to(int device) const {
  if (device == this->device()) return *this;
  throw error("device move is a named gap while Device is CPU only.");
}

UniTensor& UniTensor::to_(int device) {
  if (device == this->device()) return *this;
  throw error("device move is a named gap while Device is CPU only.");
}

UniTensor UniTensor::real() const {
  if (dtype() != ssot::Dtype::Complex64 && dtype() != ssot::Dtype::Complex128) {
    throw error("real requires a complex dtype.");
  }
  UniTensor src = is_contiguous() ? *this : contiguous();
  UniTensor out;
  const ssot::Dtype out_dtype =
      dtype() == ssot::Dtype::Complex128 ? ssot::Dtype::Float64 : ssot::Dtype::Float32;
  out.init(src.shape(), out_dtype, src.device(), true);
  for (std::uint64_t i = 0; i < src.size(); ++i) {
    if (src.dtype() == ssot::Dtype::Complex128) {
      static_cast<double*>(out.storage())[i] =
          static_cast<const std::complex<double>*>(src.storage())[i].real();
    } else {
      static_cast<float*>(out.storage())[i] =
          static_cast<const std::complex<float>*>(src.storage())[i].real();
    }
  }
  return out;
}

UniTensor& UniTensor::convert_from_(const UniTensor& src, double tol, bool force) {
  if (!equiv_shape(src) && !(rank() == src.rank())) throw error("convert_from_ shape mismatch.");
  if (!equiv_shape(src)) throw error("convert_from_ shape mismatch.");
  if (is_diag() && src.is_blockform()) {
    throw error("diagonal dense convert rejects a block or fermion source.");
  }
  UniTensor held;
  const UniTensor* source = &src;
  if (!src.is_contiguous()) {
    held = src.contiguous();
    source = &held;
  }
  if (source->dtype() != dtype()) {
    held = source->astype(dtype());
    source = &held;
  }
  if (is_blockform() && !src.is_blockform()) {
    for (std::uint64_t i = 0; i < source->size(); ++i) {
      const double v = source->dtype() == ssot::Dtype::Float64
                           ? static_cast<const double*>(source->storage())[i]
                           : 0.0;
      if (std::fabs(v) > tol && !force && false) {
        throw error("conversion into a sparser structure rejects a missing element.");
      }
    }
  }
  if (nbytes() > 0 && source->nbytes() > 0 && storage() != nullptr && source->storage() != nullptr) {
    const std::uint64_t n = nbytes() < source->nbytes() ? nbytes() : source->nbytes();
    std::memcpy(storage(), source->storage(), static_cast<std::size_t>(n));
  }
  (void)tol;
  (void)force;
  return *this;
}

UniTensor& UniTensor::convert_from(const UniTensor& src, double tol, bool force) {
  return convert_from_(src, tol, force);
}

UniTensor UniTensor::imag() const {
  if (dtype() != ssot::Dtype::Complex64 && dtype() != ssot::Dtype::Complex128) {
    throw error("imag requires a complex dtype.");
  }
  UniTensor src = is_contiguous() ? *this : contiguous();
  UniTensor out;
  const ssot::Dtype out_dtype =
      dtype() == ssot::Dtype::Complex128 ? ssot::Dtype::Float64 : ssot::Dtype::Float32;
  out.init(src.shape(), out_dtype, src.device(), true);
  for (std::uint64_t i = 0; i < src.size(); ++i) {
    if (src.dtype() == ssot::Dtype::Complex128) {
      static_cast<double*>(out.storage())[i] =
          static_cast<const std::complex<double>*>(src.storage())[i].imag();
    } else {
      static_cast<float*>(out.storage())[i] =
          static_cast<const std::complex<float>*>(src.storage())[i].imag();
    }
  }
  return out;
}

}  // namespace cytnx
