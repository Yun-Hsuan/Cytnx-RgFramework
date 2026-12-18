#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_state.hpp"
#include <cstring>
#include <string>
#include <vector>
#include "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"

namespace cytnx {

namespace {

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

}  // namespace

UniTensor UniTensor::state_clone() const {
  UniTensor out;
  out.state_ = std::make_shared<State>(*state_);
  return out;
}

ssot::RankNLayout& UniTensor::layout_mut() { return state_->layout; }

std::vector<std::string>& UniTensor::labels_mut() { return state_->labels; }

const std::vector<std::string>& UniTensor::labels_view() const { return state_->labels; }

std::vector<Bond>& UniTensor::bonds_mut() { return state_->bonds; }

const std::vector<Bond>& UniTensor::bonds_view() const { return state_->bonds; }

void UniTensor::set_buffer(std::shared_ptr<void> keep, void* data, std::uint64_t nbytes) {
  state_->keep = std::move(keep);
  state_->data = data;
  state_->nbytes = nbytes;
}

void UniTensor::set_layout_copy(const ssot::RankNLayout& layout) { state_->layout = layout; }

void UniTensor::take_storage_from(const UniTensor& src) {
  state_->data = src.state_->data;
  state_->keep = src.state_->keep;
  state_->nbytes = src.state_->nbytes;
  state_->layout = src.state_->layout;
}

void UniTensor::take_trace_from(const UniTensor& src) {
  state_->layout = src.state_->layout;
  state_->data = src.state_->data;
  state_->nbytes = src.state_->nbytes;
  state_->keep = src.state_->keep;
  state_->labels = src.state_->labels;
  state_->bonds = src.state_->bonds;
  state_->rowrank = src.state_->rowrank;
  state_->is_diag = false;
}

void UniTensor::set_name_text(const std::string& name) { state_->name = name; }

void UniTensor::assign_rowrank(std::uint64_t rowrank) { state_->rowrank = rowrank; }

std::uint64_t UniTensor::rowrank_value() const { return state_ ? state_->rowrank : 0; }

void UniTensor::assign_diag(bool value) { state_->is_diag = value; }

void UniTensor::assign_tag_flags(bool tag, bool braket) {
  state_->is_tag = tag;
  state_->is_braket_form = braket;
}

void UniTensor::assign_dtype(ssot::Dtype dtype) { state_->dtype = dtype; }

std::uint64_t UniTensor::sector_count() const { return state_ ? state_->sectors.size() : 0; }

const ssot::RankNLayout& UniTensor::sector_layout(std::uint64_t index) const {
  return state_->sectors[index].layout;
}

void* UniTensor::sector_data_mut(std::uint64_t index) { return state_->sectors[index].data; }

const void* UniTensor::sector_data_view(std::uint64_t index) const {
  return state_->sectors[index].data;
}

std::uint64_t UniTensor::sector_nbytes_at(std::uint64_t index) const {
  return state_->sectors[index].nbytes;
}

std::shared_ptr<void> UniTensor::sector_keep_at(std::uint64_t index) const {
  return state_->sectors[index].keep;
}

const std::vector<std::int64_t>& UniTensor::sector_qnums_at(std::uint64_t index) const {
  return state_->sectors[index].qnums;
}

bool UniTensor::sector_signflip_at(std::uint64_t index) const {
  return state_->sectors[index].signflip;
}

void UniTensor::set_sector_signflip_at(std::uint64_t index, bool value) {
  state_->sectors[index].signflip = value;
}

void UniTensor::set_sector_value_at(std::uint64_t index, double value) {
  state_->sectors[index].value = value;
}

void UniTensor::replace_sector_buffer(std::uint64_t index, std::shared_ptr<void> keep, void* data,
                                      std::uint64_t nbytes) {
  state_->sectors[index].keep = std::move(keep);
  state_->sectors[index].data = data;
  state_->sectors[index].nbytes = nbytes;
}

void UniTensor::share_sector_buffer(std::uint64_t index, void* data, std::uint64_t nbytes) {
  state_->sectors[index].data = data;
  state_->sectors[index].nbytes = nbytes;
  state_->sectors[index].keep.reset();
}

void UniTensor::retain_sectors(std::uint64_t count) {
  if (count < state_->sectors.size()) state_->sectors.resize(static_cast<std::size_t>(count));
}

void UniTensor::group_sectors_by_qnums() {
  std::vector<UniTensorSector> grouped;
  for (const UniTensorSector& sector : state_->sectors) {
    bool merged = false;
    for (UniTensorSector& dst : grouped) {
      if (dst.qnums == sector.qnums) {
        merged = true;
        break;
      }
    }
    if (!merged) grouped.push_back(sector);
  }
  state_->sectors = grouped;
}

void UniTensor::apply_sector_signs() {
  for (UniTensorSector& sector : state_->sectors) {
    if (!sector.signflip) continue;
    auto _arena_alloc = cytnx::conn_presentation_memory::allocate_bytes(sizeof(double), true);
    if (_arena_alloc.code != ssot::ErrorCode::Ok) throw error("Arena allocate failed.");
    auto* dptr = static_cast<double*>(_arena_alloc.lease.data);
    if (sector.data != nullptr) dptr[0] = -static_cast<double*>(sector.data)[0];
    sector.keep = _arena_alloc.keep_alive;
    sector.data = dptr;
    sector.value = dptr[0];
    sector.signflip = false;
  }
  for (UniTensorSector& sector : state_->sectors) sector.signflip = false;
}

void UniTensor::adopt_view(ssot::Dtype dtype, int device, const ssot::RankNLayout& layout,
                           void* data, std::uint64_t nbytes, std::shared_ptr<void> keep) {
  state_ = std::make_shared<State>();
  state_->initialized = true;
  state_->dtype = dtype;
  state_->device = device;
  state_->layout = layout;
  std::vector<std::uint64_t> shape(layout.rank);
  for (std::uint64_t i = 0; i < layout.rank; ++i) shape[i] = layout.dims[i];
  attach_defaults(*state_, shape);
  state_->data = data;
  state_->nbytes = nbytes;
  state_->keep = std::move(keep);
  sync_meta();
}

}  // namespace cytnx
