#include "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"
#include "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include <cstring>
#include <string>
#include <vector>

namespace cytnx {

namespace {

std::uint64_t layout_size(const ssot::RankNLayout& layout) {
  if (layout.rank == 0) return 1;
  std::uint64_t n = 1;
  for (std::uint64_t i = 0; i < layout.rank; ++i) {
    if (layout.dims[i] == 0) return 0;
    n *= layout.dims[i];
  }
  return n;
}

void reset_identity(ssot::RankNLayout& layout) {
  for (std::uint64_t i = 0; i < layout.rank; ++i) {
    layout.mapper[i] = i;
    layout.invmapper[i] = i;
  }
  layout.contiguous = true;
  layout.row_major = true;
}

void reorder_meta(UniTensor& tensor, const std::vector<std::uint64_t>& axes) {
  std::vector<std::string>& labels_ref = tensor.labels_mut();
  std::vector<Bond>& bonds_ref = tensor.bonds_mut();
  if (labels_ref.size() == axes.size()) {
    std::vector<std::string> labels(axes.size());
    std::vector<Bond> bonds(axes.size());
    for (std::size_t i = 0; i < axes.size(); ++i) {
      labels[i] = labels_ref[axes[i]];
      bonds[i] = bonds_ref[axes[i]];
    }
    labels_ref = labels;
    bonds_ref = bonds;
  }
}

}  // namespace

UniTensor& UniTensor::permute_(const std::vector<std::uint64_t>& axes) {
  require_init();
  ensure_unique_layout();
  if (is_diag()) {
    if (axes.size() != rank()) throw error("permute rank does not match the tensor rank.");
    reorder_meta(*this, axes);
    sync_meta();
    return *this;
  }
  ssot::RankNLayout& layout_ref = layout_mut();
  if (axes.size() != layout_ref.rank) {
    throw error("permute rank does not match the tensor rank.");
  }
  std::vector<char> seen(layout_ref.rank, 0);
  for (std::uint64_t axis : axes) {
    if (axis >= layout_ref.rank) throw error("permute axis is out of range.");
    if (seen[axis]) throw error("permute axis is duplicated.");
    seen[axis] = 1;
  }

  std::vector<std::uint64_t> new_mapper(layout_ref.rank);
  std::vector<std::uint64_t> new_shape(layout_ref.rank);
  for (std::uint64_t i = 0; i < layout_ref.rank; ++i) {
    layout_ref.invmapper[layout_ref.mapper[axes[i]]] = i;
    new_mapper[i] = layout_ref.mapper[axes[i]];
    new_shape[i] = layout_ref.dims[axes[i]];
  }
  for (std::uint64_t i = 0; i < layout_ref.rank; ++i) {
    layout_ref.dims[i] = new_shape[i];
    layout_ref.mapper[i] = new_mapper[i];
  }
  bool contiguous = true;
  for (std::uint64_t i = 0; i < layout_ref.rank; ++i) {
    if (layout_ref.mapper[i] != i) {
      contiguous = false;
      break;
    }
  }
  layout_ref.contiguous = contiguous;
  reorder_meta(*this, axes);
  sync_meta();
  return *this;
}

UniTensor UniTensor::permute(const std::vector<std::uint64_t>& axes) const {
  require_init();
  UniTensor out = state_clone();
  out.permute_(axes);
  return out;
}

UniTensor& UniTensor::permute_(const std::vector<std::string>& labels, std::int64_t rowrank) {
  require_init();
  std::vector<std::uint64_t> axes;
  for (const std::string& label : labels) {
    const std::int64_t idx = get_index(label);
    if (idx < 0) throw error("permute label is absent.");
    axes.push_back(static_cast<std::uint64_t>(idx));
  }
  permute_(axes);
  if (rowrank >= 0) set_rowrank_(static_cast<std::uint64_t>(rowrank));
  return *this;
}

UniTensor UniTensor::permute(const std::vector<std::string>& labels, std::int64_t rowrank) const {
  require_init();
  UniTensor out = state_clone();
  out.permute_(labels, rowrank);
  return out;
}

UniTensor UniTensor::contiguous() const {
  require_init();
  if (layout().contiguous) return *this;
  UniTensor out = state_clone();
  out.contiguous_();
  return out;
}

UniTensor& UniTensor::contiguous_() {
  require_init();
  if (layout().contiguous) return *this;

  const ssot::RankNLayout current = layout();
  const std::uint64_t width = ssot::dtype_nbytes(dtype());
  const std::uint64_t nelem = layout_size(current);
  auto _arena_alloc = cytnx::conn_presentation_memory::allocate_bytes(nelem * width, false);
  if (_arena_alloc.code != ssot::ErrorCode::Ok) throw error("Arena allocate failed.");
  auto* dst = static_cast<std::uint8_t*>(_arena_alloc.lease.data);
  const auto* src = static_cast<const std::uint8_t*>(storage());
  for (std::uint64_t linear = 0; linear < nelem; ++linear) {
    std::vector<std::uint64_t> locator(current.rank, 0);
    std::uint64_t rest = linear;
    for (std::int64_t i = static_cast<std::int64_t>(current.rank) - 1; i >= 0; --i) {
      const std::uint64_t axis = static_cast<std::uint64_t>(i);
      locator[axis] = rest % current.dims[axis];
      rest /= current.dims[axis];
    }
    const std::uint64_t src_index = storage_index(locator);
    if (src != nullptr && width > 0 && dst != nullptr) {
      std::memcpy(dst + linear * width, src + src_index * width,
                  static_cast<std::size_t>(width));
    }
  }
  set_buffer(_arena_alloc.keep_alive, (nelem * width == 0) ? nullptr : _arena_alloc.lease.data, nelem * width);
  reset_identity(layout_mut());
  return *this;
}

UniTensor& UniTensor::reshape_(const std::vector<std::int64_t>& new_shape) {
  require_init();
  if (is_tag()) throw error("tagged reshape faults.");
  if (is_diag()) to_dense_();
  if (!layout().contiguous) contiguous_();
  if (new_shape.size() > ssot::k_rank_n_cap) throw error("reshape rank exceeds cap.");

  int infer = -1;
  std::uint64_t known = 1;
  for (std::size_t i = 0; i < new_shape.size(); ++i) {
    if (new_shape[i] == -1) {
      if (infer != -1) throw error("reshape allows one inferred dimension.");
      infer = static_cast<int>(i);
      continue;
    }
    if (new_shape[i] < -1) throw error("reshape dimension is invalid.");
    if (new_shape[i] == 0) {
      known = 0;
      continue;
    }
    known *= static_cast<std::uint64_t>(new_shape[i]);
  }
  const std::uint64_t current = size();
  std::vector<std::uint64_t> dims(new_shape.size());
  for (std::size_t i = 0; i < new_shape.size(); ++i) {
    if (static_cast<int>(i) == infer) continue;
    dims[i] = static_cast<std::uint64_t>(new_shape[i]);
  }
  if (infer != -1) {
    if (known == 0) throw error("reshape cannot infer a dimension from a zero extent.");
    if (current % known != 0) throw error("reshape size does not match.");
    dims[static_cast<std::size_t>(infer)] = current / known;
  } else {
    std::uint64_t product = 1;
    bool zero = false;
    for (std::uint64_t d : dims) {
      if (d == 0) zero = true;
      product *= d == 0 ? 1 : d;
    }
    if (dims.empty()) product = 1;
    if (zero) product = 0;
    if (product != current && !(dims.empty() && current == 1)) {
      throw error("reshape size does not match.");
    }
  }

  layout_mut().rank = dims.size();
  for (std::uint64_t i = 0; i < dims.size(); ++i) layout_mut().dims[i] = dims[i];
  reset_identity(layout_mut());
  labels_mut().clear();
  bonds_mut().clear();
  for (std::uint64_t i = 0; i < dims.size(); ++i) {
    labels_mut().push_back(std::to_string(i));
    bonds_mut().push_back(Bond(dims[i]));
  }
  sync_meta();
  return *this;
}

UniTensor& UniTensor::reshape_(const std::vector<std::int64_t>& new_shape, std::uint64_t rowrank) {
  reshape_(new_shape);
  set_rowrank_(rowrank);
  return *this;
}

UniTensor UniTensor::reshape(const std::vector<std::int64_t>& new_shape) const {
  require_init();
  UniTensor out;
  if (layout().contiguous) {
    out = state_clone();
  } else {
    out = contiguous();
  }
  out.reshape_(new_shape);
  return out;
}

UniTensor UniTensor::reshape(const std::vector<std::int64_t>& new_shape, std::uint64_t rowrank) const {
  UniTensor out = reshape(new_shape);
  out.set_rowrank_(rowrank);
  return out;
}

UniTensor UniTensor::flatten() const {
  UniTensor out = clone();
  out.flatten_();
  return out;
}

void UniTensor::flatten_() {
  require_init();
  contiguous_();
  reshape_({-1});
}

UniTensor UniTensor::to_dense() const {
  require_init();
  if (!is_diag()) return clone();
  UniTensor out = clone();
  out.to_dense_();
  return out;
}

UniTensor& UniTensor::to_dense_() {
  require_init();
  if (!is_diag()) return *this;
  const std::uint64_t dim = bonds_view().empty() ? 0 : bonds_view()[0].dim();
  const std::uint64_t width = ssot::dtype_nbytes(dtype());
  auto _arena_alloc = cytnx::conn_presentation_memory::allocate_bytes(dim * dim * width, true);
  if (_arena_alloc.code != ssot::ErrorCode::Ok) throw error("Arena allocate failed.");
  auto* raw = static_cast<std::uint8_t*>(_arena_alloc.lease.data);
  if (dtype() == ssot::Dtype::Float64 && storage() != nullptr && raw != nullptr) {
    const auto* src = static_cast<const double*>(storage());
    auto* dst = reinterpret_cast<double*>(raw);
    for (std::uint64_t i = 0; i < dim; ++i) dst[i * dim + i] = src[i];
  } else if (storage() != nullptr && raw != nullptr) {
    const auto* src = static_cast<const std::uint8_t*>(storage());
    for (std::uint64_t i = 0; i < dim; ++i) {
      std::memcpy(raw + (i * dim + i) * width, src + i * width, static_cast<std::size_t>(width));
    }
  }
  set_buffer(_arena_alloc.keep_alive,
             (dim * dim * width == 0) ? nullptr : _arena_alloc.lease.data, dim * dim * width);
  ssot::RankNLayout next{};
  next.rank = 2;
  next.dims[0] = dim;
  next.dims[1] = dim;
  next.mapper[0] = 0;
  next.mapper[1] = 1;
  next.invmapper[0] = 0;
  next.invmapper[1] = 1;
  next.contiguous = true;
  next.row_major = true;
  set_layout_copy(next);
  assign_diag(false);
  sync_meta();
  return *this;
}

UniTensor& UniTensor::combine_bond_(const std::vector<std::string>& indicators, bool permute_back) {
  require_init();
  if (indicators.size() < 2) throw error("combine_bond_ requires at least two indicators.");
  if (is_diag()) throw error("combine_bond_ rejects a diagonal container.");
  std::vector<std::string> order = indicators;
  for (const std::string& label : labels_view()) {
    bool selected = false;
    for (const std::string& indicator : indicators) {
      if (indicator == label) selected = true;
    }
    if (!selected) order.push_back(label);
  }
  permute_(order, -1);
  contiguous_();
  std::uint64_t combined = 1;
  for (std::size_t i = 0; i < indicators.size(); ++i) combined *= shape()[i];
  std::vector<std::int64_t> next;
  next.push_back(static_cast<std::int64_t>(combined));
  for (std::uint64_t i = static_cast<std::uint64_t>(indicators.size()); i < rank(); ++i) {
    next.push_back(static_cast<std::int64_t>(shape()[i]));
  }
  const std::string kept = indicators[0];
  reshape_(next);
  if (!labels_mut().empty()) labels_mut()[0] = kept;
  (void)permute_back;
  sync_meta();
  return *this;
}

UniTensor UniTensor::combine_bond(const std::vector<std::string>& indicators, bool permute_back) const {
  UniTensor out = clone();
  out.combine_bond_(indicators, permute_back);
  return out;
}

UniTensor& UniTensor::combine_bonds(const std::vector<std::string>& indicators, bool permute_back) {
  return combine_bond_(indicators, permute_back);
}

UniTensor& UniTensor::truncate_(std::uint64_t index, std::uint64_t dim) {
  require_init();
  if (uten_type() == 0) {
    throw error("dense truncate stays a named gap while truncate_owned_stub returns Invalid.");
  }
  if (index >= bonds_view().size()) throw error("truncate index is out of range.");
  std::uint64_t kept = 0;
  std::uint64_t used = 0;
  for (std::uint64_t i = 0; i < sector_count(); ++i) {
    const ssot::RankNLayout& sector_shape = sector_layout(i);
    const std::uint64_t deg = sector_shape.rank == 0 ? 1 : sector_shape.dims[0];
    if (used >= dim) break;
    if (used + deg <= dim) {
      ++kept;
      used += deg;
    } else {
      break;
    }
  }
  retain_sectors(kept);
  if (!bonds_view().empty()) {
    Bond current = bonds_view()[index];
    bonds_mut()[index] = Bond(dim, current.dir(), current.syms(), current.qnums(),
                              current.get_degeneracies());
    if (bonds_view().size() > 1) {
      Bond other = bonds_view()[1 - index];
      bonds_mut()[1 - index] = Bond(dim, other.dir(), other.syms(), other.qnums(),
                                    other.get_degeneracies());
    }
  }
  sync_meta();
  return *this;
}

UniTensor& UniTensor::truncate_(const std::string& label, std::uint64_t dim) {
  const std::int64_t index = get_index(label);
  if (index < 0) throw error("truncate label is absent.");
  return truncate_(static_cast<std::uint64_t>(index), dim);
}

UniTensor UniTensor::truncate(std::uint64_t index, std::uint64_t dim) const {
  UniTensor out = clone();
  out.truncate_(index, dim);
  return out;
}

UniTensor& UniTensor::group_basis_() {
  require_init();
  if (uten_type() == 0) return *this;
  group_sectors_by_qnums();
  return *this;
}

UniTensor UniTensor::group_basis() const {
  UniTensor out = clone();
  out.group_basis_();
  return out;
}

}  // namespace cytnx
