#include "impl/presentation/facade_public_surface/facade_unitensor_fermion/facade_unitensor_fermion.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"
#include <vector>

namespace cytnx {

namespace {

bool odd_parity(const UniTensor& owner, std::uint64_t sector, std::uint64_t index) {
  const std::vector<std::int64_t>& qnums = owner.sector_qnums_at(sector);
  if (index >= qnums.size()) {
    std::int64_t sum = 0;
    for (std::int64_t q : qnums) sum += q;
    return (sum % 2) != 0;
  }
  return (qnums[index] % 2) != 0;
}

}  // namespace

UniTensor& UniTensor::permute_nosignflip_(const std::vector<std::uint64_t>& axes) {
  return permute_(axes);
}

UniTensor UniTensor::permute_nosignflip(const std::vector<std::uint64_t>& axes) const {
  return permute(axes);
}

UniTensor& UniTensor::twist_(std::uint64_t index) {
  require_init();
  ensure_unique_layout();
  if (uten_type() != 3) return *this;
  if (index >= rank()) throw error("twist index is out of range.");
  for (std::uint64_t i = 0; i < sector_count(); ++i) {
    if (odd_parity(*this, i, index)) set_sector_signflip_at(i, !sector_signflip_at(i));
  }
  return *this;
}

UniTensor UniTensor::twist(std::uint64_t index) const {
  UniTensor out = clone();
  out.twist_(index);
  return out;
}

UniTensor& UniTensor::fermion_twists_() {
  require_init();
  if (uten_type() != 3) return *this;
  for (std::uint64_t i = rowrank(); i < bonds_view().size(); ++i) {
    if (bonds_view()[i].dir() == ssot::BondDir::Bra) continue;
    twist_(i);
  }
  if (rowrank() == 0) {
    for (std::uint64_t i = 0; i < bonds_view().size(); ++i) {
      if (bonds_view()[i].dir() == ssot::BondDir::Bra) continue;
      // rowrank 0 means every bond is on the right side.
    }
  }
  return *this;
}

UniTensor UniTensor::fermion_twists() const {
  UniTensor out = clone();
  out.fermion_twists_();
  return out;
}

UniTensor UniTensor::apply() const {
  require_init();
  if (uten_type() != 3) return *this;
  UniTensor out = state_clone();
  out.apply_sector_signs();
  return out;
}

UniTensor& UniTensor::apply_() {
  require_init();
  if (uten_type() != 3) return *this;
  ensure_unique_layout();
  apply_sector_signs();
  return *this;
}

}  // namespace cytnx
