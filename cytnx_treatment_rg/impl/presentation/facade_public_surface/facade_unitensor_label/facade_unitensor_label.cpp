#include "impl/presentation/facade_public_surface/facade_unitensor_label/facade_unitensor_label.hpp"
#include <cstring>
#include <string>
#include <vector>

namespace cytnx {

namespace {

void check_label(const std::string& label) {
  if (label.size() > 15) throw error("label exceeds the named 15-character cap.");
}

void reject_duplicates(const std::vector<std::string>& labels) {
  for (std::size_t i = 0; i < labels.size(); ++i) {
    for (std::size_t j = i + 1; j < labels.size(); ++j) {
      if (labels[i] == labels[j]) throw error("duplicate label.");
    }
  }
}

}  // namespace

std::vector<std::string> UniTensor::labels() const {
  require_init();
  return labels_view();
}

void UniTensor::set_labels(const std::vector<std::string>& labels) { relabel_(labels); }

UniTensor& UniTensor::set_label_(std::int64_t index, const std::string& label) {
  return relabel_(index, label);
}

UniTensor& UniTensor::set_label_(const std::string& old_label, const std::string& label) {
  const std::int64_t index = get_index(old_label);
  if (index < 0) throw error("label is absent.");
  return relabel_(index, label);
}

UniTensor& UniTensor::set_label(std::int64_t index, const std::string& label) {
  return set_label_(index, label);
}

UniTensor& UniTensor::relabel_(const std::vector<std::string>& labels) {
  require_init();
  ensure_unique_layout();
  if (labels.size() != rank()) throw error("label count must match rank.");
  reject_duplicates(labels);
  for (const std::string& label : labels) check_label(label);
  labels_mut() = labels;
  sync_meta();
  return *this;
}

UniTensor& UniTensor::relabel_(std::int64_t index, const std::string& label) {
  require_init();
  ensure_unique_layout();
  check_label(label);
  std::int64_t idx = index;
  if (idx < 0) idx += static_cast<std::int64_t>(rank());
  if (idx < 0 || static_cast<std::uint64_t>(idx) >= rank()) throw error("label index is out of range.");
  for (std::uint64_t i = 0; i < labels_view().size(); ++i) {
    if (static_cast<std::int64_t>(i) != idx && labels_view()[i] == label) {
      throw error("duplicate label.");
    }
  }
  labels_mut()[static_cast<std::size_t>(idx)] = label;
  sync_meta();
  return *this;
}

UniTensor& UniTensor::relabels_(const std::vector<std::string>& labels) { return relabel_(labels); }

UniTensor UniTensor::relabel(const std::vector<std::string>& labels) const {
  require_init();
  UniTensor out = state_clone();
  out.relabel_(labels);
  return out;
}

UniTensor UniTensor::relabels(const std::vector<std::string>& labels) const { return relabel(labels); }

UniTensor& UniTensor::set_name_(const std::string& name) {
  require_init();
  ensure_unique_layout();
  set_name_text(name);
  return *this;
}

std::uint64_t UniTensor::rowrank() const {
  require_init();
  return rowrank_value();
}

UniTensor& UniTensor::set_rowrank_(std::uint64_t rowrank) {
  require_init();
  ensure_unique_layout();
  if (rowrank > rank()) throw error("rowrank exceeds rank.");
  if (is_diag() && rowrank != 1) throw error("diagonal set_rowrank_ requires 1.");
  assign_rowrank(rowrank);
  sync_meta();
  return *this;
}

UniTensor UniTensor::set_rowrank(std::uint64_t rowrank) const {
  require_init();
  UniTensor out = state_clone();
  out.set_rowrank_(rowrank);
  return out;
}

UniTensor& UniTensor::tag_() {
  require_init();
  ensure_unique_layout();
  if (uten_type() == 2) return *this;
  if (is_tag()) return *this;
  for (std::uint64_t i = 0; i < bonds_view().size(); ++i) {
    const ssot::BondDir dir = i < rowrank() ? ssot::BondDir::Ket : ssot::BondDir::Bra;
    Bond current = bonds_view()[i];
    bonds_mut()[i] = Bond(current.dim(), dir, current.syms(), current.qnums(),
                          current.get_degeneracies());
  }
  bool braket = rowrank() <= bonds_view().size();
  for (std::uint64_t i = 0; i < bonds_view().size(); ++i) {
    if (i < rowrank() && bonds_view()[i].dir() != ssot::BondDir::Ket) braket = false;
    if (i >= rowrank() && bonds_view()[i].dir() != ssot::BondDir::Bra) braket = false;
  }
  assign_tag_flags(true, braket);
  sync_meta();
  return *this;
}

void UniTensor::init_by_bonds(const std::vector<std::uint64_t>& bond_dims, ssot::Dtype dtype) {
  init(bond_dims, dtype, k_device_cpu, true);
  assign_rowrank(bond_dims.size());
  sync_meta();
}

}  // namespace cytnx
