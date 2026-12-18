#include "impl/presentation/facade_public_surface/facade_storage_bytes/facade_storage_bytes.hpp"
#include <cmath>
#include <cstring>
#include <iostream>
#include <type_traits>
#include <vector>
#include "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"

namespace cytnx {

struct Storage::Impl {
  bool initialized = false;
  ssot::Dtype dtype = ssot::Dtype::Float64;
  int device = k_device_cpu;
  std::uint64_t count = 0;
  void* bytes = nullptr;
  std::shared_ptr<void> keep;
  std::shared_ptr<UniTensor> held;
};

namespace {

bool known_dtype(ssot::Dtype dtype) { return ssot::dtype_nbytes(dtype) != 0; }

bool is_complex(ssot::Dtype dtype) {
  return dtype == ssot::Dtype::Complex64 || dtype == ssot::Dtype::Complex128;
}

const char* name_of(ssot::Dtype dtype) {
  if (dtype == ssot::Dtype::Bool) return "Bool";
  if (dtype == ssot::Dtype::Int32) return "Int32";
  if (dtype == ssot::Dtype::Int64) return "Int64";
  if (dtype == ssot::Dtype::Float32) return "Float32";
  if (dtype == ssot::Dtype::Float64) return "Float64";
  if (dtype == ssot::Dtype::Complex64) return "Complex64";
  if (dtype == ssot::Dtype::Complex128) return "Complex128";
  if (dtype == ssot::Dtype::Uint64) return "Uint64";
  if (dtype == ssot::Dtype::Uint32) return "Uint32";
  if (dtype == ssot::Dtype::Int16) return "Int16";
  if (dtype == ssot::Dtype::Uint16) return "Uint16";
  return nullptr;
}

std::uint64_t layout_elements(const UniTensor& tensor) {
  const ssot::RankNLayout& layout = tensor.layout();
  const std::uint64_t width = ssot::dtype_nbytes(tensor.dtype());
  if (width == 0) throw error("unmapped dtype.");
  if (layout.contiguous) {
    const std::uint64_t product = ssot::dim_product(layout);
    if (product != 0 || tensor.nbytes() == 0) return tensor.nbytes() / width;
  }
  return tensor.nbytes() / width;
}

void* live_bytes(const Storage::Impl& impl) {
  if (impl.held) return const_cast<void*>(static_cast<const void*>(impl.held->storage()));
  return impl.bytes;
}

std::uint64_t live_count(const Storage::Impl& impl) {
  if (impl.held) return layout_elements(*impl.held);
  return impl.count;
}

ssot::Dtype live_dtype(const Storage::Impl& impl) {
  if (impl.held) return impl.held->dtype();
  return impl.dtype;
}

int live_device(const Storage::Impl& impl) {
  if (impl.held) return impl.held->device();
  return impl.device;
}

double read_real(const void* data, ssot::Dtype dtype, std::uint64_t index) {
  if (dtype == ssot::Dtype::Float64) return static_cast<const double*>(data)[index];
  if (dtype == ssot::Dtype::Float32) return static_cast<const float*>(data)[index];
  if (dtype == ssot::Dtype::Int64) return static_cast<double>(static_cast<const std::int64_t*>(data)[index]);
  if (dtype == ssot::Dtype::Int32) return static_cast<double>(static_cast<const std::int32_t*>(data)[index]);
  if (dtype == ssot::Dtype::Bool) return static_cast<const bool*>(data)[index] ? 1.0 : 0.0;
  if (dtype == ssot::Dtype::Uint64) return static_cast<double>(static_cast<const std::uint64_t*>(data)[index]);
  if (dtype == ssot::Dtype::Uint32) return static_cast<double>(static_cast<const std::uint32_t*>(data)[index]);
  if (dtype == ssot::Dtype::Int16) return static_cast<double>(static_cast<const std::int16_t*>(data)[index]);
  if (dtype == ssot::Dtype::Uint16) return static_cast<double>(static_cast<const std::uint16_t*>(data)[index]);
  if (dtype == ssot::Dtype::Complex128) return static_cast<const std::complex<double>*>(data)[index].real();
  if (dtype == ssot::Dtype::Complex64) return static_cast<const std::complex<float>*>(data)[index].real();
  throw error("unmapped dtype.");
}

double read_imag(const void* data, ssot::Dtype dtype, std::uint64_t index) {
  if (dtype == ssot::Dtype::Complex128) return static_cast<const std::complex<double>*>(data)[index].imag();
  if (dtype == ssot::Dtype::Complex64) return static_cast<const std::complex<float>*>(data)[index].imag();
  return 0.0;
}

void write_value(void* data, ssot::Dtype dtype, std::uint64_t index, double real, double imag) {
  if (dtype == ssot::Dtype::Float64) {
    static_cast<double*>(data)[index] = real;
    return;
  }
  if (dtype == ssot::Dtype::Float32) {
    static_cast<float*>(data)[index] = static_cast<float>(real);
    return;
  }
  if (dtype == ssot::Dtype::Int64) {
    static_cast<std::int64_t*>(data)[index] = static_cast<std::int64_t>(real);
    return;
  }
  if (dtype == ssot::Dtype::Int32) {
    static_cast<std::int32_t*>(data)[index] = static_cast<std::int32_t>(real);
    return;
  }
  if (dtype == ssot::Dtype::Bool) {
    static_cast<bool*>(data)[index] = real != 0.0;
    return;
  }
  if (dtype == ssot::Dtype::Uint64) {
    static_cast<std::uint64_t*>(data)[index] = static_cast<std::uint64_t>(real);
    return;
  }
  if (dtype == ssot::Dtype::Uint32) {
    static_cast<std::uint32_t*>(data)[index] = static_cast<std::uint32_t>(real);
    return;
  }
  if (dtype == ssot::Dtype::Int16) {
    static_cast<std::int16_t*>(data)[index] = static_cast<std::int16_t>(real);
    return;
  }
  if (dtype == ssot::Dtype::Uint16) {
    static_cast<std::uint16_t*>(data)[index] = static_cast<std::uint16_t>(real);
    return;
  }
  if (dtype == ssot::Dtype::Complex128) {
    static_cast<std::complex<double>*>(data)[index] = std::complex<double>(real, imag);
    return;
  }
  if (dtype == ssot::Dtype::Complex64) {
    static_cast<std::complex<float>*>(data)[index] =
        std::complex<float>(static_cast<float>(real), static_cast<float>(imag));
    return;
  }
  throw error("unmapped dtype.");
}

void allocate(Storage::Impl& impl, std::uint64_t count, ssot::Dtype dtype, int device, bool init_zero) {
  if (!known_dtype(dtype)) throw error("unmapped dtype.");
  if (device != k_device_cpu) throw error("to stays a named gap while Device is CPU only.");
  impl.initialized = true;
  impl.dtype = dtype;
  impl.device = device;
  impl.count = count;
  impl.held.reset();
  const std::uint64_t nbytes = count * ssot::dtype_nbytes(dtype);
  auto _arena_alloc = cytnx::conn_presentation_memory::allocate_bytes(nbytes, init_zero);
  if (_arena_alloc.code != ssot::ErrorCode::Ok) throw error("Arena allocate failed.");
  impl.keep = _arena_alloc.keep_alive;
  impl.bytes = (nbytes == 0) ? nullptr : _arena_alloc.lease.data;
}

}  // namespace

Storage::Storage() : impl_(std::make_shared<Impl>()) {}

Storage::Storage(std::uint64_t size, ssot::Dtype dtype, int device, bool init_zero)
    : impl_(std::make_shared<Impl>()) {
  init(size, dtype, device, init_zero);
}

Storage::Storage(const Storage& rhs) : impl_(rhs.impl_) {}

Storage& Storage::operator=(const Storage& rhs) {
  impl_ = rhs.impl_;
  return *this;
}

void Storage::require_ready() const {
  if (!impl_ || !impl_->initialized) throw error("Storage is empty.");
}

void Storage::detach_owned() {
  if (!impl_->held) return;
  Storage copy = clone();
  impl_ = copy.impl_;
}

void Storage::init(std::uint64_t size, ssot::Dtype dtype, int device, bool init_zero) {
  if (!impl_) impl_ = std::make_shared<Impl>();
  if (impl_.use_count() > 1) impl_ = std::make_shared<Impl>();
  allocate(*impl_, size, dtype, device, init_zero);
}

ssot::Dtype Storage::dtype() const {
  require_ready();
  return live_dtype(*impl_);
}

std::string Storage::dtype_str() const {
  require_ready();
  const char* name = name_of(live_dtype(*impl_));
  if (name == nullptr) throw error("unmapped dtype.");
  return std::string(name);
}

int Storage::device() const {
  require_ready();
  return live_device(*impl_);
}

std::string Storage::device_str() const {
  require_ready();
  if (live_device(*impl_) != k_device_cpu) throw error("device is not CPU.");
  return std::string("CPU");
}

std::uint64_t Storage::size() const {
  if (!impl_ || !impl_->initialized) return 0;
  return live_count(*impl_);
}

void Storage::print_info() const {
  require_ready();
  std::cout << "dtype : " << dtype_str() << "\n";
  std::cout << "device: " << device_str() << "\n";
  std::cout << "size  : " << size() << "\n";
}

void Storage::print() const {
  print_info();
  std::cout << "[ ";
  for (std::uint64_t i = 0; i < size(); ++i) {
    std::cout << read_real(data(), dtype(), i);
    if (is_complex(dtype())) std::cout << "+" << read_imag(data(), dtype(), i) << "j";
    std::cout << " ";
  }
  std::cout << "]\n";
}

void* Storage::data() const {
  if (!impl_ || !impl_->initialized) return nullptr;
  return live_bytes(*impl_);
}

StorageProxy Storage::at(std::uint64_t index) { return StorageProxy(this, index); }
StorageProxy Storage::at(std::uint64_t index) const {
  return StorageProxy(const_cast<Storage*>(this), index);
}
StorageProxy Storage::back() { return at(size() - 1); }
StorageProxy Storage::back() const { return at(size() - 1); }

Scalar Storage::get_item(std::uint64_t index) const {
  require_ready();
  if (index >= size()) throw error("Storage index is out of range.");
  return Scalar(read_real(data(), dtype(), index), read_imag(data(), dtype(), index));
}

void Storage::set_item(std::uint64_t index, const Scalar& value) {
  require_ready();
  if (index >= size()) throw error("Storage index is out of range.");
  if (!is_complex(dtype()) && value.imag() != 0.0) {
    throw error("Cannot set a complex value into a real Storage.");
  }
  write_value(data(), dtype(), index, value.real(), value.imag());
}

void Storage::set_item(std::uint64_t index, double value) {
  set_item(index, Scalar(value));
}

StorageProxy Storage::operator()(std::uint64_t index) { return at(index); }
StorageProxy Storage::operator()(std::uint64_t index) const { return at(index); }

void Storage::append(const Scalar& value) {
  if (!impl_) impl_ = std::make_shared<Impl>();
  if (!impl_->initialized) init(0, ssot::Dtype::Float64, k_device_cpu, true);
  if (!is_complex(dtype()) && value.imag() != 0.0) {
    throw error("Cannot append a complex value into a real Storage.");
  }
  detach_owned();
  const std::uint64_t old = size();
  resize(old + 1);
  write_value(data(), dtype(), old, value.real(), value.imag());
}

template <class T>
void Storage::append(const T& value) {
  if constexpr (std::is_same_v<T, std::complex<double>> || std::is_same_v<T, std::complex<float>>) {
    append(Scalar(static_cast<double>(value.real()), static_cast<double>(value.imag())));
  } else {
    append(Scalar(static_cast<double>(value)));
  }
}

void Storage::resize(std::uint64_t newsize) {
  require_ready();
  detach_owned();
  if (newsize == impl_->count) return;
  const ssot::Dtype dtype = impl_->dtype;
  const int device = impl_->device;
  const std::uint64_t width = ssot::dtype_nbytes(dtype);
  const std::uint64_t keep_n = newsize < impl_->count ? newsize : impl_->count;
  auto _arena_alloc = cytnx::conn_presentation_memory::allocate_bytes(newsize * width, true);
  if (_arena_alloc.code != ssot::ErrorCode::Ok) throw error("Arena allocate failed.");
  if (keep_n > 0 && impl_->bytes != nullptr && _arena_alloc.lease.data != nullptr) {
    std::memcpy(_arena_alloc.lease.data, impl_->bytes, static_cast<std::size_t>(keep_n * width));
  }
  impl_->keep = _arena_alloc.keep_alive;
  impl_->bytes = (newsize * width == 0) ? nullptr : _arena_alloc.lease.data;
  impl_->count = newsize;
  impl_->device = device;
}

template <class T>
void Storage::fill(const T& value) {
  require_ready();
  if constexpr (std::is_same_v<T, std::complex<double>> || std::is_same_v<T, std::complex<float>>) {
    if (!is_complex(dtype())) throw error("Cannot fill a complex value into a real Storage.");
    for (std::uint64_t i = 0; i < size(); ++i) {
      write_value(data(), dtype(), i, static_cast<double>(value.real()), static_cast<double>(value.imag()));
    }
  } else {
    for (std::uint64_t i = 0; i < size(); ++i) {
      write_value(data(), dtype(), i, static_cast<double>(value), 0.0);
    }
  }
}

void Storage::fill(const Scalar& value) {
  require_ready();
  if (!is_complex(dtype()) && value.imag() != 0.0) {
    throw error("Cannot fill a complex value into a real Storage.");
  }
  for (std::uint64_t i = 0; i < size(); ++i) {
    write_value(data(), dtype(), i, value.real(), value.imag());
  }
}

void Storage::set_zeros() {
  require_ready();
  if (size() == 0) return;
  std::memset(data(), 0, static_cast<std::size_t>(size() * ssot::dtype_nbytes(dtype())));
}

Storage Storage::clone() const {
  require_ready();
  Storage out;
  allocate(*out.impl_, size(), dtype(), device(), false);
  if (size() > 0 && data() != nullptr) {
    std::memcpy(out.data(), data(), static_cast<std::size_t>(size() * ssot::dtype_nbytes(dtype())));
  }
  return out;
}

Storage Storage::astype(ssot::Dtype dtype) const {
  require_ready();
  if (!known_dtype(dtype)) throw error("unmapped dtype.");
  if (dtype == this->dtype()) return *this;
  if (is_complex(this->dtype()) && !is_complex(dtype)) {
    throw error("astype cannot convert a complex Storage to a real dtype.");
  }
  Storage out;
  allocate(*out.impl_, size(), dtype, device(), false);
  for (std::uint64_t i = 0; i < size(); ++i) {
    write_value(out.data(), dtype, i, read_real(data(), this->dtype(), i),
                read_imag(data(), this->dtype(), i));
  }
  return out;
}

Storage Storage::real() const {
  require_ready();
  if (!is_complex(dtype())) throw error("Storage.real() can only be called from complex type.");
  const ssot::Dtype out_dtype =
      dtype() == ssot::Dtype::Complex64 ? ssot::Dtype::Float32 : ssot::Dtype::Float64;
  if (size() == 0) return Storage(0, out_dtype, device(), true);
  Storage out;
  allocate(*out.impl_, size(), out_dtype, device(), false);
  for (std::uint64_t i = 0; i < size(); ++i) {
    write_value(out.data(), out_dtype, i, read_real(data(), dtype(), i), 0.0);
  }
  return out;
}

Storage Storage::imag() const {
  require_ready();
  if (!is_complex(dtype())) throw error("Storage.imag() can only be called from complex type.");
  const ssot::Dtype out_dtype =
      dtype() == ssot::Dtype::Complex64 ? ssot::Dtype::Float32 : ssot::Dtype::Float64;
  if (size() == 0) return Storage(0, out_dtype, device(), true);
  Storage out;
  allocate(*out.impl_, size(), out_dtype, device(), false);
  for (std::uint64_t i = 0; i < size(); ++i) {
    write_value(out.data(), out_dtype, i, read_imag(data(), dtype(), i), 0.0);
  }
  return out;
}

Storage Storage::to(int device) const {
  require_ready();
  if (device == this->device()) return *this;
  throw error("to stays a named gap while Device is CPU only.");
}

void Storage::to_(int device) {
  require_ready();
  if (device == this->device()) return;
  throw error("to_ stays a named gap while Device is CPU only.");
}

bool Storage::operator==(const Storage& rhs) const {
  require_ready();
  rhs.require_ready();
  if (dtype() != rhs.dtype()) throw error("Cannot compare two Storage with different type.");
  if (size() != rhs.size()) return false;
  for (std::uint64_t i = 0; i < size(); ++i) {
    if (read_real(data(), dtype(), i) != read_real(rhs.data(), rhs.dtype(), i)) return false;
    if (read_imag(data(), dtype(), i) != read_imag(rhs.data(), rhs.dtype(), i)) return false;
  }
  return true;
}

bool Storage::operator!=(const Storage& rhs) const { return !(*this == rhs); }

StorageVariant Storage::as_storage_variant() const {
  if (!impl_ || !impl_->initialized) {
    throw error("as_storage_variant rejects an empty Storage.");
  }
  void* ptr = data();
  const ssot::Dtype dt = dtype();
  if (dt == ssot::Dtype::Bool) return static_cast<bool*>(ptr);
  if (dt == ssot::Dtype::Int32) return static_cast<std::int32_t*>(ptr);
  if (dt == ssot::Dtype::Int64) return static_cast<std::int64_t*>(ptr);
  if (dt == ssot::Dtype::Float32) return static_cast<float*>(ptr);
  if (dt == ssot::Dtype::Float64) return static_cast<double*>(ptr);
  if (dt == ssot::Dtype::Complex64) return static_cast<std::complex<float>*>(ptr);
  if (dt == ssot::Dtype::Complex128) return static_cast<std::complex<double>*>(ptr);
  if (dt == ssot::Dtype::Uint64) return static_cast<std::uint64_t*>(ptr);
  if (dt == ssot::Dtype::Uint32) return static_cast<std::uint32_t*>(ptr);
  if (dt == ssot::Dtype::Int16) return static_cast<std::int16_t*>(ptr);
  if (dt == ssot::Dtype::Uint16) return static_cast<std::uint16_t*>(ptr);
  throw error("unmapped dtype.");
}

void Storage::save(const std::string&) const {
  throw error("save stays a named gap until @P_persistence exists.");
}
void Storage::to_file(const std::string&) const {
  throw error("to_file stays a named gap until @P_persistence exists.");
}
Storage Storage::load(const std::string&) {
  throw error("load stays a named gap until @P_persistence exists.");
}
Storage Storage::from_file(const std::string&, ssot::Dtype, std::int64_t) {
  throw error("from_file stays a named gap until @P_persistence exists.");
}

template <class T>
Storage Storage::from_vector(const std::vector<T>& values, int device) {
  ssot::Dtype dtype = ssot::Dtype::Float64;
  if constexpr (std::is_same_v<T, bool>) dtype = ssot::Dtype::Bool;
  else if constexpr (std::is_same_v<T, std::int32_t>) dtype = ssot::Dtype::Int32;
  else if constexpr (std::is_same_v<T, std::int64_t>) dtype = ssot::Dtype::Int64;
  else if constexpr (std::is_same_v<T, float>) dtype = ssot::Dtype::Float32;
  else if constexpr (std::is_same_v<T, double>) dtype = ssot::Dtype::Float64;
  else if constexpr (std::is_same_v<T, std::complex<float>>) dtype = ssot::Dtype::Complex64;
  else if constexpr (std::is_same_v<T, std::complex<double>>) dtype = ssot::Dtype::Complex128;
  else if constexpr (std::is_same_v<T, std::uint64_t>) dtype = ssot::Dtype::Uint64;
  else if constexpr (std::is_same_v<T, std::uint32_t>) dtype = ssot::Dtype::Uint32;
  else if constexpr (std::is_same_v<T, std::int16_t>) dtype = ssot::Dtype::Int16;
  else if constexpr (std::is_same_v<T, std::uint16_t>) dtype = ssot::Dtype::Uint16;
  else throw error("unsupported vector element type.");
  Storage out;
  out.init(values.size(), dtype, device, false);
  if constexpr (std::is_same_v<T, bool>) {
    for (std::size_t i = 0; i < values.size(); ++i) static_cast<bool*>(out.data())[i] = values[i];
  } else if (!values.empty()) {
    std::memcpy(out.data(), values.data(), sizeof(T) * values.size());
  }
  return out;
}

template <class T>
std::vector<T> Storage::vector() const {
  require_ready();
  std::vector<T> out(static_cast<std::size_t>(size()));
  if constexpr (std::is_same_v<T, bool>) {
    for (std::uint64_t i = 0; i < size(); ++i) out[static_cast<std::size_t>(i)] = at<bool>(i);
  } else if (!out.empty()) {
    std::memcpy(out.data(), data(), sizeof(T) * out.size());
  }
  return out;
}

Storage share_unitensor_bytes(const UniTensor& tensor) {
  if (tensor.is_void()) throw error("cannot share a void UniTensor.");
  Storage out;
  out.impl_->initialized = true;
  out.impl_->held = std::make_shared<UniTensor>(tensor);
  out.impl_->dtype = tensor.dtype();
  out.impl_->device = tensor.device();
  out.impl_->count = layout_elements(tensor);
  out.impl_->bytes = const_cast<void*>(tensor.storage());
  return out;
}

StorageProxy::StorageProxy(Storage* owner, std::uint64_t index) : owner_(owner), index_(index) {}

StorageProxy& StorageProxy::operator=(double value) {
  owner_->set_item(index_, Scalar(value));
  return *this;
}

StorageProxy& StorageProxy::operator=(const Scalar& value) {
  owner_->set_item(index_, value);
  return *this;
}

StorageProxy::operator Scalar() const { return owner_->get_item(index_); }
StorageProxy::operator double() const { return static_cast<double>(owner_->get_item(index_)); }

template void Storage::append<double>(const double&);
template void Storage::append<float>(const float&);
template void Storage::append<std::int64_t>(const std::int64_t&);
template void Storage::append<std::int32_t>(const std::int32_t&);
template void Storage::append<std::uint64_t>(const std::uint64_t&);
template void Storage::append<std::uint32_t>(const std::uint32_t&);
template void Storage::append<std::int16_t>(const std::int16_t&);
template void Storage::append<std::uint16_t>(const std::uint16_t&);
template void Storage::append<bool>(const bool&);
template void Storage::append<std::complex<double>>(const std::complex<double>&);
template void Storage::append<std::complex<float>>(const std::complex<float>&);

template void Storage::fill<double>(const double&);
template void Storage::fill<float>(const float&);
template void Storage::fill<std::int64_t>(const std::int64_t&);
template void Storage::fill<std::int32_t>(const std::int32_t&);
template void Storage::fill<std::uint64_t>(const std::uint64_t&);
template void Storage::fill<std::uint32_t>(const std::uint32_t&);
template void Storage::fill<std::int16_t>(const std::int16_t&);
template void Storage::fill<std::uint16_t>(const std::uint16_t&);
template void Storage::fill<bool>(const bool&);
template void Storage::fill<std::complex<double>>(const std::complex<double>&);
template void Storage::fill<std::complex<float>>(const std::complex<float>&);

template Storage Storage::from_vector<double>(const std::vector<double>&, int);
template Storage Storage::from_vector<float>(const std::vector<float>&, int);
template Storage Storage::from_vector<std::int64_t>(const std::vector<std::int64_t>&, int);
template Storage Storage::from_vector<std::int32_t>(const std::vector<std::int32_t>&, int);
template Storage Storage::from_vector<std::uint64_t>(const std::vector<std::uint64_t>&, int);
template Storage Storage::from_vector<std::uint32_t>(const std::vector<std::uint32_t>&, int);
template Storage Storage::from_vector<std::int16_t>(const std::vector<std::int16_t>&, int);
template Storage Storage::from_vector<std::uint16_t>(const std::vector<std::uint16_t>&, int);
template Storage Storage::from_vector<bool>(const std::vector<bool>&, int);
template Storage Storage::from_vector<std::complex<double>>(const std::vector<std::complex<double>>&, int);
template Storage Storage::from_vector<std::complex<float>>(const std::vector<std::complex<float>>&, int);

template std::vector<double> Storage::vector<double>() const;
template std::vector<float> Storage::vector<float>() const;
template std::vector<std::int64_t> Storage::vector<std::int64_t>() const;
template std::vector<std::int32_t> Storage::vector<std::int32_t>() const;
template std::vector<std::uint64_t> Storage::vector<std::uint64_t>() const;
template std::vector<std::uint32_t> Storage::vector<std::uint32_t>() const;
template std::vector<std::int16_t> Storage::vector<std::int16_t>() const;
template std::vector<std::uint16_t> Storage::vector<std::uint16_t>() const;
template std::vector<bool> Storage::vector<bool>() const;
template std::vector<std::complex<double>> Storage::vector<std::complex<double>>() const;
template std::vector<std::complex<float>> Storage::vector<std::complex<float>>() const;

}  // namespace cytnx
