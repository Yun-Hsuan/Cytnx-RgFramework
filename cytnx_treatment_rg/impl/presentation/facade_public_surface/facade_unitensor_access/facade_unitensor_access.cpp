#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
#include <cstring>
#include <vector>

namespace cytnx {

namespace {

double read_as_double(const UniTensor& t, std::uint64_t index) {
  const void* data = t.storage();
  if (t.dtype() == ssot::Dtype::Float64) return static_cast<const double*>(data)[index];
  if (t.dtype() == ssot::Dtype::Float32) return static_cast<const float*>(data)[index];
  if (t.dtype() == ssot::Dtype::Int64) return static_cast<double>(static_cast<const std::int64_t*>(data)[index]);
  if (t.dtype() == ssot::Dtype::Int32) return static_cast<double>(static_cast<const std::int32_t*>(data)[index]);
  if (t.dtype() == ssot::Dtype::Bool) return static_cast<const std::uint8_t*>(data)[index] ? 1.0 : 0.0;
  throw error("item conversion is defined for real dtypes.");
}

void write_as_double(UniTensor& t, std::uint64_t index, double value) {
  void* data = t.storage();
  if (t.dtype() == ssot::Dtype::Float64) {
    static_cast<double*>(data)[index] = value;
    return;
  }
  if (t.dtype() == ssot::Dtype::Float32) {
    static_cast<float*>(data)[index] = static_cast<float>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int64) {
    static_cast<std::int64_t*>(data)[index] = static_cast<std::int64_t>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int32) {
    static_cast<std::int32_t*>(data)[index] = static_cast<std::int32_t>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Bool) {
    static_cast<std::uint8_t*>(data)[index] = value != 0.0 ? 1 : 0;
    return;
  }
  throw error("fill conversion is defined for real dtypes.");
}

struct AxisSel {
  std::int64_t begin = 0;
  std::int64_t end = 0;
  bool single = false;
};

AxisSel decode_axis(const std::vector<std::int64_t>& spec, std::uint64_t dim) {
  AxisSel sel;
  if (spec.empty()) {
    sel.begin = 0;
    sel.end = static_cast<std::int64_t>(dim);
    return sel;
  }
  if (spec.size() == 1) {
    std::int64_t idx = spec[0];
    if (idx < 0) idx += static_cast<std::int64_t>(dim);
    if (idx < 0 || idx >= static_cast<std::int64_t>(dim)) throw error("index is out of range.");
    sel.begin = idx;
    sel.end = idx + 1;
    sel.single = true;
    return sel;
  }
  if (spec.size() == 2) {
    sel.begin = spec[0];
    sel.end = spec[1];
    if (sel.begin < 0) sel.begin += static_cast<std::int64_t>(dim);
    if (sel.end < 0) sel.end += static_cast<std::int64_t>(dim);
    if (sel.begin < 0) sel.begin = 0;
    if (sel.end > static_cast<std::int64_t>(dim)) sel.end = static_cast<std::int64_t>(dim);
    if (sel.begin > sel.end) throw error("slice range is invalid.");
    return sel;
  }
  throw error("accessor spec is invalid.");
}

}  // namespace

double UniTensor::item() const {
  if (is_blockform()) {
    if (!is_scalar()) throw error("block item requires a scalar container.");
  }
  if (!is_diag() && size() != 1) throw error("item requires exactly one element.");
  if (is_diag() && size() != 1 && rank() != 0) {
    if (nbytes() != ssot::dtype_nbytes(dtype())) throw error("item requires exactly one element.");
  }
  return read_as_double(*this, 0);
}

void UniTensor::fill(double value) {
  const std::uint64_t width = ssot::dtype_nbytes(dtype());
  const std::uint64_t n = width == 0 ? 0 : nbytes() / width;
  if (is_contiguous()) {
    for (std::uint64_t i = 0; i < n; ++i) write_as_double(*this, i, value);
    return;
  }
  throw error("fill requires a contiguous container.");
}

UniTensor UniTensor::get(const std::vector<std::vector<std::int64_t>>& accessors) const {
  if (accessors.size() != rank()) throw error("accessor rank mismatch.");
  std::vector<AxisSel> sels(rank());
  std::vector<std::uint64_t> out_shape;
  for (std::uint64_t i = 0; i < rank(); ++i) {
    sels[i] = decode_axis(accessors[i], shape()[i]);
    if (!sels[i].single) {
      out_shape.push_back(static_cast<std::uint64_t>(sels[i].end - sels[i].begin));
    }
  }
  UniTensor out;
  out.init(out_shape, dtype(), device(), true);
  const std::uint64_t n = out.size();
  const std::uint64_t width = ssot::dtype_nbytes(dtype());
  for (std::uint64_t linear = 0; linear < n; ++linear) {
    std::vector<std::uint64_t> out_loc(out.rank(), 0);
    std::uint64_t rest = linear;
    for (std::int64_t i = static_cast<std::int64_t>(out.rank()) - 1; i >= 0; --i) {
      out_loc[static_cast<std::uint64_t>(i)] = rest % out.shape()[static_cast<std::uint64_t>(i)];
      rest /= out.shape()[static_cast<std::uint64_t>(i)];
    }
    std::vector<std::uint64_t> src_loc(rank(), 0);
    std::uint64_t cursor = 0;
    for (std::uint64_t i = 0; i < rank(); ++i) {
      if (sels[i].single) {
        src_loc[i] = static_cast<std::uint64_t>(sels[i].begin);
      } else {
        src_loc[i] = static_cast<std::uint64_t>(sels[i].begin) + out_loc[cursor++];
      }
    }
    const std::uint64_t src_index = storage_index(src_loc);
    if (out.rank() == 0) {
      std::memcpy(out.storage(), static_cast<const std::uint8_t*>(storage()) + src_index * width,
                  static_cast<std::size_t>(width));
      break;
    }
    std::memcpy(static_cast<std::uint8_t*>(out.storage()) + linear * width,
                static_cast<const std::uint8_t*>(storage()) + src_index * width,
                static_cast<std::size_t>(width));
  }
  return out;
}

void UniTensor::set(const std::vector<std::vector<std::int64_t>>& accessors, double value) {
  if (accessors.size() != rank()) throw error("accessor rank mismatch.");
  std::vector<AxisSel> sels(rank());
  std::vector<std::uint64_t> span_shape;
  for (std::uint64_t i = 0; i < rank(); ++i) {
    sels[i] = decode_axis(accessors[i], shape()[i]);
    if (!sels[i].single) span_shape.push_back(static_cast<std::uint64_t>(sels[i].end - sels[i].begin));
  }
  std::uint64_t n = 1;
  for (std::uint64_t d : span_shape) n *= d;
  if (span_shape.empty()) n = 1;
  for (std::uint64_t linear = 0; linear < n; ++linear) {
    std::vector<std::uint64_t> span_loc(span_shape.size(), 0);
    std::uint64_t rest = linear;
    for (std::int64_t i = static_cast<std::int64_t>(span_shape.size()) - 1; i >= 0; --i) {
      span_loc[static_cast<std::uint64_t>(i)] = rest % span_shape[static_cast<std::uint64_t>(i)];
      rest /= span_shape[static_cast<std::uint64_t>(i)];
    }
    std::vector<std::uint64_t> dst_loc(rank(), 0);
    std::uint64_t cursor = 0;
    for (std::uint64_t i = 0; i < rank(); ++i) {
      if (sels[i].single) dst_loc[i] = static_cast<std::uint64_t>(sels[i].begin);
      else dst_loc[i] = static_cast<std::uint64_t>(sels[i].begin) + span_loc[cursor++];
    }
    write_as_double(*this, storage_index(dst_loc), value);
  }
}

void UniTensor::set(const std::vector<std::vector<std::int64_t>>& accessors, const UniTensor& value) {
  UniTensor copied = value.clone();
  if (accessors.size() != rank()) throw error("accessor rank mismatch.");
  std::vector<AxisSel> sels(rank());
  std::vector<std::uint64_t> span_shape;
  for (std::uint64_t i = 0; i < rank(); ++i) {
    sels[i] = decode_axis(accessors[i], shape()[i]);
    if (!sels[i].single) span_shape.push_back(static_cast<std::uint64_t>(sels[i].end - sels[i].begin));
  }
  if (copied.rank() != span_shape.size() && !(copied.size() == 1)) {
    throw error("set source shape does not match the slice.");
  }
  const std::uint64_t n = copied.size() == 1 ? 1 : copied.size();
  const std::uint64_t width = ssot::dtype_nbytes(dtype());
  std::uint64_t span_n = 1;
  for (std::uint64_t d : span_shape) span_n *= d;
  if (span_shape.empty()) span_n = 1;
  if (copied.size() != 1 && copied.size() != span_n) throw error("set source size does not match.");
  for (std::uint64_t linear = 0; linear < span_n; ++linear) {
    std::vector<std::uint64_t> span_loc(span_shape.size(), 0);
    std::uint64_t rest = linear;
    for (std::int64_t i = static_cast<std::int64_t>(span_shape.size()) - 1; i >= 0; --i) {
      span_loc[static_cast<std::uint64_t>(i)] = rest % span_shape[static_cast<std::uint64_t>(i)];
      rest /= span_shape[static_cast<std::uint64_t>(i)];
    }
    std::vector<std::uint64_t> dst_loc(rank(), 0);
    std::uint64_t cursor = 0;
    for (std::uint64_t i = 0; i < rank(); ++i) {
      if (sels[i].single) dst_loc[i] = static_cast<std::uint64_t>(sels[i].begin);
      else dst_loc[i] = static_cast<std::uint64_t>(sels[i].begin) + span_loc[cursor++];
    }
    const std::uint64_t src_index = copied.size() == 1 ? 0 : linear;
    std::memcpy(static_cast<std::uint8_t*>(storage()) + storage_index(dst_loc) * width,
                static_cast<const std::uint8_t*>(copied.storage()) + src_index * width,
                static_cast<std::size_t>(width));
  }
  (void)n;
}

UniTensor UniTensor::operator()(const std::vector<std::vector<std::int64_t>>& accessors) const {
  return get(accessors);
}

UniTensor UniTensor::get(const std::vector<Accessor>& accessors) const {
  std::vector<std::vector<std::int64_t>> specs;
  for (const Accessor& accessor : accessors) specs.push_back(accessor.spec());
  return get(specs);
}

void UniTensor::set(const std::vector<Accessor>& accessors, const UniTensor& value) {
  if (is_diag() && accessors.size() == 2) to_dense_();
  std::vector<std::vector<std::int64_t>> specs;
  for (const Accessor& accessor : accessors) specs.push_back(accessor.spec());
  set(specs, value);
}

UniTensor UniTensor::operator[](std::int64_t index) const {
  std::vector<std::vector<std::int64_t>> accessors(rank());
  if (rank() == 0) throw error("operator[] requires rank greater than zero.");
  accessors[0] = {index};
  return get(accessors);
}

UniTensor UniTensor::operator[](const std::vector<Accessor>& accessors) const {
  return get(accessors);
}

void* UniTensor::ptr() { return storage(); }

const void* UniTensor::ptr() const { return storage(); }

}  // namespace cytnx
