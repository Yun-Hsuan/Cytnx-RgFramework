#include "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.hpp"
#include "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_convert/facade_unitensor_convert.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"
#include "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include <cmath>
#include <complex>
#include <cstring>
#include <memory>
#include <vector>

namespace cytnx {

namespace {

bool is_integer_or_bool(ssot::Dtype dtype) {
  return dtype == ssot::Dtype::Bool || dtype == ssot::Dtype::Int32 || dtype == ssot::Dtype::Int64;
}

bool is_complex(ssot::Dtype dtype) {
  return dtype == ssot::Dtype::Complex64 || dtype == ssot::Dtype::Complex128;
}

double read_at_linear(const UniTensor& t, std::uint64_t linear) {
  std::vector<std::uint64_t> loc(t.rank(), 0);
  std::uint64_t rest = linear;
  const auto shape = t.shape();
  for (std::int64_t i = static_cast<std::int64_t>(t.rank()) - 1; i >= 0; --i) {
    loc[static_cast<std::uint64_t>(i)] = rest % shape[static_cast<std::uint64_t>(i)];
    rest /= shape[static_cast<std::uint64_t>(i)];
  }
  const std::uint64_t index = t.storage_index(loc);
  if (t.dtype() == ssot::Dtype::Float64) return static_cast<const double*>(t.storage())[index];
  if (t.dtype() == ssot::Dtype::Int64) return static_cast<double>(static_cast<const std::int64_t*>(t.storage())[index]);
  if (t.dtype() == ssot::Dtype::Float32) return static_cast<const float*>(t.storage())[index];
  if (t.dtype() == ssot::Dtype::Int32) return static_cast<double>(static_cast<const std::int32_t*>(t.storage())[index]);
  throw error("wrapper is defined for real Float64, Float32, and Int64.");
}

void write_linear(UniTensor& t, std::uint64_t linear, double value) {
  if (t.dtype() == ssot::Dtype::Float64) static_cast<double*>(t.storage())[linear] = value;
  else if (t.dtype() == ssot::Dtype::Int64) static_cast<std::int64_t*>(t.storage())[linear] = static_cast<std::int64_t>(value);
  else if (t.dtype() == ssot::Dtype::Float32) static_cast<float*>(t.storage())[linear] = static_cast<float>(value);
  else throw error("wrapper write is defined for real Float64, Float32, and Int64.");
}

std::uint64_t stored_count(const UniTensor& t) {
  const std::uint64_t width = ssot::dtype_nbytes(t.dtype());
  return width == 0 ? 0 : t.nbytes() / width;
}

void promote_if_needed(UniTensor& t) {
  if (!is_integer_or_bool(t.dtype())) return;
  UniTensor promoted = t.is_contiguous() ? t.astype(ssot::Dtype::Float64)
                                         : t.contiguous().astype(ssot::Dtype::Float64);
  t = promoted;
}

void apply_inv_storage(UniTensor& t, double clip) {
  const std::uint64_t n = stored_count(t);
  if (t.dtype() == ssot::Dtype::Float64) {
    auto* p = static_cast<double*>(t.storage());
    for (std::uint64_t i = 0; i < n; ++i) {
      if (clip >= 0.0 && std::fabs(p[i]) <= clip) p[i] = 0.0;
      else p[i] = 1.0 / p[i];
    }
    return;
  }
  if (t.dtype() == ssot::Dtype::Float32) {
    auto* p = static_cast<float*>(t.storage());
    for (std::uint64_t i = 0; i < n; ++i) {
      if (clip >= 0.0 && std::fabs(p[i]) <= clip) p[i] = 0.f;
      else p[i] = 1.f / p[i];
    }
    return;
  }
  if (t.dtype() == ssot::Dtype::Complex128) {
    auto* p = static_cast<std::complex<double>*>(t.storage());
    for (std::uint64_t i = 0; i < n; ++i) {
      if (clip >= 0.0 && std::abs(p[i]) <= clip) p[i] = {0.0, 0.0};
      else p[i] = 1.0 / p[i];
    }
    return;
  }
  if (t.dtype() == ssot::Dtype::Complex64) {
    auto* p = static_cast<std::complex<float>*>(t.storage());
    for (std::uint64_t i = 0; i < n; ++i) {
      if (clip >= 0.0 && std::abs(p[i]) <= clip) p[i] = {0.f, 0.f};
      else p[i] = 1.f / p[i];
    }
    return;
  }
  throw error("inv_ is defined for floating and complex dtypes after promotion.");
}

void apply_pow_storage(UniTensor& t, double exponent) {
  const std::uint64_t n = stored_count(t);
  if (t.dtype() == ssot::Dtype::Float64) {
    auto* p = static_cast<double*>(t.storage());
    for (std::uint64_t i = 0; i < n; ++i) p[i] = std::pow(p[i], exponent);
    return;
  }
  if (t.dtype() == ssot::Dtype::Float32) {
    auto* p = static_cast<float*>(t.storage());
    for (std::uint64_t i = 0; i < n; ++i) p[i] = static_cast<float>(std::pow(p[i], exponent));
    return;
  }
  if (t.dtype() == ssot::Dtype::Complex128) {
    auto* p = static_cast<std::complex<double>*>(t.storage());
    for (std::uint64_t i = 0; i < n; ++i) p[i] = std::pow(p[i], exponent);
    return;
  }
  if (t.dtype() == ssot::Dtype::Complex64) {
    auto* p = static_cast<std::complex<float>*>(t.storage());
    for (std::uint64_t i = 0; i < n; ++i) {
      p[i] = std::pow(p[i], static_cast<float>(exponent));
    }
    return;
  }
  throw error("pow_ is defined for floating and complex dtypes after promotion.");
}

void promote_blocks_if_needed(UniTensor& t) {
  if (!t.is_blockform()) promote_if_needed(t);
}

void apply_blocks_or_dense(UniTensor& t, void (*dense_inv)(UniTensor&, double), double clip,
                           void (*dense_pow)(UniTensor&, double), double exponent, bool do_pow) {
  if (!t.is_blockform()) {
    UniTensor view = t.get_block_();
    if (do_pow) dense_pow(view, exponent);
    else dense_inv(view, clip);
    return;
  }
  auto blocks = t.get_blocks_();
  for (UniTensor& block : blocks) {
    if (do_pow) dense_pow(block, exponent);
    else dense_inv(block, clip);
  }
}

void apply_conj_storage(UniTensor& t) {
  const std::uint64_t n = stored_count(t);
  if (!is_complex(t.dtype())) return;
  if (t.dtype() == ssot::Dtype::Complex128) {
    auto* p = static_cast<std::complex<double>*>(t.storage());
    for (std::uint64_t i = 0; i < n; ++i) p[i] = {p[i].real(), -p[i].imag()};
    return;
  }
  auto* p = static_cast<std::complex<float>*>(t.storage());
  for (std::uint64_t i = 0; i < n; ++i) p[i] = {p[i].real(), -p[i].imag()};
}

void for_each_block_inplace(UniTensor& t, void (*fn)(UniTensor&)) {
  if (!t.is_blockform()) {
    UniTensor view = t.get_block_();
    fn(view);
    return;
  }
  auto blocks = t.get_blocks_();
  for (UniTensor& block : blocks) fn(block);
}

}  // namespace

UniTensor UniTensor::conj() const {
  UniTensor out = clone();
  out.conj_();
  return out;
}

UniTensor& UniTensor::conj_() {
  apply_conj_storage(*this);
  if (is_blockform()) {
    auto blocks = get_blocks_();
    for (UniTensor& block : blocks) apply_conj_storage(block);
  }
  return *this;
}

UniTensor UniTensor::trace() const {
  if (rank() != 2) throw error("trace requires rank 2.");
  if (shape()[0] != shape()[1]) throw error("trace requires a square matrix.");
  UniTensor out;
  out.init({}, dtype(), device(), true);
  double sum = 0.0;
  if (is_diag()) {
    const std::uint64_t n = shape()[0];
    for (std::uint64_t i = 0; i < n; ++i) sum += read_at_linear(*this, i);
  } else {
    for (std::uint64_t i = 0; i < shape()[0]; ++i) sum += read_at_linear(*this, i * shape()[1] + i);
  }
  write_linear(out, 0, sum);
  return out;
}

UniTensor UniTensor::trace(std::int64_t a, std::int64_t b) const {
  if (a == b) throw error("trace axes must differ.");
  if (a < 0) a += static_cast<std::int64_t>(rank());
  if (b < 0) b += static_cast<std::int64_t>(rank());
  if (a < 0 || b < 0 || static_cast<std::uint64_t>(a) >= rank() ||
      static_cast<std::uint64_t>(b) >= rank()) {
    throw error("trace axis is out of range.");
  }
  if (shape()[static_cast<std::size_t>(a)] != shape()[static_cast<std::size_t>(b)]) {
    throw error("trace axes must have equal dimension.");
  }
  if (rank() == 2) return trace();
  if (is_braket_form()) {
    const auto bd = bonds();
    const bool ab = bd[static_cast<std::size_t>(a)].dir() == ssot::BondDir::Bra;
    const bool bb = bd[static_cast<std::size_t>(b)].dir() == ssot::BondDir::Bra;
    if (ab == bb) throw error("braket trace requires one bra and one ket.");
  }
  const std::uint64_t ax_a = static_cast<std::uint64_t>(a);
  const std::uint64_t ax_b = static_cast<std::uint64_t>(b);
  std::vector<std::uint64_t> kept;
  std::vector<std::string> kept_labels;
  const auto labs = labels();
  for (std::uint64_t i = 0; i < rank(); ++i) {
    if (i == ax_a || i == ax_b) continue;
    kept.push_back(shape()[i]);
    if (i < labs.size()) kept_labels.push_back(labs[i]);
  }
  UniTensor out;
  out.init(kept, dtype(), device(), true);
  const std::uint64_t dim = shape()[ax_a];
  const std::uint64_t n = out.size();
  for (std::uint64_t linear = 0; linear < n; ++linear) {
    std::vector<std::uint64_t> out_loc(out.rank(), 0);
    std::uint64_t rest = linear;
    for (std::int64_t i = static_cast<std::int64_t>(out.rank()) - 1; i >= 0; --i) {
      out_loc[static_cast<std::uint64_t>(i)] = rest % out.shape()[static_cast<std::uint64_t>(i)];
      rest /= out.shape()[static_cast<std::uint64_t>(i)];
    }
    double sum = 0.0;
    for (std::uint64_t k = 0; k < dim; ++k) {
      std::vector<std::uint64_t> src(rank(), 0);
      std::uint64_t cursor = 0;
      for (std::uint64_t i = 0; i < rank(); ++i) {
        if (i == ax_a || i == ax_b) src[i] = k;
        else src[i] = out_loc[cursor++];
      }
      sum += read_at_linear(*this, storage_index(src));
    }
    write_linear(out, linear, sum);
  }
  if (!kept_labels.empty()) out.set_labels(kept_labels);
  std::uint64_t next_row = rowrank();
  if (ax_a < rowrank()) --next_row;
  if (ax_b < rowrank()) --next_row;
  out.set_rowrank_(next_row);
  return out;
}

UniTensor UniTensor::trace(const std::string& a, const std::string& b) const {
  return trace(get_index(a), get_index(b));
}

UniTensor& UniTensor::trace_(std::int64_t a, std::int64_t b) {
  UniTensor traced = trace(a, b);
  take_trace_from(traced);
  sync_meta();
  return *this;
}

UniTensor& UniTensor::trace_(const std::string& a, const std::string& b) {
  return trace_(get_index(a), get_index(b));
}

Scalar UniTensor::norm() const {
  double sum = 0.0;
  const std::uint64_t n = stored_count(*this);
  if (dtype() == ssot::Dtype::Float64 && is_contiguous()) {
    const auto* p = static_cast<const double*>(storage());
    for (std::uint64_t i = 0; i < n; ++i) sum += p[i] * p[i];
    return Scalar(std::sqrt(sum));
  }
  for (std::uint64_t i = 0; i < size(); ++i) {
    const double v = read_at_linear(*this, i);
    sum += v * v;
  }
  return Scalar(std::sqrt(sum));
}

UniTensor UniTensor::norm_tensor() const {
  UniTensor out;
  out.init({}, dtype(), device(), true);
  write_linear(out, 0, norm());
  return out;
}

UniTensor UniTensor::abs() const {
  UniTensor out;
  out.init(shape(), dtype(), device(), true);
  for (std::uint64_t i = 0; i < size(); ++i) write_linear(out, i, std::fabs(read_at_linear(*this, i)));
  return out;
}

UniTensor& UniTensor::abs_() {
  if (dtype() == ssot::Dtype::Bool) return *this;
  if (is_complex(dtype())) {
    const ssot::Dtype real_dt =
        dtype() == ssot::Dtype::Complex128 ? ssot::Dtype::Float64 : ssot::Dtype::Float32;
    UniTensor out;
    out.init(shape(), real_dt, device(), true);
    const std::uint64_t n = size();
    if (dtype() == ssot::Dtype::Complex128) {
      const auto* src = static_cast<const std::complex<double>*>(storage());
      auto* dst = static_cast<double*>(out.storage());
      for (std::uint64_t i = 0; i < n; ++i) dst[i] = std::abs(src[i]);
    } else {
      const auto* src = static_cast<const std::complex<float>*>(storage());
      auto* dst = static_cast<float*>(out.storage());
      for (std::uint64_t i = 0; i < n; ++i) dst[i] = std::abs(src[i]);
    }
    *this = out;
    return *this;
  }
  auto apply_real_abs = [](UniTensor& t) {
    const std::uint64_t n = stored_count(t);
    if (t.dtype() == ssot::Dtype::Float64) {
      auto* p = static_cast<double*>(t.storage());
      for (std::uint64_t i = 0; i < n; ++i) p[i] = std::fabs(p[i]);
      return;
    }
    if (t.dtype() == ssot::Dtype::Float32) {
      auto* p = static_cast<float*>(t.storage());
      for (std::uint64_t i = 0; i < n; ++i) p[i] = std::fabs(p[i]);
      return;
    }
    if (t.dtype() == ssot::Dtype::Int64) {
      auto* p = static_cast<std::int64_t*>(t.storage());
      for (std::uint64_t i = 0; i < n; ++i) p[i] = p[i] < 0 ? -p[i] : p[i];
      return;
    }
    if (t.dtype() == ssot::Dtype::Int32) {
      auto* p = static_cast<std::int32_t*>(t.storage());
      for (std::uint64_t i = 0; i < n; ++i) p[i] = p[i] < 0 ? -p[i] : p[i];
      return;
    }
  };
  if (is_blockform()) {
    auto blocks = get_blocks_();
    for (UniTensor& block : blocks) apply_real_abs(block);
    return *this;
  }
  apply_real_abs(*this);
  return *this;
}

UniTensor UniTensor::exp() const {
  UniTensor out;
  out.init(shape(), dtype(), device(), true);
  for (std::uint64_t i = 0; i < size(); ++i) write_linear(out, i, std::exp(read_at_linear(*this, i)));
  return out;
}

UniTensor& UniTensor::exp_() {
  promote_if_needed(*this);
  auto apply_exp = [](UniTensor& t) {
    const std::uint64_t n = stored_count(t);
    if (t.dtype() == ssot::Dtype::Float64) {
      auto* p = static_cast<double*>(t.storage());
      for (std::uint64_t i = 0; i < n; ++i) p[i] = std::exp(p[i]);
      return;
    }
    if (t.dtype() == ssot::Dtype::Float32) {
      auto* p = static_cast<float*>(t.storage());
      for (std::uint64_t i = 0; i < n; ++i) p[i] = std::exp(p[i]);
      return;
    }
    if (t.dtype() == ssot::Dtype::Complex128) {
      auto* p = static_cast<std::complex<double>*>(t.storage());
      for (std::uint64_t i = 0; i < n; ++i) p[i] = std::exp(p[i]);
      return;
    }
    if (t.dtype() == ssot::Dtype::Complex64) {
      auto* p = static_cast<std::complex<float>*>(t.storage());
      for (std::uint64_t i = 0; i < n; ++i) p[i] = std::exp(p[i]);
      return;
    }
    throw error("exp_ is defined for floating and complex dtypes after promotion.");
  };
  if (is_blockform()) {
    auto blocks = get_blocks_();
    for (UniTensor& block : blocks) apply_exp(block);
    return *this;
  }
  apply_exp(*this);
  return *this;
}

UniTensor UniTensor::pow(double exponent) const {
  UniTensor out = clone();
  out.pow_(exponent);
  return out;
}

UniTensor& UniTensor::pow_(double exponent) {
  if (is_blockform() && is_integer_or_bool(dtype())) {
    auto blocks = get_blocks_();
    for (std::size_t i = 0; i < blocks.size(); ++i) {
      UniTensor promoted = blocks[i].astype(ssot::Dtype::Float64);
      auto owned = std::shared_ptr<std::vector<std::uint8_t>>(
          new std::vector<std::uint8_t>(static_cast<std::size_t>(promoted.nbytes())),
          [](std::vector<std::uint8_t>* p) { delete p; });
      if (promoted.nbytes() > 0) {
        std::memcpy(owned->data(), promoted.storage(), static_cast<std::size_t>(promoted.nbytes()));
      }
      replace_sector_buffer(i, owned, owned->data(), promoted.nbytes());
    }
    assign_dtype(ssot::Dtype::Float64);
    sync_meta();
  } else if (!is_blockform()) {
    promote_if_needed(*this);
  }
  apply_blocks_or_dense(*this, apply_inv_storage, -1.0, apply_pow_storage, exponent, true);
  return *this;
}

UniTensor UniTensor::inv(double clip) const {
  UniTensor out = clone();
  out.inv_(clip);
  return out;
}

UniTensor& UniTensor::inv_(double clip) {
  if (is_blockform() && is_integer_or_bool(dtype())) {
    auto blocks = get_blocks_();
    for (std::size_t i = 0; i < blocks.size(); ++i) {
      UniTensor promoted = blocks[i].astype(ssot::Dtype::Float64);
      auto owned = std::shared_ptr<std::vector<std::uint8_t>>(
          new std::vector<std::uint8_t>(static_cast<std::size_t>(promoted.nbytes())),
          [](std::vector<std::uint8_t>* p) { delete p; });
      if (promoted.nbytes() > 0) {
        std::memcpy(owned->data(), promoted.storage(), static_cast<std::size_t>(promoted.nbytes()));
      }
      replace_sector_buffer(i, owned, owned->data(), promoted.nbytes());
    }
    assign_dtype(ssot::Dtype::Float64);
    sync_meta();
  } else if (!is_blockform()) {
    promote_if_needed(*this);
  }
  apply_blocks_or_dense(*this, apply_inv_storage, clip, apply_pow_storage, 1.0, false);
  return *this;
}

UniTensor UniTensor::transpose() const {
  UniTensor out = clone();
  out.transpose_();
  return out;
}

UniTensor& UniTensor::transpose_() {
  std::vector<std::uint64_t> axes(rank());
  for (std::uint64_t i = 0; i < rank(); ++i) axes[i] = rank() - 1 - i;
  if (is_tag()) {
    for (std::uint64_t i = 0; i < rank(); ++i) {
      Bond current = bond(i);
      bond_(i) = current.redirect();
    }
    permute_(axes);
    set_rowrank_(rank() - rowrank());
    return *this;
  }
  permute_(axes);
  return *this;
}

UniTensor UniTensor::dagger() const {
  UniTensor out = clone();
  out.dagger_();
  return out;
}

UniTensor& UniTensor::dagger_() {
  conj_();
  transpose_();
  return *this;
}

UniTensor UniTensor::normalize() const {
  UniTensor out = clone();
  out.normalize_();
  return out;
}

UniTensor& UniTensor::normalize_() {
  const double nrm = static_cast<double>(norm());
  if (nrm == 0.0) throw error("normalize rejects a zero norm.");
  const std::uint64_t n = stored_count(*this);
  if (dtype() == ssot::Dtype::Float64) {
    auto* p = static_cast<double*>(storage());
    for (std::uint64_t i = 0; i < n; ++i) p[i] /= nrm;
    return *this;
  }
  for (std::uint64_t i = 0; i < n; ++i) write_linear(*this, i, read_at_linear(*this, i) / nrm);
  return *this;
}

double UniTensor::max() const {
  if (size() == 0) throw error("max requires a nonempty container.");
  double best = read_at_linear(*this, 0);
  for (std::uint64_t i = 1; i < size(); ++i) {
    const double v = read_at_linear(*this, i);
    if (v > best) best = v;
  }
  return best;
}

double UniTensor::min() const {
  if (size() == 0) throw error("min requires a nonempty container.");
  double best = read_at_linear(*this, 0);
  for (std::uint64_t i = 1; i < size(); ++i) {
    const double v = read_at_linear(*this, i);
    if (v < best) best = v;
  }
  return best;
}

std::vector<UniTensor> UniTensor::svd() const {
  // SVD factor layout stays named for human review and follows baseline packing.
  return linalg::svd(*this, true);
}

std::vector<UniTensor> UniTensor::eigh() const {
  // eigh triangle convention stays named for human review and follows baseline packing.
  return linalg::eigh(*this, true, false);
}

UniTensor UniTensor::inv_m() const { return linalg::inv_m(*this); }

UniTensor& UniTensor::inv_m_() {
  if (is_integer_or_bool(dtype())) {
    UniTensor promoted = contiguous().astype(ssot::Dtype::Float64);
    *this = promoted;
  }
  const bool was_contiguous = is_contiguous();
  UniTensor work = was_contiguous ? get_block_() : get_block().contiguous();
  const auto original = shape();
  std::uint64_t rows = 1;
  if (rank() == 2) {
    rows = original.empty() ? 0 : original[0];
  } else {
    for (std::uint64_t i = 0; i < rowrank() && i < original.size(); ++i) rows *= original[i];
  }
  const std::uint64_t cols = rows == 0 ? 0 : size() / rows;
  if (rows == 0 || rows != cols) throw error("inv_m_ requires a square matrix.");
  work.reshape_({static_cast<std::int64_t>(rows), static_cast<std::int64_t>(cols)});
  if (work.dtype() == ssot::Dtype::Float64) {
    auto* p = static_cast<double*>(work.storage());
    if (rows == 1) {
      p[0] = 1.0 / p[0];
    } else if (rows == 2) {
      const double det = p[0] * p[3] - p[1] * p[2];
      if (det == 0.0) throw error("inv_m_ rejects a singular matrix.");
      const double a = p[0];
      const double b = p[1];
      const double c = p[2];
      const double d = p[3];
      p[0] = d / det;
      p[1] = -b / det;
      p[2] = -c / det;
      p[3] = a / det;
    } else {
      const auto code = conn_presentation_modeling::adapt_forward_invm_inplace(
          work.dtype(), work.layout(), work.storage());
      if (code != ssot::ErrorCode::Ok) throw error("inv_m_ inverse failed.");
    }
  } else {
    const auto code = conn_presentation_modeling::adapt_forward_invm_inplace(
        work.dtype(), work.layout(), work.storage());
    if (code != ssot::ErrorCode::Ok) throw error("inv_m_ inverse failed.");
  }
  std::vector<std::int64_t> back;
  for (std::uint64_t d : original) back.push_back(static_cast<std::int64_t>(d));
  work.reshape_(back);
  if (!was_contiguous) {
    if (nbytes() == work.nbytes() && storage() != nullptr && work.storage() != nullptr) {
      std::memcpy(storage(), work.storage(), static_cast<std::size_t>(nbytes()));
    } else {
      take_storage_from(work);
      sync_meta();
    }
  }
  return *this;
}

UniTensor UniTensor::det() const { return linalg::det(*this); }

}  // namespace cytnx
