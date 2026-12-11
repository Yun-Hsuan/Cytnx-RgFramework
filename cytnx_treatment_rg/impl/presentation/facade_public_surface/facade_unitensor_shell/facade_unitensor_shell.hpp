#pragma once
#include <cstdint>
#include <initializer_list>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
#include "impl/ssot/schema_device_define/schema_device_define.hpp"
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"

namespace cytnx {

inline constexpr int k_device_cpu = -1;

class UniTensor {
 public:
  UniTensor();
  UniTensor(const UniTensor& rhs);
  UniTensor& operator=(const UniTensor& rhs);

  void init(const std::vector<std::uint64_t>& shape,
            ssot::Dtype dtype = ssot::Dtype::Float64, int device = k_device_cpu,
            bool init_zero = true);
  void init(const std::vector<Bond>& bonds,
            const std::vector<std::string>& labels = {},
            std::int64_t rowrank = -1, ssot::Dtype dtype = ssot::Dtype::Float64,
            int device = k_device_cpu, bool is_diag = false,
            const std::string& name = "");
  void init_by_tensor(const UniTensor& src, bool is_diag = false,
                      std::int64_t rowrank = -1,
                      const std::vector<std::string>& labels = {});

  static UniTensor from_storage(const void* data, std::uint64_t nbytes,
                                ssot::Dtype dtype);

  ssot::Dtype dtype() const;
  int device() const;
  std::string dtype_str() const;
  std::string device_str() const;
  std::vector<std::uint64_t> shape() const;
  std::vector<std::int64_t> strides() const;
  std::uint64_t rank() const;
  std::uint64_t size() const;
  bool is_void() const;
  bool is_scalar() const;
  bool is_empty() const;
  bool is_contiguous() const;
  bool is_diag() const;
  bool is_tag() const;
  bool is_braket_form() const;
  bool is_blockform() const;
  int uten_type() const;
  std::string uten_type_str() const;
  std::string name() const;
  std::uint64_t n_blocks() const;
  std::uint64_t flattened_dimension() const;
  std::vector<Symmetry> syms() const;
  std::vector<Bond> bonds() const;
  Bond& bond_(std::uint64_t index);
  Bond& bond_(const std::string& label);
  Bond bond(std::uint64_t index) const;
  Bond bond(const std::string& label) const;
  std::int64_t get_index(const std::string& label) const;
  std::vector<bool> signflip() const;

  const void* storage() const;
  void* storage();
  UniTensor clone() const;
  bool equiv_shape(const UniTensor& rhs) const;
  bool same_data(const UniTensor& rhs) const;

  UniTensor& permute_(const std::vector<std::uint64_t>& axes);
  UniTensor permute(const std::vector<std::uint64_t>& axes) const;
  UniTensor& permute_(std::initializer_list<std::uint64_t> axes) {
    return permute_(std::vector<std::uint64_t>(axes));
  }
  UniTensor permute(std::initializer_list<std::uint64_t> axes) const {
    return permute(std::vector<std::uint64_t>(axes));
  }
  UniTensor& permute_(const std::vector<std::string>& labels, std::int64_t rowrank = -1);
  UniTensor permute(const std::vector<std::string>& labels, std::int64_t rowrank = -1) const;
  UniTensor& permute_(std::initializer_list<const char*> labels, std::int64_t rowrank = -1);
  UniTensor contiguous() const;
  UniTensor& contiguous_();
  UniTensor& reshape_(const std::vector<std::int64_t>& new_shape);
  UniTensor& reshape_(const std::vector<std::int64_t>& new_shape, std::uint64_t rowrank);
  UniTensor reshape(const std::vector<std::int64_t>& new_shape) const;
  UniTensor reshape(const std::vector<std::int64_t>& new_shape, std::uint64_t rowrank) const;
  UniTensor flatten() const;
  void flatten_();
  UniTensor to_dense() const;
  UniTensor& to_dense_();
  UniTensor& combine_bond_(const std::vector<std::string>& indicators, bool permute_back = true);
  UniTensor combine_bond(const std::vector<std::string>& indicators, bool permute_back = true) const;
  UniTensor& combine_bonds(const std::vector<std::string>& indicators, bool permute_back = true);
  UniTensor& truncate_(std::uint64_t index, std::uint64_t dim);
  UniTensor& truncate_(const std::string& label, std::uint64_t dim);
  UniTensor truncate(std::uint64_t index, std::uint64_t dim) const;
  UniTensor& group_basis_();
  UniTensor group_basis() const;
  UniTensor& permute_nosignflip_(const std::vector<std::uint64_t>& axes);
  UniTensor permute_nosignflip(const std::vector<std::uint64_t>& axes) const;
  UniTensor& twist_(std::uint64_t index);
  UniTensor twist(std::uint64_t index) const;
  UniTensor& fermion_twists_();
  UniTensor fermion_twists() const;
  UniTensor apply() const;
  UniTensor& apply_();

  UniTensor add(const UniTensor& rhs) const;
  UniTensor add(const Scalar& rhs) const;
  UniTensor& add_(const UniTensor& rhs);
  UniTensor& add_(const Scalar& rhs);
  UniTensor sub(const UniTensor& rhs) const;
  UniTensor sub(const Scalar& rhs) const;
  UniTensor& sub_(const UniTensor& rhs);
  UniTensor& sub_(const Scalar& rhs);
  UniTensor mul(const UniTensor& rhs) const;
  UniTensor mul(const Scalar& rhs) const;
  UniTensor& mul_(const UniTensor& rhs);
  UniTensor& mul_(const Scalar& rhs);
  UniTensor div(const UniTensor& rhs) const;
  UniTensor div(const Scalar& rhs) const;
  UniTensor& div_(const UniTensor& rhs);
  UniTensor& div_(const Scalar& rhs);
  UniTensor cpr(const UniTensor& rhs) const;
  UniTensor mod(const UniTensor& rhs) const;
  UniTensor operator+(const UniTensor& rhs) const;
  UniTensor operator-(const UniTensor& rhs) const;
  UniTensor operator*(const UniTensor& rhs) const;
  UniTensor operator/(const UniTensor& rhs) const;
  UniTensor& operator+=(const UniTensor& rhs);
  UniTensor& operator-=(const UniTensor& rhs);
  UniTensor& operator*=(const UniTensor& rhs);
  UniTensor& operator/=(const UniTensor& rhs);
  UniTensor& operator+=(const Scalar& rhs);
  UniTensor& operator-=(const Scalar& rhs);
  UniTensor& operator*=(const Scalar& rhs);
  UniTensor& operator/=(const Scalar& rhs);
  void append(const UniTensor& rhs);
  void append(double value);

  UniTensor conj() const;
  UniTensor& conj_();
  UniTensor trace() const;
  UniTensor trace(std::int64_t a, std::int64_t b) const;
  UniTensor trace(const std::string& a, const std::string& b) const;
  UniTensor& trace_(std::int64_t a, std::int64_t b);
  UniTensor& trace_(const std::string& a, const std::string& b);
  Scalar norm() const;
  UniTensor norm_tensor() const;
  UniTensor abs() const;
  UniTensor& abs_();
  UniTensor exp() const;
  UniTensor& exp_();
  UniTensor pow(double exponent) const;
  UniTensor& pow_(double exponent);
  UniTensor inv(double clip = -1.0) const;
  UniTensor& inv_(double clip = -1.0);
  UniTensor transpose() const;
  UniTensor& transpose_();
  UniTensor dagger() const;
  UniTensor& dagger_();
  UniTensor normalize() const;
  UniTensor& normalize_();
  UniTensor contract(const UniTensor& rhs) const;
  double max() const;
  double min() const;
  std::vector<UniTensor> svd() const;
  std::vector<UniTensor> eigh() const;
  UniTensor inv_m() const;
  UniTensor& inv_m_();
  UniTensor det() const;

  UniTensor get_block() const;
  UniTensor get_block(std::uint64_t index) const;
  UniTensor get_block(const std::vector<std::int64_t>& qidx, bool force = false) const;
  UniTensor get_block_() const;
  UniTensor get_block_(std::uint64_t index) const;
  std::vector<UniTensor> get_blocks() const;
  std::vector<UniTensor> get_blocks_() const;
  void put_block(const UniTensor& block);
  void put_block(const UniTensor& block, std::uint64_t index);
  void put_block_(UniTensor& block, std::uint64_t index = 0);
  std::vector<std::vector<std::int64_t>> get_blocks_qnums() const;
  std::vector<Bond> get_total_qnums() const;
  std::vector<std::int64_t> get_qindices(std::uint64_t index) const;
  std::vector<std::vector<std::uint64_t>> get_itoi() const;
  bool elem_exists(const std::vector<std::uint64_t>& locator) const;

  std::vector<std::string> labels() const;
  void set_labels(const std::vector<std::string>& labels);
  UniTensor& set_label_(std::int64_t index, const std::string& label);
  UniTensor& set_label_(const std::string& old_label, const std::string& label);
  UniTensor& set_label(std::int64_t index, const std::string& label);
  UniTensor& relabel_(const std::vector<std::string>& labels);
  UniTensor& relabel_(std::int64_t index, const std::string& label);
  UniTensor& relabels_(const std::vector<std::string>& labels);
  UniTensor relabel(const std::vector<std::string>& labels) const;
  UniTensor relabels(const std::vector<std::string>& labels) const;
  UniTensor& set_name_(const std::string& name);
  std::uint64_t rowrank() const;
  UniTensor& set_rowrank_(std::uint64_t rowrank);
  UniTensor set_rowrank(std::uint64_t rowrank) const;
  UniTensor& tag_();
  void init_by_bonds(const std::vector<std::uint64_t>& bond_dims,
                     ssot::Dtype dtype = ssot::Dtype::Float64);

  void save(const std::string& path) const;
  void to_file(const std::string& path) const;
  static UniTensor load(const std::string& path);
  static UniTensor from_file(const std::string& path);
  void save_stream() const;
  static UniTensor load_stream();
  void* gpu_ptr();
  void* gpu_ptr_as();
  void print_diagram() const;
  void print_blocks() const;
  void print_block(std::uint64_t index = 0) const;
  UniTensor& convert_from_(const UniTensor& src, double tol = 0.0, bool force = false);
  UniTensor& convert_from(const UniTensor& src, double tol = 0.0, bool force = false);

  UniTensor astype(ssot::Dtype dtype) const;
  UniTensor to(int device) const;
  UniTensor& to_(int device);
  UniTensor real() const;
  UniTensor imag() const;

  double item() const;
  void fill(double value);
  UniTensor get(const std::vector<std::vector<std::int64_t>>& accessors) const;
  UniTensor get(const std::vector<Accessor>& accessors) const;
  void set(const std::vector<std::vector<std::int64_t>>& accessors, const UniTensor& value);
  void set(const std::vector<std::vector<std::int64_t>>& accessors, double value);
  void set(const std::vector<Accessor>& accessors, const UniTensor& value);
  UniTensor operator()(const std::vector<std::vector<std::int64_t>>& accessors) const;
  UniTensor operator[](std::int64_t index) const;
  UniTensor operator[](const std::vector<Accessor>& accessors) const;
  void* ptr();
  const void* ptr() const;

  template <class T>
  T at(const std::vector<std::uint64_t>& locator) const {
    const std::uint64_t index = storage_index(locator);
    return static_cast<const T*>(storage())[index];
  }

  template <class T>
  T at(const std::vector<std::string>& labels, const std::vector<std::uint64_t>& locator) const {
    return at<T>(reorder_by_labels(labels, locator));
  }

  template <class T>
  T* ptr_as() {
    return static_cast<T*>(storage());
  }

  static UniTensor zeros(const std::vector<std::uint64_t>& shape,
                         const std::vector<std::string>& labels = {},
                         ssot::Dtype dtype = ssot::Dtype::Float64);
  static UniTensor ones(const std::vector<std::uint64_t>& shape,
                        const std::vector<std::string>& labels = {},
                        ssot::Dtype dtype = ssot::Dtype::Float64);
  static UniTensor identity(std::uint64_t dim, bool is_diag = false,
                            ssot::Dtype dtype = ssot::Dtype::Float64);
  static UniTensor eye(std::uint64_t dim, bool is_diag = false,
                       ssot::Dtype dtype = ssot::Dtype::Float64);
  static UniTensor arange(double count, ssot::Dtype dtype = ssot::Dtype::Float64);
  static UniTensor arange(double start, double end, double step,
                          ssot::Dtype dtype = ssot::Dtype::Float64);
  static UniTensor linspace(double start, double end, std::uint64_t count,
                            ssot::Dtype dtype = ssot::Dtype::Float64);
  static UniTensor normal(const std::vector<std::uint64_t>& shape, double mean, double stddev,
                          std::uint64_t seed, const std::vector<std::string>& labels = {},
                          ssot::Dtype dtype = ssot::Dtype::Float64);
  static UniTensor uniform(const std::vector<std::uint64_t>& shape, double low, double high,
                           unsigned int seed, const std::vector<std::string>& labels = {},
                           ssot::Dtype dtype = ssot::Dtype::Float64);

  const ssot::RankNLayout& layout() const;
  const ssot::TensorMeta& meta() const;
  std::uint64_t nbytes() const;
  std::uint64_t storage_index(const std::vector<std::uint64_t>& locator) const;
  std::vector<std::uint64_t> reorder_by_labels(const std::vector<std::string>& order,
                                               const std::vector<std::uint64_t>& locator) const;
  void adopt_view(ssot::Dtype dtype, int device, const ssot::RankNLayout& layout,
                  void* data, std::uint64_t nbytes, std::shared_ptr<void> keep);
  void sync_meta();

  UniTensor state_clone() const;
  ssot::RankNLayout& layout_mut();
  std::vector<std::string>& labels_mut();
  const std::vector<std::string>& labels_view() const;
  std::vector<Bond>& bonds_mut();
  const std::vector<Bond>& bonds_view() const;
  void set_buffer(std::shared_ptr<void> keep, void* data, std::uint64_t nbytes);
  void set_layout_copy(const ssot::RankNLayout& layout);
  void take_storage_from(const UniTensor& src);
  void take_trace_from(const UniTensor& src);
  void set_name_text(const std::string& name);
  void assign_rowrank(std::uint64_t rowrank);
  std::uint64_t rowrank_value() const;
  void assign_diag(bool value);
  void assign_tag_flags(bool tag, bool braket);
  void assign_dtype(ssot::Dtype dtype);
  std::uint64_t sector_count() const;
  const ssot::RankNLayout& sector_layout(std::uint64_t index) const;
  void* sector_data_mut(std::uint64_t index);
  const void* sector_data_view(std::uint64_t index) const;
  std::uint64_t sector_nbytes_at(std::uint64_t index) const;
  std::shared_ptr<void> sector_keep_at(std::uint64_t index) const;
  const std::vector<std::int64_t>& sector_qnums_at(std::uint64_t index) const;
  bool sector_signflip_at(std::uint64_t index) const;
  void set_sector_signflip_at(std::uint64_t index, bool value);
  void set_sector_value_at(std::uint64_t index, double value);
  void replace_sector_buffer(std::uint64_t index, std::shared_ptr<void> keep, void* data,
                             std::uint64_t nbytes);
  void share_sector_buffer(std::uint64_t index, void* data, std::uint64_t nbytes);
  void retain_sectors(std::uint64_t count);
  void group_sectors_by_qnums();
  void apply_sector_signs();

 public:
  struct State;

 private:
  std::shared_ptr<State> state_;
  void require_init() const;
  void ensure_unique_layout();
  friend struct UniTensorAccess;
};

}  // namespace cytnx
