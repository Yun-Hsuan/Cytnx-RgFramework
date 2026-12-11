#include "impl/presentation/facade_public_surface/facade_linop_apply/facade_linop_apply.hpp"
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

namespace cytnx {

namespace {

bool dtype_ok(ssot::Dtype dtype) {
  return dtype == ssot::Dtype::Bool || dtype == ssot::Dtype::Int32 ||
         dtype == ssot::Dtype::Int64 || dtype == ssot::Dtype::Float32 ||
         dtype == ssot::Dtype::Float64 || dtype == ssot::Dtype::Complex64 ||
         dtype == ssot::Dtype::Complex128;
}

void check_device(int device) {
  if (device < -1) throw error("[ERROR] invalid device.");
  if (device != k_device_cpu) throw error("[ERROR] invalid device.");
}

void check_dtype(ssot::Dtype dtype) {
  if (!dtype_ok(dtype)) throw error("[ERROR] invalid dtype.");
}

double read_at(const UniTensor& t, std::uint64_t index) {
  if (t.dtype() == ssot::Dtype::Float64) return static_cast<const double*>(t.storage())[index];
  if (t.dtype() == ssot::Dtype::Float32) return static_cast<const float*>(t.storage())[index];
  if (t.dtype() == ssot::Dtype::Int64) {
    return static_cast<double>(static_cast<const std::int64_t*>(t.storage())[index]);
  }
  if (t.dtype() == ssot::Dtype::Int32) {
    return static_cast<double>(static_cast<const std::int32_t*>(t.storage())[index]);
  }
  return 0.0;
}

void write_at(UniTensor& t, std::uint64_t index, double value) {
  if (t.dtype() == ssot::Dtype::Float64) {
    static_cast<double*>(t.storage())[index] = value;
    return;
  }
  if (t.dtype() == ssot::Dtype::Float32) {
    static_cast<float*>(t.storage())[index] = static_cast<float>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int64) {
    static_cast<std::int64_t*>(t.storage())[index] = static_cast<std::int64_t>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int32) {
    static_cast<std::int32_t*>(t.storage())[index] = static_cast<std::int32_t>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Float64) return;
  static_cast<double*>(t.storage())[index] = value;
}

}  // namespace

LinOp::LinOp(Callback callback, std::uint64_t dimension)
    : callback_(std::move(callback)),
      type_("mv"),
      dimension_(dimension),
      device_(k_device_cpu),
      dtype_(ssot::Dtype::Float64) {
  if (!callback_) throw error("LinOp requires a callback.");
}

LinOp::LinOp(const std::string& type, std::uint64_t nx, ssot::Dtype dtype, int device)
    : dimension_(nx), device_(device), dtype_(dtype) {
  if (type != "mv" && type != "mv_elem") {
    throw error("[ERROR][LinOp] currently only type=\"mv\" (matvec) can be used.");
  }
  type_ = type;
  check_device(device);
  check_dtype(dtype);
  device_ = device;
  dtype_ = dtype;
}

void LinOp::set_func(Callback custom_f, ssot::Dtype dtype, int device) {
  if (type_ != "mv") {
    throw error("[ERROR] Cannot specify func with type=mv_elem. use set_elem instead.");
  }
  check_device(device);
  check_dtype(dtype);
  callback_ = std::move(custom_f);
  device_ = device;
  dtype_ = dtype;
}

double& LinOp::operator()(std::uint64_t i, std::uint64_t j) {
  auto it = elems_.find(i);
  if (it == elems_.end()) {
    elems_[i] = std::pair<std::vector<std::uint64_t>, std::vector<double>>({j}, {0.0});
    return elems_[i].second[0];
  }
  std::vector<std::uint64_t>& cols = it->second.first;
  std::vector<double>& vals = it->second.second;
  auto found = std::find(cols.begin(), cols.end(), j);
  if (found == cols.end()) {
    cols.push_back(j);
    vals.push_back(0.0);
    return vals.back();
  }
  return vals[static_cast<std::size_t>(std::distance(cols.begin(), found))];
}

void LinOp::set_device(int device) {
  check_device(device);
  device_ = device;
}

void LinOp::set_dtype(ssot::Dtype dtype) {
  check_dtype(dtype);
  dtype_ = dtype;
}

int LinOp::device() const { return device_; }

ssot::Dtype LinOp::dtype() const { return dtype_; }

std::uint64_t LinOp::nx() const { return dimension_; }

UniTensor LinOp::matvec(const UniTensor& Tin) {
  if (type_ == "mv_elem") {
    bool array_form = Tin.rank() == 1 && !Tin.is_tag() && !Tin.is_blockform();
    if (array_form) {
      const auto labs = Tin.labels();
      for (std::size_t i = 0; i < labs.size(); ++i) {
        if (labs[i] != std::to_string(i)) array_form = false;
      }
    }
    if (!array_form) {
      throw error(
          "[ERROR][LinOp] LinOp with 'mv_elem' type can only accept Tensor as matvec input!.");
    }
    UniTensor out;
    out.init(Tin.shape(), Tin.dtype(), Tin.device(), true);
    for (const auto& row : elems_) {
      const std::uint64_t i = row.first;
      if (i >= out.size()) continue;
      const auto& cols = row.second.first;
      const auto& vals = row.second.second;
      double acc = read_at(out, i);
      for (std::size_t j = 0; j < cols.size(); ++j) {
        if (cols[j] >= Tin.size()) continue;
        acc += vals[j] * read_at(Tin, cols[j]);
      }
      write_at(out, i, acc);
    }
    return out;
  }
  if (callback_) return callback_(Tin);
  throw error("[ERROR][LinOp] LinOp with 'mv' type required overload matvec before using it.");
}

UniTensor LinOp::apply(const UniTensor& value) { return matvec(value); }

std::uint64_t LinOp::dimension() const { return dimension_; }

}  // namespace cytnx
