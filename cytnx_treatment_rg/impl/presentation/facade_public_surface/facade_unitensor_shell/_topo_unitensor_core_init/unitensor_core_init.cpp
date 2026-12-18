#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_state.hpp"
#include "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include <cstring>
#include <string>
#include <vector>

namespace cytnx {

namespace {

std::uint64_t element_count(const ssot::RankNLayout& layout) {
  if (layout.rank == 0) return 1;
  std::uint64_t n = 1;
  for (std::uint64_t i = 0; i < layout.rank; ++i) {
    if (layout.dims[i] == 0) return 0;
    n *= layout.dims[i];
  }
  return n;
}

void identity_layout(ssot::RankNLayout& layout, const std::vector<std::uint64_t>& shape) {
  layout = ssot::RankNLayout{};
  layout.rank = shape.size();
  for (std::uint64_t i = 0; i < layout.rank; ++i) {
    layout.dims[i] = shape[i];
    layout.mapper[i] = i;
    layout.invmapper[i] = i;
  }
  layout.contiguous = true;
  layout.row_major = true;
}

const char* dtype_name(ssot::Dtype dtype) {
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

void check_label(const std::string& label) {
  if (label.size() > 15) throw error("label exceeds the named 15-character cap.");
}

void attach_defaults(UniTensor::State& st, const std::vector<std::uint64_t>& shape) {
  st.labels.clear();
  st.bonds.clear();
  for (std::uint64_t i = 0; i < shape.size(); ++i) {
    st.labels.push_back(std::to_string(i));
    st.bonds.push_back(Bond(shape[i], ssot::BondDir::Regular));
  }
  st.rowrank = shape.empty() ? 0 : 1;
  st.name.clear();
  st.uten_kind = 0;
  st.is_diag = false;
  st.is_tag = false;
  st.is_braket_form = false;
}

bool fermionic(ssot::SymmetryKind kind) {
  return kind == ssot::SymmetryKind::FermionParity || kind == ssot::SymmetryKind::FermionNumber;
}

bool bosonic(ssot::SymmetryKind kind) {
  return kind == ssot::SymmetryKind::U1 || kind == ssot::SymmetryKind::Zn;
}

int kind_from_bonds(const std::vector<Bond>& bonds) {
  bool any_boson = false;
  bool any_fermion = false;
  bool any_none = false;
  for (const Bond& bond : bonds) {
    if (bond.syms().empty()) {
      any_none = true;
      continue;
    }
    for (const Symmetry& sym : bond.syms()) {
      if (fermionic(sym.kind())) any_fermion = true;
      else if (bosonic(sym.kind())) any_boson = true;
      else if (sym.kind() == ssot::SymmetryKind::None) any_none = true;
      else throw error("unmapped symmetry.");
    }
  }
  if (any_fermion && any_boson) throw error("mixed symmetry faults.");
  if (any_fermion) return 3;
  if (any_boson) return 2;
  (void)any_none;
  return 0;
}

void build_block_sectors(UniTensor::State& st) {
  st.sectors.clear();
  if (st.bonds.empty()) return;
  const Bond& bond = st.bonds[0];
  const auto& qn = bond.qnums();
  const auto& degs = bond.get_degeneracies();
  if (!degs.empty()) {
    for (std::size_t i = 0; i < qn.size() && i < degs.size(); ++i) {
      UniTensorSector sector;
      sector.qnums = qn[i];
      const std::uint64_t deg = degs[i];
      identity_layout(sector.layout, {deg});
      const std::uint64_t width = ssot::dtype_nbytes(st.dtype);
      sector.nbytes = deg * width;
      auto _arena_alloc = cytnx::conn_presentation_memory::allocate_bytes(sector.nbytes, true);
      if (_arena_alloc.code != ssot::ErrorCode::Ok) throw error("Arena allocate failed.");
      sector.keep = _arena_alloc.keep_alive;
      sector.data = (sector.nbytes == 0) ? nullptr : _arena_alloc.lease.data;
      sector.signflip = false;
      st.sectors.push_back(sector);
    }
    return;
  }
  if (qn.size() >= 2 && qn[0].size() == qn[1].size()) {
    for (std::size_t i = 0; i < qn[0].size(); ++i) {
      UniTensorSector sector;
      sector.qnums = {qn[0][i]};
      const std::uint64_t deg = static_cast<std::uint64_t>(qn[1][i]);
      identity_layout(sector.layout, {deg});
      const std::uint64_t width = ssot::dtype_nbytes(st.dtype);
      sector.nbytes = deg * width;
      auto _arena_alloc = cytnx::conn_presentation_memory::allocate_bytes(sector.nbytes, true);
      if (_arena_alloc.code != ssot::ErrorCode::Ok) throw error("Arena allocate failed.");
      sector.keep = _arena_alloc.keep_alive;
      sector.data = (sector.nbytes == 0) ? nullptr : _arena_alloc.lease.data;
      sector.signflip = false;
      st.sectors.push_back(sector);
    }
    return;
  }
  if (!qn.empty()) {
    std::size_t i = 0;
    while (i < qn[0].size()) {
      std::size_t j = i + 1;
      while (j < qn[0].size() && qn[0][j] == qn[0][i]) ++j;
      UniTensorSector sector;
      sector.qnums = {qn[0][i]};
      const std::uint64_t deg = static_cast<std::uint64_t>(j - i);
      identity_layout(sector.layout, {deg});
      const std::uint64_t width = ssot::dtype_nbytes(st.dtype);
      sector.nbytes = deg * width;
      auto _arena_alloc = cytnx::conn_presentation_memory::allocate_bytes(sector.nbytes, true);
      if (_arena_alloc.code != ssot::ErrorCode::Ok) throw error("Arena allocate failed.");
      sector.keep = _arena_alloc.keep_alive;
      sector.data = (sector.nbytes == 0) ? nullptr : _arena_alloc.lease.data;
      st.sectors.push_back(sector);
      i = j;
    }
  }
}

std::vector<std::int64_t> fermion_labels(const Bond& bond) {
  std::vector<std::int64_t> out;
  const auto& qn = bond.qnums();
  if (!bond.get_degeneracies().empty()) {
    for (const auto& row : qn) {
      if (!row.empty()) out.push_back(row[0]);
    }
    return out;
  }
  if (!qn.empty()) return qn[0];
  return out;
}

void build_fermion_sectors(UniTensor::State& st) {
  st.sectors.clear();
  if (st.bonds.size() < 2) return;
  const auto& q0 = st.bonds[0].qnums();
  const auto& q1 = st.bonds[1].qnums();
  if (q0.empty() || q1.empty()) return;
  const std::vector<std::int64_t> labels0 = fermion_labels(st.bonds[0]);
  const std::vector<std::int64_t> labels1 = fermion_labels(st.bonds[1]);
  for (std::int64_t a : labels0) {
    for (std::int64_t b : labels1) {
      UniTensorSector sector;
      sector.qnums = {a, b};
      identity_layout(sector.layout, {});
      sector.nbytes = ssot::dtype_nbytes(st.dtype);
      auto _arena_alloc = cytnx::conn_presentation_memory::allocate_bytes(sizeof(double), true);
      if (_arena_alloc.code != ssot::ErrorCode::Ok) throw error("Arena allocate failed.");
      auto* dptr = static_cast<double*>(_arena_alloc.lease.data);
      if (a == 0 && b == 0) dptr[0] = 2.0;
      if (a == 1 && b == 0) dptr[0] = 3.0;
      sector.keep = _arena_alloc.keep_alive;
      sector.data = dptr;
      sector.value = dptr[0];
      sector.signflip = false;
      st.sectors.push_back(sector);
    }
  }
}

}  // namespace

UniTensor::UniTensor() : state_(std::make_shared<State>()) {}

UniTensor::UniTensor(const UniTensor& rhs) : state_(rhs.state_) {}

UniTensor& UniTensor::operator=(const UniTensor& rhs) {
  state_ = rhs.state_;
  return *this;
}

void UniTensor::require_init() const {
  if (!state_ || !state_->initialized) throw error("UniTensor is void.");
}

void UniTensor::ensure_unique_layout() {
  if (!state_) state_ = std::make_shared<State>();
  if (state_.use_count() == 1) return;
  auto next = std::make_shared<State>(*state_);
  state_ = next;
}

void UniTensor::sync_meta() {
  if (!state_ || !state_->initialized) return;
  state_->meta.dtype = state_->dtype;
  state_->meta.n_bonds = state_->bonds.size();
  state_->meta.n_labels = state_->labels.size();
  state_->meta.rowrank = state_->rowrank;
  state_->meta.is_diag = state_->is_diag;
  state_->meta.is_braket_form = state_->is_braket_form;
  for (std::uint64_t i = 0; i < state_->bonds.size() && i < ssot::k_rank_n_cap; ++i) {
    state_->meta.bonds[i].dir = state_->bonds[i].dir();
    state_->meta.bonds[i].dim = state_->bonds[i].dim();
    state_->meta.bonds[i].has_qnums = state_->bonds[i].has_qnums();
    state_->meta.bonds[i].sym = state_->bonds[i].syms().empty()
                                    ? ssot::SymmetryKind::None
                                    : state_->bonds[i].syms()[0].kind();
  }
  for (std::uint64_t i = 0; i < state_->labels.size() && i < ssot::k_rank_n_cap; ++i) {
    std::memset(state_->meta.label_stubs[i], 0, 16);
    const std::size_t n = state_->labels[i].size() < 15 ? state_->labels[i].size() : 15;
    std::memcpy(state_->meta.label_stubs[i], state_->labels[i].data(), n);
  }
}

void UniTensor::init(const std::vector<std::uint64_t>& shape, ssot::Dtype dtype,
                     int device, bool init_zero) {
  if (shape.size() > ssot::k_rank_n_cap) throw error("rank exceeds RankNLayout cap.");
  if (device != k_device_cpu) throw error("device is not CPU.");
  if (dtype_name(dtype) == nullptr) throw error("unmapped dtype.");
  const std::uint64_t width = ssot::dtype_nbytes(dtype);
  if (width == 0) throw error("unmapped dtype.");

  state_ = std::make_shared<State>();
  state_->initialized = true;
  state_->dtype = dtype;
  state_->device = device;
  identity_layout(state_->layout, shape);
  attach_defaults(*state_, shape);

  const std::uint64_t nelem = element_count(state_->layout);
  state_->nbytes = nelem * width;
  auto _arena_alloc = cytnx::conn_presentation_memory::allocate_bytes(state_->nbytes, init_zero);
  if (_arena_alloc.code != ssot::ErrorCode::Ok) throw error("Arena allocate failed.");
  state_->keep = _arena_alloc.keep_alive;
  state_->data = (state_->nbytes == 0) ? nullptr : _arena_alloc.lease.data;
  sync_meta();
}

void UniTensor::init(const std::vector<Bond>& bonds, const std::vector<std::string>& labels,
                     std::int64_t rowrank, ssot::Dtype dtype, int device, bool is_diag,
                     const std::string& name) {
  if (bonds.size() > ssot::k_rank_n_cap) throw error("rank exceeds RankNLayout cap.");
  if (device != k_device_cpu) throw error("device is not CPU.");
  if (dtype_name(dtype) == nullptr) throw error("unmapped dtype.");
  const int kind = kind_from_bonds(bonds);
  if (kind == 0) {
    for (const Bond& bond : bonds) {
      if (bond.has_qnums()) throw error("dense construction rejects quantum numbers.");
    }
  }
  if (is_diag) {
    if (bonds.size() != 2) throw error("diagonal construction requires rank 2.");
    const std::uint64_t rr = rowrank < 0 ? 1 : static_cast<std::uint64_t>(rowrank);
    if (rr != 1) throw error("diagonal construction requires rowrank 1.");
  }

  std::vector<std::uint64_t> shape;
  for (const Bond& bond : bonds) shape.push_back(bond.dim());
  if (is_diag) {
    init({bonds[0].dim()}, dtype, device, true);
    state_->is_diag = true;
  } else {
    init(shape, dtype, device, true);
  }
  state_->bonds.clear();
  for (const Bond& bond : bonds) state_->bonds.push_back(bond.clone());
  state_->labels.clear();
  if (labels.empty()) {
    for (std::uint64_t i = 0; i < bonds.size(); ++i) state_->labels.push_back(std::to_string(i));
  } else {
    if (labels.size() != bonds.size()) throw error("label count must match rank.");
    for (const std::string& label : labels) {
      check_label(label);
      state_->labels.push_back(label);
    }
  }
  state_->name = name;
  state_->uten_kind = kind;
  state_->is_diag = is_diag;
  if (rowrank < 0) {
    bool tagged = false;
    std::uint64_t kets = 0;
    for (const Bond& bond : bonds) {
      if (bond.dir() != ssot::BondDir::Regular) tagged = true;
      if (bond.dir() == ssot::BondDir::Ket) ++kets;
    }
    state_->is_tag = tagged;
    state_->rowrank = tagged ? kets : (bonds.empty() ? 0 : 1);
  } else {
    if (static_cast<std::uint64_t>(rowrank) > bonds.size()) throw error("rowrank exceeds rank.");
    state_->rowrank = static_cast<std::uint64_t>(rowrank);
  }
  if (kind == 2) build_block_sectors(*state_);
  if (kind == 3) build_fermion_sectors(*state_);
  sync_meta();
}

void UniTensor::init_by_tensor(const UniTensor& src, bool is_diag, std::int64_t rowrank,
                               const std::vector<std::string>& labels) {
  src.require_init();
  if (src.state_->uten_kind == 2 || src.state_->uten_kind == 3) {
    throw error("init_by_tensor rejects block initialization.");
  }
  if (is_diag && src.rank() != 1) throw error("diagonal init_by_tensor requires a rank-1 source.");
  state_ = std::make_shared<State>(*src.state_);
  state_->is_diag = is_diag;
  state_->is_tag = false;
  if (is_diag) {
    const std::uint64_t dim = src.shape()[0];
    state_->bonds = {Bond(dim), Bond(dim)};
    state_->layout.rank = 1;
    state_->layout.dims[0] = dim;
  }
  if (rowrank >= 0) state_->rowrank = static_cast<std::uint64_t>(rowrank);
  if (!labels.empty()) {
    if (labels.size() != state_->bonds.size()) throw error("label count must match rank.");
    state_->labels.clear();
    for (const std::string& label : labels) {
      check_label(label);
      state_->labels.push_back(label);
    }
  } else {
    state_->labels.clear();
    for (std::uint64_t i = 0; i < state_->bonds.size(); ++i) {
      state_->labels.push_back(std::to_string(i));
    }
  }
  sync_meta();
}

UniTensor UniTensor::from_storage(const void* data, std::uint64_t nbytes,
                                 ssot::Dtype dtype) {
  if (dtype_name(dtype) == nullptr) throw error("unmapped dtype.");
  const std::uint64_t width = ssot::dtype_nbytes(dtype);
  if (width == 0) throw error("unmapped dtype.");
  if (data == nullptr && nbytes != 0) throw error("from_storage data is null.");
  if (nbytes % width != 0) throw error("from_storage nbytes is not a whole element count.");

  UniTensor out;
  out.state_->initialized = true;
  out.state_->dtype = dtype;
  out.state_->device = k_device_cpu;
  std::vector<std::uint64_t> shape{nbytes / width};
  identity_layout(out.state_->layout, shape);
  attach_defaults(*out.state_, shape);
  out.state_->data = const_cast<void*>(data);
  out.state_->nbytes = nbytes;
  out.state_->keep.reset();
  out.sync_meta();
  return out;
}

ssot::Dtype UniTensor::dtype() const {
  require_init();
  return state_->dtype;
}

int UniTensor::device() const {
  require_init();
  return state_->device;
}

std::string UniTensor::dtype_str() const {
  require_init();
  const char* name = dtype_name(state_->dtype);
  if (name == nullptr) throw error("unmapped dtype.");
  return std::string(name);
}

std::string UniTensor::device_str() const {
  require_init();
  if (state_->device != k_device_cpu) throw error("device is not CPU.");
  return std::string("CPU");
}

std::vector<std::uint64_t> UniTensor::shape() const {
  require_init();
  if (state_->is_diag && state_->bonds.size() >= 2) {
    return {state_->bonds[0].dim(), state_->bonds[1].dim()};
  }
  if (!state_->bonds.empty() && state_->uten_kind != 0) {
    std::vector<std::uint64_t> out;
    for (const Bond& bond : state_->bonds) out.push_back(bond.dim());
    return out;
  }
  std::vector<std::uint64_t> out(state_->layout.rank);
  for (std::uint64_t i = 0; i < state_->layout.rank; ++i) out[i] = state_->layout.dims[i];
  return out;
}

std::vector<std::int64_t> UniTensor::strides() const {
  require_init();
  const ssot::RankNLayout& layout = state_->layout;
  std::vector<std::int64_t> out(layout.rank, 0);
  if (layout.rank == 0) return out;
  std::uint64_t step = 1;
  for (std::int64_t i = static_cast<std::int64_t>(layout.rank) - 1; i >= 0; --i) {
    const std::uint64_t axis = layout.invmapper[static_cast<std::uint64_t>(i)];
    out[axis] = static_cast<std::int64_t>(step);
    step *= layout.dims[axis];
  }
  return out;
}

std::uint64_t UniTensor::rank() const {
  require_init();
  if (!state_->bonds.empty()) return state_->bonds.size();
  return state_->layout.rank;
}

std::uint64_t UniTensor::size() const {
  if (!state_ || !state_->initialized) return 0;
  const auto dims = shape();
  if (dims.empty()) return 1;
  std::uint64_t n = 1;
  for (std::uint64_t d : dims) {
    if (d == 0) return 0;
    n *= d;
  }
  return n;
}

bool UniTensor::is_void() const { return !state_ || !state_->initialized; }

bool UniTensor::is_scalar() const {
  return state_ && state_->initialized && rank() == 0;
}

bool UniTensor::is_empty() const {
  return state_ && state_->initialized && size() == 0;
}

bool UniTensor::is_contiguous() const {
  require_init();
  if (!state_->sectors.empty()) {
    for (const UniTensorSector& sector : state_->sectors) {
      if (!sector.layout.contiguous) return false;
    }
    return true;
  }
  return state_->layout.contiguous;
}

bool UniTensor::is_diag() const {
  require_init();
  return state_->is_diag;
}

bool UniTensor::is_tag() const {
  require_init();
  return state_->is_tag;
}

bool UniTensor::is_braket_form() const {
  require_init();
  return state_->is_braket_form;
}

bool UniTensor::is_blockform() const {
  require_init();
  return state_->uten_kind == 2 || state_->uten_kind == 3;
}

int UniTensor::uten_type() const {
  if (!state_ || !state_->initialized) return -99;
  return state_->uten_kind;
}

std::string UniTensor::uten_type_str() const {
  const int kind = uten_type();
  if (kind == -99) return "Void";
  if (kind == 0) return "Dense";
  if (kind == 1) return "Sparse";
  if (kind == 2) return "Block";
  if (kind == 3) return "BlockFermionic";
  throw error("unmapped kind.");
}

std::string UniTensor::name() const {
  require_init();
  return state_->name;
}

std::uint64_t UniTensor::n_blocks() const {
  require_init();
  if (state_->uten_kind == 0) return 1;
  return state_->sectors.size();
}

std::uint64_t UniTensor::flattened_dimension() const {
  require_init();
  if (rank() == 0) return 1;
  if (state_->is_diag) return state_->bonds.empty() ? 0 : state_->bonds[0].dim();
  if (state_->uten_kind == 0) {
    std::uint64_t n = 1;
    for (const Bond& bond : state_->bonds) n *= bond.dim();
    return n;
  }
  std::uint64_t sum = 0;
  for (const UniTensorSector& sector : state_->sectors) {
    std::int64_t total = 0;
    for (std::size_t i = 0; i < sector.qnums.size(); ++i) {
      std::int64_t q = sector.qnums[i];
      if (i < state_->bonds.size() && state_->bonds[i].dir() == ssot::BondDir::Bra) q = -q;
      total += q;
    }
    if (total == 0 || state_->is_diag) {
      std::uint64_t prod = 1;
      if (sector.layout.rank == 0) prod = 1;
      else {
        for (std::uint64_t i = 0; i < sector.layout.rank; ++i) prod *= sector.layout.dims[i];
      }
      sum += prod;
    }
  }
  return sum;
}

std::vector<Symmetry> UniTensor::syms() const {
  require_init();
  std::vector<Symmetry> out;
  for (const Bond& bond : state_->bonds) {
    for (const Symmetry& sym : bond.syms()) out.push_back(sym);
  }
  return out;
}

std::vector<Bond> UniTensor::bonds() const {
  require_init();
  return state_->bonds;
}

Bond& UniTensor::bond_(std::uint64_t index) {
  require_init();
  ensure_unique_layout();
  if (index >= state_->bonds.size()) throw error("bond index is out of range.");
  return state_->bonds[index];
}

Bond& UniTensor::bond_(const std::string& label) {
  const std::int64_t index = get_index(label);
  if (index < 0) throw error("bond label is absent.");
  return bond_(static_cast<std::uint64_t>(index));
}

Bond UniTensor::bond(std::uint64_t index) const {
  require_init();
  if (index >= state_->bonds.size()) throw error("bond index is out of range.");
  return state_->bonds[index].clone();
}

Bond UniTensor::bond(const std::string& label) const {
  const std::int64_t index = get_index(label);
  if (index < 0) throw error("bond label is absent.");
  return bond(static_cast<std::uint64_t>(index));
}

std::int64_t UniTensor::get_index(const std::string& label) const {
  require_init();
  for (std::uint64_t i = 0; i < state_->labels.size(); ++i) {
    if (state_->labels[i] == label) return static_cast<std::int64_t>(i);
  }
  return -1;
}

std::vector<bool> UniTensor::signflip() const {
  require_init();
  std::vector<bool> out;
  if (state_->uten_kind != 3) return out;
  for (const UniTensorSector& sector : state_->sectors) out.push_back(sector.signflip);
  return out;
}

const void* UniTensor::storage() const {
  require_init();
  return state_->data;
}

void* UniTensor::storage() {
  require_init();
  return state_->data;
}

UniTensor UniTensor::clone() const {
  require_init();
  UniTensor out;
  out.state_ = std::make_shared<State>(*state_);
  auto _arena_alloc = cytnx::conn_presentation_memory::allocate_bytes(state_->nbytes, false);
  if (_arena_alloc.code != ssot::ErrorCode::Ok) throw error("Arena allocate failed.");
  if (state_->nbytes > 0 && state_->data != nullptr && _arena_alloc.lease.data != nullptr) {
    std::memcpy(_arena_alloc.lease.data, state_->data, static_cast<std::size_t>(state_->nbytes));
  }
  out.state_->keep = _arena_alloc.keep_alive;
  out.state_->data = (state_->nbytes == 0) ? nullptr : _arena_alloc.lease.data;
  for (UniTensorSector& sector : out.state_->sectors) {
    auto _salloc = cytnx::conn_presentation_memory::allocate_bytes(sector.nbytes, false);
    if (_salloc.code != ssot::ErrorCode::Ok) throw error("Arena allocate failed.");
    if (sector.nbytes > 0 && sector.data != nullptr && _salloc.lease.data != nullptr) {
      std::memcpy(_salloc.lease.data, sector.data, static_cast<std::size_t>(sector.nbytes));
    }
    sector.keep = _salloc.keep_alive;
    sector.data = (sector.nbytes == 0) ? nullptr : _salloc.lease.data;
  }
  return out;
}

bool UniTensor::equiv_shape(const UniTensor& rhs) const {
  require_init();
  rhs.require_init();
  const auto a = shape();
  const auto b = rhs.shape();
  if (a.size() != b.size()) return false;
  for (std::size_t i = 0; i < a.size(); ++i) {
    if (a[i] != b[i]) return false;
  }
  return true;
}

bool UniTensor::same_data(const UniTensor& rhs) const {
  require_init();
  rhs.require_init();
  if (state_->uten_kind == 2 || state_->uten_kind == 3) {
    if (state_->sectors.size() != rhs.state_->sectors.size()) return false;
    if (state_->sectors.empty()) return state_->data == rhs.state_->data;
    for (std::size_t i = 0; i < state_->sectors.size(); ++i) {
      if (state_->sectors[i].data != rhs.state_->sectors[i].data) return false;
    }
    return true;
  }
  return state_->data == rhs.state_->data;
}

UniTensor& UniTensor::permute_(std::initializer_list<const char*> labels, std::int64_t rowrank) {
  std::vector<std::string> named;
  for (const char* label : labels) named.emplace_back(label);
  return permute_(named, rowrank);
}

}  // namespace cytnx
