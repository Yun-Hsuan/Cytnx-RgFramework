#include "impl/presentation/facade_public_surface/facade_unitensor_block/facade_unitensor_block.hpp"
#include "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include <cstring>
#include <vector>

namespace cytnx {

namespace {

UniTensor sector_copy(const UniTensor& owner, std::uint64_t index, bool share) {
  const ssot::RankNLayout& layout = owner.sector_layout(index);
  UniTensor out;
  std::vector<std::uint64_t> shape(layout.rank);
  for (std::uint64_t i = 0; i < layout.rank; ++i) shape[i] = layout.dims[i];
  out.init(shape, owner.dtype(), owner.device(), true);
  if (share) {
    out.adopt_view(owner.dtype(), owner.device(), layout,
                   const_cast<void*>(owner.sector_data_view(index)), owner.sector_nbytes_at(index),
                   owner.sector_keep_at(index));
    return out;
  }
  if (owner.sector_nbytes_at(index) > 0 && owner.sector_data_view(index) != nullptr &&
      out.storage() != nullptr) {
    std::memcpy(out.storage(), owner.sector_data_view(index),
                static_cast<std::size_t>(owner.sector_nbytes_at(index)));
  }
  return out;
}

}  // namespace

UniTensor UniTensor::get_block() const { return clone(); }

UniTensor UniTensor::get_block(std::uint64_t index) const {
  require_init();
  if (uten_type() == 0) {
    if (index != 0) throw error("dense get_block index must be 0.");
    return clone();
  }
  if (index >= sector_count()) throw error("block index is out of range.");
  return sector_copy(*this, index, false);
}

UniTensor UniTensor::get_block(const std::vector<std::int64_t>& qidx, bool force) const {
  require_init();
  if (uten_type() == 0) throw error("dense get_block by quantum index faults.");
  for (std::uint64_t i = 0; i < sector_count(); ++i) {
    if (sector_qnums_at(i) == qidx) return sector_copy(*this, i, false);
  }
  if (force) {
    UniTensor empty;
    empty.init({}, dtype(), device(), true);
    return empty;
  }
  throw error("quantum index is absent.");
}

UniTensor UniTensor::get_block_() const { return *this; }

UniTensor UniTensor::get_block_(std::uint64_t index) const {
  require_init();
  if (uten_type() == 0) {
    if (index != 0) throw error("dense get_block_ index must be 0.");
    return *this;
  }
  if (index >= sector_count()) throw error("block index is out of range.");
  return sector_copy(*this, index, true);
}

std::vector<UniTensor> UniTensor::get_blocks() const {
  require_init();
  if (uten_type() == 0) throw error("dense get_blocks faults; use get_block.");
  std::vector<UniTensor> out;
  for (std::uint64_t i = 0; i < sector_count(); ++i) out.push_back(get_block(i));
  return out;
}

std::vector<UniTensor> UniTensor::get_blocks_() const {
  require_init();
  if (uten_type() == 0) throw error("dense get_blocks_ faults; use get_block_.");
  std::vector<UniTensor> out;
  for (std::uint64_t i = 0; i < sector_count(); ++i) out.push_back(get_block_(i));
  return out;
}

void UniTensor::put_block(const UniTensor& block) {
  if (uten_type() != 0 && sector_count() != 0) {
    put_block(block, 0);
    return;
  }
  if (is_diag()) {
    const ssot::RankNLayout& stored = layout();
    const std::vector<std::uint64_t> incoming = block.shape();
    bool match = incoming.size() == stored.rank;
    if (match) {
      for (std::uint64_t i = 0; i < stored.rank; ++i) {
        if (incoming[i] != stored.dims[i]) match = false;
      }
    }
    if (!match) throw error("put_block shape does not match.");
  } else if (!equiv_shape(block)) {
    throw error("put_block shape does not match.");
  }
  if (dtype() != block.dtype()) throw error("put_block dtype does not match.");
  UniTensor copied = block.clone();
  if (nbytes() != copied.nbytes()) throw error("put_block byte count does not match.");
  if (nbytes() > 0) std::memcpy(storage(), copied.storage(), static_cast<std::size_t>(nbytes()));
}

void UniTensor::put_block(const UniTensor& block, std::uint64_t index) {
  require_init();
  if (uten_type() == 0) {
    put_block(block);
    return;
  }
  if (index >= sector_count()) throw error("block index is out of range.");
  UniTensor copied = block.clone();
  const std::uint64_t n =
      sector_nbytes_at(index) < copied.nbytes() ? sector_nbytes_at(index) : copied.nbytes();
  if (n > 0 && sector_data_mut(index) != nullptr && copied.storage() != nullptr) {
    std::memcpy(sector_data_mut(index), copied.storage(), static_cast<std::size_t>(n));
  }
  if (dtype() == ssot::Dtype::Float64 && sector_data_mut(index) != nullptr) {
    set_sector_value_at(index, static_cast<double*>(sector_data_mut(index))[0]);
  }
}

void UniTensor::put_block_(UniTensor& block, std::uint64_t index) {
  require_init();
  if (uten_type() == 0) {
    set_buffer({}, block.storage(), block.nbytes());
    return;
  }
  if (index >= sector_count()) throw error("block index is out of range.");
  share_sector_buffer(index, block.storage(), block.nbytes());
}

std::vector<std::vector<std::int64_t>> UniTensor::get_blocks_qnums() const {
  require_init();
  if (uten_type() == 0) throw error("dense get_blocks_qnums faults.");
  std::vector<std::vector<std::int64_t>> out;
  for (std::uint64_t i = 0; i < sector_count(); ++i) out.push_back(sector_qnums_at(i));
  return out;
}

std::vector<Bond> UniTensor::get_total_qnums() const {
  require_init();
  if (uten_type() == 0) throw error("dense get_total_qnums faults.");
  return bonds_view();
}

std::vector<std::int64_t> UniTensor::get_qindices(std::uint64_t index) const {
  require_init();
  if (uten_type() == 0) throw error("dense get_qindices faults.");
  if (index >= sector_count()) throw error("block index is out of range.");
  return sector_qnums_at(index);
}

std::vector<std::vector<std::uint64_t>> UniTensor::get_itoi() const {
  require_init();
  if (uten_type() == 0) throw error("dense get_itoi faults.");
  std::vector<std::vector<std::uint64_t>> out;
  for (std::uint64_t i = 0; i < sector_count(); ++i) out.push_back({i});
  return out;
}

bool UniTensor::elem_exists(const std::vector<std::uint64_t>& locator) const {
  require_init();
  if (uten_type() == 0) throw error("dense elem_exists faults.");
  if (locator.size() < 2) return false;
  if (is_diag()) return locator[0] == locator[1];
  return true;
}

}  // namespace cytnx
