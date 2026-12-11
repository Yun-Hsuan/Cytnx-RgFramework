#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_state.hpp"
#include <cstring>
#include <string>
#include <vector>

namespace cytnx {

const ssot::RankNLayout& UniTensor::layout() const {
  require_init();
  return state_->layout;
}

const ssot::TensorMeta& UniTensor::meta() const {
  require_init();
  return state_->meta;
}

std::uint64_t UniTensor::nbytes() const {
  require_init();
  return state_->nbytes;
}

std::uint64_t UniTensor::storage_index(const std::vector<std::uint64_t>& locator) const {
  require_init();
  if (state_->is_diag && locator.size() == 2) return locator[0];
  const ssot::RankNLayout& layout = state_->layout;
  if (locator.size() != layout.rank) throw error("locator rank mismatch.");
  std::uint64_t real_rank = 0;
  std::uint64_t mtplyr = 1;
  for (std::int64_t i = static_cast<std::int64_t>(layout.rank) - 1; i >= 0; --i) {
    const std::uint64_t mem = layout.invmapper[static_cast<std::uint64_t>(i)];
    if (locator[mem] >= layout.dims[mem]) throw error("locator is out of range.");
    real_rank += mtplyr * locator[mem];
    mtplyr *= layout.dims[mem];
  }
  return real_rank;
}

std::vector<std::uint64_t> UniTensor::reorder_by_labels(
    const std::vector<std::string>& order, const std::vector<std::uint64_t>& locator) const {
  require_init();
  if (order.size() != locator.size()) throw error("label locator size mismatch.");
  std::vector<std::uint64_t> out(rank(), 0);
  for (std::size_t i = 0; i < order.size(); ++i) {
    const std::int64_t idx = get_index(order[i]);
    if (idx < 0) throw error("label is absent.");
    out[static_cast<std::size_t>(idx)] = locator[i];
  }
  return out;
}

}  // namespace cytnx
