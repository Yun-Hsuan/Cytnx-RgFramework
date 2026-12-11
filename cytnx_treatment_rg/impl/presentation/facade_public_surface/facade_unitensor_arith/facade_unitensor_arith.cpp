#include "impl/presentation/facade_public_surface/facade_unitensor_arith/facade_unitensor_arith.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"
#include <cmath>
#include <complex>
#include <cstring>
#include <vector>

namespace cytnx {

namespace {

enum class ArithOp { Add, Sub, Mul, Div, Cpr, Mod };

struct Num {
  double re = 0.0;
  double im = 0.0;
};

bool is_complex_dtype(ssot::Dtype dtype) {
  return dtype == ssot::Dtype::Complex64 || dtype == ssot::Dtype::Complex128;
}

int dtype_rank(ssot::Dtype dtype) {
  if (dtype == ssot::Dtype::Complex128) return 1;
  if (dtype == ssot::Dtype::Complex64) return 2;
  if (dtype == ssot::Dtype::Float64) return 3;
  if (dtype == ssot::Dtype::Float32) return 4;
  if (dtype == ssot::Dtype::Int64) return 5;
  if (dtype == ssot::Dtype::Int32) return 6;
  if (dtype == ssot::Dtype::Bool) return 7;
  throw error("arithmetic dtype is unmapped.");
}

ssot::Dtype promote_dtype(ssot::Dtype left, ssot::Dtype right) {
  if (left == right) return left;
  if (is_complex_dtype(left) != is_complex_dtype(right)) {
    const ssot::Dtype real_left =
        left == ssot::Dtype::Complex128 ? ssot::Dtype::Float64
        : left == ssot::Dtype::Complex64 ? ssot::Dtype::Float32
                                         : left;
    const ssot::Dtype real_right =
        right == ssot::Dtype::Complex128 ? ssot::Dtype::Float64
        : right == ssot::Dtype::Complex64 ? ssot::Dtype::Float32
                                          : right;
    const ssot::Dtype real = promote_dtype(real_left, real_right);
    if (real == ssot::Dtype::Float32) return ssot::Dtype::Complex64;
    return ssot::Dtype::Complex128;
  }
  return dtype_rank(left) < dtype_rank(right) ? left : right;
}

ssot::Dtype result_dtype(ssot::Dtype left, ssot::Dtype right, ArithOp op) {
  if (op == ArithOp::Cpr) return ssot::Dtype::Bool;
  const ssot::Dtype promoted = promote_dtype(left, right);
  if (op == ArithOp::Div &&
      (promoted == ssot::Dtype::Int64 || promoted == ssot::Dtype::Int32 ||
       promoted == ssot::Dtype::Bool)) {
    return ssot::Dtype::Float64;
  }
  return promoted;
}

Num read_num(const UniTensor& t, const std::vector<std::uint64_t>& loc) {
  const std::uint64_t index = t.storage_index(loc);
  const void* data = t.storage();
  Num out;
  if (t.dtype() == ssot::Dtype::Float64) {
    out.re = static_cast<const double*>(data)[index];
    return out;
  }
  if (t.dtype() == ssot::Dtype::Float32) {
    out.re = static_cast<const float*>(data)[index];
    return out;
  }
  if (t.dtype() == ssot::Dtype::Int64) {
    out.re = static_cast<double>(static_cast<const std::int64_t*>(data)[index]);
    return out;
  }
  if (t.dtype() == ssot::Dtype::Int32) {
    out.re = static_cast<double>(static_cast<const std::int32_t*>(data)[index]);
    return out;
  }
  if (t.dtype() == ssot::Dtype::Bool) {
    out.re = static_cast<const std::uint8_t*>(data)[index] ? 1.0 : 0.0;
    return out;
  }
  if (t.dtype() == ssot::Dtype::Complex128) {
    const auto v = static_cast<const std::complex<double>*>(data)[index];
    out.re = v.real();
    out.im = v.imag();
    return out;
  }
  if (t.dtype() == ssot::Dtype::Complex64) {
    const auto v = static_cast<const std::complex<float>*>(data)[index];
    out.re = v.real();
    out.im = v.imag();
    return out;
  }
  throw error("elementwise arithmetic dtype is unmapped.");
}

double read_real(const UniTensor& t, const std::vector<std::uint64_t>& loc) {
  return read_num(t, loc).re;
}

void write_num(UniTensor& t, std::uint64_t linear, const Num& value) {
  void* data = t.storage();
  if (t.dtype() == ssot::Dtype::Complex128) {
    static_cast<std::complex<double>*>(data)[linear] = {value.re, value.im};
    return;
  }
  if (t.dtype() == ssot::Dtype::Complex64) {
    static_cast<std::complex<float>*>(data)[linear] = {static_cast<float>(value.re),
                                                       static_cast<float>(value.im)};
    return;
  }
  if (t.dtype() == ssot::Dtype::Float64) {
    static_cast<double*>(data)[linear] = value.re;
    return;
  }
  if (t.dtype() == ssot::Dtype::Float32) {
    static_cast<float*>(data)[linear] = static_cast<float>(value.re);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int64) {
    static_cast<std::int64_t*>(data)[linear] = static_cast<std::int64_t>(value.re);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int32) {
    static_cast<std::int32_t*>(data)[linear] = static_cast<std::int32_t>(value.re);
    return;
  }
  if (t.dtype() == ssot::Dtype::Bool) {
    static_cast<std::uint8_t*>(data)[linear] = value.re != 0.0 ? 1 : 0;
    return;
  }
  throw error("elementwise arithmetic dtype is unmapped.");
}

void write_real(UniTensor& t, std::uint64_t linear, double value) {
  void* data = t.storage();
  if (t.dtype() == ssot::Dtype::Float64) {
    static_cast<double*>(data)[linear] = value;
    return;
  }
  if (t.dtype() == ssot::Dtype::Float32) {
    static_cast<float*>(data)[linear] = static_cast<float>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int64) {
    static_cast<std::int64_t*>(data)[linear] = static_cast<std::int64_t>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int32) {
    static_cast<std::int32_t*>(data)[linear] = static_cast<std::int32_t>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Bool) {
    static_cast<std::uint8_t*>(data)[linear] = value != 0.0 ? 1 : 0;
    return;
  }
  throw error("elementwise arithmetic is defined for real dtypes.");
}

void write_at(UniTensor& t, const std::vector<std::uint64_t>& loc, double value) {
  write_real(t, t.storage_index(loc), value);
}

std::vector<std::uint64_t> locator_of(const UniTensor& t, std::uint64_t linear) {
  std::vector<std::uint64_t> loc(t.rank(), 0);
  std::uint64_t rest = linear;
  const auto shape = t.shape();
  for (std::int64_t i = static_cast<std::int64_t>(t.rank()) - 1; i >= 0; --i) {
    loc[static_cast<std::uint64_t>(i)] = rest % shape[static_cast<std::uint64_t>(i)];
    rest /= shape[static_cast<std::uint64_t>(i)];
  }
  return loc;
}

double apply_op(ArithOp op, double a, double b) {
  if (op == ArithOp::Add) return a + b;
  if (op == ArithOp::Sub) return a - b;
  if (op == ArithOp::Mul) return a * b;
  if (op == ArithOp::Div) return a / b;
  if (op == ArithOp::Cpr) return a == b ? 1.0 : 0.0;
  return std::fmod(a, b);
}

Num apply_num(ArithOp op, const Num& a, const Num& b) {
  Num out;
  if (op == ArithOp::Add) {
    out.re = a.re + b.re;
    out.im = a.im + b.im;
    return out;
  }
  if (op == ArithOp::Sub) {
    out.re = a.re - b.re;
    out.im = a.im - b.im;
    return out;
  }
  if (op == ArithOp::Mul) {
    out.re = a.re * b.re - a.im * b.im;
    out.im = a.re * b.im + a.im * b.re;
    return out;
  }
  if (op == ArithOp::Div) {
    const double den = b.re * b.re + b.im * b.im;
    out.re = (a.re * b.re + a.im * b.im) / den;
    out.im = (a.im * b.re - a.re * b.im) / den;
    return out;
  }
  out.re = apply_op(op, a.re, b.re);
  return out;
}

void check_structure(const UniTensor& left, const UniTensor& right) {
  if (left.uten_type() != right.uten_type()) throw error("arithmetic requires matching kind.");
  if (left.is_tag() != right.is_tag()) throw error("arithmetic requires matching tag state.");
  if (left.is_tag()) {
    const auto lb = left.bonds();
    const auto rb = right.bonds();
    if (lb.size() != rb.size()) throw error("tagged bond count mismatch.");
    for (std::size_t i = 0; i < lb.size(); ++i) {
      if (lb[i].dir() != rb[i].dir()) throw error("tagged bond mismatch faults.");
    }
  }
}

UniTensor elementwise(const UniTensor& left, const UniTensor& right, ArithOp op) {
  check_structure(left, right);
  UniTensor a = left;
  UniTensor b = right;
  if (a.is_diag() && !b.is_diag()) a = a.to_dense();
  if (!a.is_diag() && b.is_diag()) {
    if (!a.equiv_shape(b)) throw error("elementwise shapes must match.");
    UniTensor out = a.clone();
    const auto shape = a.shape();
    if (shape.size() == 2) {
      const std::uint64_t n = shape[0] < shape[1] ? shape[0] : shape[1];
      for (std::uint64_t i = 0; i < n; ++i) {
        write_at(out, {i, i}, apply_op(op, read_real(a, {i, i}), read_real(b, {i, i})));
      }
    }
    return out;
  }
  if (a.is_diag() && b.is_diag()) {
    UniTensor out = a.clone();
    const std::uint64_t n = a.shape()[0];
    for (std::uint64_t i = 0; i < n; ++i) {
      write_at(out, {i, i}, apply_op(op, read_real(a, {i, i}), read_real(b, {i, i})));
    }
    return out;
  }
  if (!a.equiv_shape(b)) throw error("elementwise shapes must match.");
  UniTensor out;
  const ssot::Dtype out_dtype = result_dtype(a.dtype(), b.dtype(), op);
  out.init(a.shape(), out_dtype, a.device(), true);
  for (std::uint64_t i = 0; i < a.size(); ++i) {
    const auto loc = locator_of(a, i);
    write_num(out, i, apply_num(op, read_num(a, loc), read_num(b, loc)));
  }
  if (!a.labels().empty()) out.set_labels(a.labels());
  return out;
}

UniTensor& elementwise_inplace(UniTensor& left, const UniTensor& right, ArithOp op) {
  check_structure(left, right);
  UniTensor rhs = right;
  if (left.same_data(right)) rhs = right.clone();
  if (left.is_diag() && !rhs.is_diag()) left.to_dense_();
  if (!left.is_diag() && rhs.is_diag()) {
    const auto shape = left.shape();
    if (shape.size() == 2) {
      const std::uint64_t n = shape[0] < shape[1] ? shape[0] : shape[1];
      for (std::uint64_t i = 0; i < n; ++i) {
        write_at(left, {i, i}, apply_op(op, read_real(left, {i, i}), read_real(rhs, {i, i})));
      }
    }
    return left;
  }
  if (left.is_diag() && rhs.is_diag()) {
    const std::uint64_t n = left.shape()[0];
    for (std::uint64_t i = 0; i < n; ++i) {
      write_at(left, {i, i}, apply_op(op, read_real(left, {i, i}), read_real(rhs, {i, i})));
    }
    return left;
  }
  if (!left.equiv_shape(rhs)) throw error("elementwise shapes must match.");
  const ssot::Dtype out_dtype = result_dtype(left.dtype(), rhs.dtype(), op);
  if (left.dtype() != out_dtype) left = left.astype(out_dtype);
  if (left.is_contiguous() && rhs.is_contiguous() && left.dtype() == rhs.dtype() &&
      left.dtype() == ssot::Dtype::Float64) {
    auto* dst = static_cast<double*>(left.storage());
    const auto* src = static_cast<const double*>(rhs.storage());
    for (std::uint64_t i = 0; i < left.size(); ++i) dst[i] = apply_op(op, dst[i], src[i]);
    return left;
  }
  for (std::uint64_t i = 0; i < left.size(); ++i) {
    const auto loc = locator_of(left, i);
    write_num(left, left.storage_index(loc), apply_num(op, read_num(left, loc), read_num(rhs, loc)));
  }
  return left;
}

UniTensor scalar_op(const UniTensor& left, const Scalar& rhs, ArithOp op) {
  UniTensor out = left.clone();
  for (std::uint64_t i = 0; i < out.size(); ++i) {
    const auto loc = locator_of(out, i);
    write_at(out, loc, apply_op(op, read_real(out, loc), rhs.real()));
  }
  return out;
}

UniTensor& scalar_inplace(UniTensor& left, const Scalar& rhs, ArithOp op) {
  for (std::uint64_t i = 0; i < left.size(); ++i) {
    const auto loc = locator_of(left, i);
    write_at(left, loc, apply_op(op, read_real(left, loc), rhs.real()));
  }
  return left;
}

}  // namespace

UniTensor UniTensor::add(const UniTensor& rhs) const { return elementwise(*this, rhs, ArithOp::Add); }
UniTensor UniTensor::add(const Scalar& rhs) const { return scalar_op(*this, rhs, ArithOp::Add); }
UniTensor& UniTensor::add_(const UniTensor& rhs) { return elementwise_inplace(*this, rhs, ArithOp::Add); }
UniTensor& UniTensor::add_(const Scalar& rhs) { return scalar_inplace(*this, rhs, ArithOp::Add); }
UniTensor UniTensor::sub(const UniTensor& rhs) const { return elementwise(*this, rhs, ArithOp::Sub); }
UniTensor UniTensor::sub(const Scalar& rhs) const { return scalar_op(*this, rhs, ArithOp::Sub); }
UniTensor& UniTensor::sub_(const UniTensor& rhs) { return elementwise_inplace(*this, rhs, ArithOp::Sub); }
UniTensor& UniTensor::sub_(const Scalar& rhs) { return scalar_inplace(*this, rhs, ArithOp::Sub); }
UniTensor UniTensor::mul(const UniTensor& rhs) const { return elementwise(*this, rhs, ArithOp::Mul); }
UniTensor UniTensor::mul(const Scalar& rhs) const { return scalar_op(*this, rhs, ArithOp::Mul); }
UniTensor& UniTensor::mul_(const UniTensor& rhs) { return elementwise_inplace(*this, rhs, ArithOp::Mul); }
UniTensor& UniTensor::mul_(const Scalar& rhs) { return scalar_inplace(*this, rhs, ArithOp::Mul); }
UniTensor UniTensor::div(const UniTensor& rhs) const { return elementwise(*this, rhs, ArithOp::Div); }
UniTensor UniTensor::div(const Scalar& rhs) const { return scalar_op(*this, rhs, ArithOp::Div); }
UniTensor& UniTensor::div_(const UniTensor& rhs) { return elementwise_inplace(*this, rhs, ArithOp::Div); }
UniTensor& UniTensor::div_(const Scalar& rhs) { return scalar_inplace(*this, rhs, ArithOp::Div); }
UniTensor UniTensor::cpr(const UniTensor& rhs) const { return elementwise(*this, rhs, ArithOp::Cpr); }
UniTensor UniTensor::mod(const UniTensor& rhs) const { return elementwise(*this, rhs, ArithOp::Mod); }

UniTensor UniTensor::operator+(const UniTensor& rhs) const { return add(rhs); }
UniTensor UniTensor::operator-(const UniTensor& rhs) const { return sub(rhs); }
UniTensor UniTensor::operator*(const UniTensor& rhs) const { return mul(rhs); }
UniTensor UniTensor::operator/(const UniTensor& rhs) const { return div(rhs); }
UniTensor& UniTensor::operator+=(const UniTensor& rhs) { return add_(rhs); }
UniTensor& UniTensor::operator-=(const UniTensor& rhs) { return sub_(rhs); }
UniTensor& UniTensor::operator*=(const UniTensor& rhs) { return mul_(rhs); }
UniTensor& UniTensor::operator/=(const UniTensor& rhs) { return div_(rhs); }
UniTensor& UniTensor::operator+=(const Scalar& rhs) { return add_(rhs); }
UniTensor& UniTensor::operator-=(const Scalar& rhs) { return sub_(rhs); }
UniTensor& UniTensor::operator*=(const Scalar& rhs) { return mul_(rhs); }
UniTensor& UniTensor::operator/=(const Scalar& rhs) { return div_(rhs); }

void UniTensor::append(double value) {
  if (!is_contiguous()) contiguous_();
  if (rank() != 1) throw error("scalar append requires rank 1.");
  std::vector<std::uint64_t> next_shape = shape();
  next_shape[0] += 1;
  UniTensor grown;
  grown.init(next_shape, dtype(), device(), true);
  if (nbytes() > 0) std::memcpy(grown.storage(), storage(), static_cast<std::size_t>(nbytes()));
  if (dtype() == ssot::Dtype::Float64) static_cast<double*>(grown.storage())[size()] = value;
  else if (dtype() == ssot::Dtype::Int64) static_cast<std::int64_t*>(grown.storage())[size()] = static_cast<std::int64_t>(value);
  else if (dtype() == ssot::Dtype::Float32) static_cast<float*>(grown.storage())[size()] = static_cast<float>(value);
  else throw error("append conversion is defined for Float64, Float32, and Int64.");
  take_storage_from(grown);
  sync_meta();
}

void UniTensor::append(const UniTensor& rhs) {
  if (!is_contiguous()) contiguous_();
  UniTensor src = rhs.is_contiguous() ? rhs : rhs.contiguous();
  if (rank() == 1) {
    if (src.rank() != 1) throw error("rank-1 append requires a rank-1 container.");
    UniTensor grown;
    grown.init({size() + src.size()}, dtype(), device(), true);
    if (nbytes() > 0) std::memcpy(grown.storage(), storage(), static_cast<std::size_t>(nbytes()));
    UniTensor casted = src.dtype() == dtype() ? src : src.astype(dtype());
    if (casted.nbytes() > 0) {
      std::memcpy(static_cast<std::uint8_t*>(grown.storage()) + nbytes(), casted.storage(),
                  static_cast<std::size_t>(casted.nbytes()));
    }
    take_storage_from(grown);
    sync_meta();
    return;
  }
  if (src.rank() + 1 != rank()) throw error("append requires a container with one fewer leading axis.");
  if (rank() == 2) {
    if (src.rank() != 1 || src.size() != shape()[1]) throw error("rank-2 append requires a matching row.");
    UniTensor grown;
    grown.init({shape()[0] + 1, shape()[1]}, dtype(), device(), true);
    if (nbytes() > 0) std::memcpy(grown.storage(), storage(), static_cast<std::size_t>(nbytes()));
    UniTensor row = src.dtype() == dtype() ? src : src.astype(dtype());
    std::memcpy(static_cast<std::uint8_t*>(grown.storage()) + nbytes(), row.storage(),
                static_cast<std::size_t>(row.nbytes()));
    take_storage_from(grown);
    sync_meta();
    return;
  }
  throw error("append for this rank is not defined.");
}

namespace linalg {

UniTensor add(const UniTensor& left, const UniTensor& right) { return left.add(right); }
UniTensor add(const UniTensor& left, const Scalar& right) { return left.add(right); }
UniTensor add(const Scalar& left, const UniTensor& right) { return right.add(left); }
UniTensor add(const UniTensor& left, double right) { return left.add(Scalar(right)); }
UniTensor add(double left, const UniTensor& right) { return right.add(Scalar(left)); }
UniTensor sub(const UniTensor& left, const UniTensor& right) { return left.sub(right); }
UniTensor sub(const UniTensor& left, const Scalar& right) { return left.sub(right); }
UniTensor sub(const Scalar& left, const UniTensor& right) {
  UniTensor out = right.mul(Scalar(-1.0));
  return out.add(left);
}
UniTensor sub(const UniTensor& left, double right) { return left.sub(Scalar(right)); }
UniTensor sub(double left, const UniTensor& right) { return sub(Scalar(left), right); }
UniTensor mul(const UniTensor& left, const UniTensor& right) { return left.mul(right); }
UniTensor mul(const UniTensor& left, const Scalar& right) { return left.mul(right); }
UniTensor mul(const Scalar& left, const UniTensor& right) { return right.mul(left); }
UniTensor mul(const UniTensor& left, double right) { return left.mul(Scalar(right)); }
UniTensor mul(double left, const UniTensor& right) { return right.mul(Scalar(left)); }
UniTensor div(const UniTensor& left, const UniTensor& right) { return left.div(right); }
UniTensor div(const UniTensor& left, const Scalar& right) { return left.div(right); }
UniTensor div(const Scalar& left, const UniTensor& right) {
  UniTensor ones = right.clone();
  ones.fill(left.real());
  return ones.div(right);
}
UniTensor div(const UniTensor& left, double right) { return left.div(Scalar(right)); }
UniTensor div(double left, const UniTensor& right) { return div(Scalar(left), right); }
UniTensor mod(const UniTensor& left, const UniTensor& right) { return left.mod(right); }
UniTensor mod(const UniTensor& left, const Scalar& right) {
  UniTensor rhs = left.clone();
  rhs.fill(right.real());
  return left.mod(rhs);
}
UniTensor mod(const Scalar& left, const UniTensor& right) {
  UniTensor lhs = right.clone();
  lhs.fill(left.real());
  return lhs.mod(right);
}
UniTensor cpr(const UniTensor& left, const UniTensor& right) { return left.cpr(right); }
UniTensor cpr(const UniTensor& left, const Scalar& right) {
  UniTensor rhs = left.clone();
  rhs.fill(right.real());
  return left.cpr(rhs);
}
UniTensor cpr(const Scalar& left, const UniTensor& right) {
  UniTensor lhs = right.clone();
  lhs.fill(left.real());
  return lhs.cpr(right);
}

void i_add(UniTensor& left, const UniTensor& right) {
  if (right.size() == 1 && left.size() != 1) {
    left.add_(Scalar(right.item()));
    return;
  }
  left.add_(right);
}
void i_add(UniTensor& left, const Scalar& right) { left.add_(right); }
void i_sub(UniTensor& left, const UniTensor& right) {
  if (right.size() == 1 && left.size() != 1) {
    left.sub_(Scalar(right.item()));
    return;
  }
  left.sub_(right);
}
void i_sub(UniTensor& left, const Scalar& right) { left.sub_(right); }
void i_mul(UniTensor& left, const UniTensor& right) {
  if (right.size() == 1 && left.size() != 1) {
    left.mul_(Scalar(right.item()));
    return;
  }
  left.mul_(right);
}
void i_mul(UniTensor& left, const Scalar& right) { left.mul_(right); }
void i_div(UniTensor& left, const UniTensor& right) {
  if (right.size() == 1 && left.size() != 1) {
    left.div_(Scalar(right.item()));
    return;
  }
  left.div_(right);
}
void i_div(UniTensor& left, const Scalar& right) { left.div_(right); }

}  // namespace linalg

UniTensor operator%(const UniTensor& left, const UniTensor& right) { return linalg::mod(left, right); }
UniTensor operator==(const UniTensor& left, const UniTensor& right) { return linalg::cpr(left, right); }
UniTensor operator+(const UniTensor& left, const Scalar& right) { return linalg::add(left, right); }
UniTensor operator+(const Scalar& left, const UniTensor& right) { return linalg::add(left, right); }
UniTensor operator-(const UniTensor& left, const Scalar& right) { return linalg::sub(left, right); }
UniTensor operator-(const Scalar& left, const UniTensor& right) { return linalg::sub(left, right); }
UniTensor operator*(const UniTensor& left, const Scalar& right) { return linalg::mul(left, right); }
UniTensor operator*(const Scalar& left, const UniTensor& right) { return linalg::mul(left, right); }
UniTensor operator/(const UniTensor& left, const Scalar& right) { return linalg::div(left, right); }
UniTensor operator/(const Scalar& left, const UniTensor& right) { return linalg::div(left, right); }
UniTensor operator+(const UniTensor& left, double right) { return linalg::add(left, right); }
UniTensor operator+(double left, const UniTensor& right) { return linalg::add(left, right); }
UniTensor operator-(const UniTensor& left, double right) { return linalg::sub(left, right); }
UniTensor operator-(double left, const UniTensor& right) { return linalg::sub(left, right); }
UniTensor operator*(const UniTensor& left, double right) { return linalg::mul(left, right); }
UniTensor operator*(double left, const UniTensor& right) { return linalg::mul(left, right); }
UniTensor operator/(const UniTensor& left, double right) { return linalg::div(left, right); }
UniTensor operator/(double left, const UniTensor& right) { return linalg::div(left, right); }

}  // namespace cytnx
