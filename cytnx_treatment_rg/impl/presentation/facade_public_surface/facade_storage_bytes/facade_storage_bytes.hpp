#pragma once
#include <complex>
#include <cstdint>
#include <memory>
#include <string>
#include <variant>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"

namespace cytnx {

class Storage;

class StorageProxy {
 public:
  StorageProxy(Storage* owner, std::uint64_t index);
  StorageProxy& operator=(double value);
  StorageProxy& operator=(const Scalar& value);
  operator Scalar() const;
  operator double() const;

 private:
  Storage* owner_;
  std::uint64_t index_;
};

using StorageVariant = std::variant<
    bool*, std::int32_t*, std::int64_t*, float*, double*, std::complex<float>*,
    std::complex<double>*, std::uint64_t*, std::uint32_t*, std::int16_t*, std::uint16_t*>;

class Storage {
 public:
  Storage();
  Storage(std::uint64_t size, ssot::Dtype dtype = ssot::Dtype::Float64,
          int device = k_device_cpu, bool init_zero = true);
  Storage(const Storage& rhs);
  Storage& operator=(const Storage& rhs);

  void init(std::uint64_t size, ssot::Dtype dtype = ssot::Dtype::Float64,
            int device = k_device_cpu, bool init_zero = true);

  ssot::Dtype dtype() const;
  std::string dtype_str() const;
  int device() const;
  std::string device_str() const;
  std::uint64_t size() const;
  void print_info() const;
  void print() const;

  template <class T>
  T& at(std::uint64_t index) const {
    return static_cast<T*>(data())[index];
  }
  StorageProxy at(std::uint64_t index);
  StorageProxy at(std::uint64_t index) const;

  template <class T>
  T& back() const {
    return at<T>(size() - 1);
  }
  StorageProxy back();
  StorageProxy back() const;

  void* data() const;
  template <class T>
  T* data() const {
    return static_cast<T*>(data());
  }

  Scalar get_item(std::uint64_t index) const;
  void set_item(std::uint64_t index, const Scalar& value);
  void set_item(std::uint64_t index, double value);
  StorageProxy operator()(std::uint64_t index);
  StorageProxy operator()(std::uint64_t index) const;

  template <class T>
  void append(const T& value);
  void append(const Scalar& value);

  void resize(std::uint64_t newsize);

  template <class T>
  void fill(const T& value);
  void fill(const Scalar& value);
  void set_zeros();

  Storage clone() const;
  Storage astype(ssot::Dtype dtype) const;
  Storage real() const;
  Storage imag() const;
  Storage to(int device) const;
  void to_(int device);

  bool operator==(const Storage& rhs) const;
  bool operator!=(const Storage& rhs) const;
  StorageVariant as_storage_variant() const;

  void save(const std::string& path) const;
  void to_file(const std::string& path) const;
  static Storage load(const std::string& path);
  static Storage from_file(const std::string& path, ssot::Dtype dtype,
                           std::int64_t count = -1);

  template <class T>
  static Storage from_vector(const std::vector<T>& values, int device = k_device_cpu);

  template <class T>
  std::vector<T> vector() const;

 private:
 public:
  struct Impl;
 private:
  std::shared_ptr<Impl> impl_;
  void require_ready() const;
  void detach_owned();
  friend Storage share_unitensor_bytes(const UniTensor& tensor);
};

Storage share_unitensor_bytes(const UniTensor& tensor);

}  // namespace cytnx
