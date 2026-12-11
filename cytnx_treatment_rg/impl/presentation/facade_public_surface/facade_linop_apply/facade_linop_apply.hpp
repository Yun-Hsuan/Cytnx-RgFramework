#pragma once
#include <algorithm>
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <utility>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

namespace cytnx {

class LinOp {
 public:
  using Callback = std::function<UniTensor(const UniTensor&)>;

  LinOp(Callback callback, std::uint64_t dimension);
  LinOp(const std::string& type, std::uint64_t nx, ssot::Dtype dtype = ssot::Dtype::Float64,
        int device = k_device_cpu);
  virtual ~LinOp() = default;

  void set_func(Callback custom_f, ssot::Dtype dtype, int device);

  template <class T>
  void set_elem(std::uint64_t i, std::uint64_t j, const T& elem, bool check_exists = true) {
    auto it = elems_.find(i);
    if (it == elems_.end()) {
      elems_[i] = std::pair<std::vector<std::uint64_t>, std::vector<double>>(
          {j}, {static_cast<double>(elem)});
      return;
    }
    std::vector<std::uint64_t>& cols = it->second.first;
    std::vector<double>& vals = it->second.second;
    if (check_exists && std::find(cols.begin(), cols.end(), j) != cols.end()) {
      throw error("[ERROR] the element is set");
    }
    cols.push_back(j);
    vals.push_back(static_cast<double>(elem));
  }

  double& operator()(std::uint64_t i, std::uint64_t j);

  void set_device(int device);
  void set_dtype(ssot::Dtype dtype);
  int device() const;
  ssot::Dtype dtype() const;
  std::uint64_t nx() const;

  virtual UniTensor matvec(const UniTensor& Tin);
  UniTensor apply(const UniTensor& value);
  std::uint64_t dimension() const;

 private:
  Callback callback_;
  std::string type_;
  std::uint64_t dimension_;
  int device_;
  ssot::Dtype dtype_;
  std::map<std::uint64_t, std::pair<std::vector<std::uint64_t>, std::vector<double>>> elems_;
};

}  // namespace cytnx
