#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"

#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <vector>

namespace cytnx {

Bond::Bond() : dim_(0), dir_(ssot::BondDir::Regular) {}

Bond::Bond(std::uint64_t dim, ssot::BondDir dir) : dim_(0), dir_(ssot::BondDir::Regular) {
  init(dim, dir);
}

Bond::Bond(std::uint64_t dim, ssot::BondDir dir, const std::vector<Symmetry>& syms,
           const std::vector<std::vector<std::int64_t>>& qnums,
           const std::vector<std::uint64_t>& degs)
    : dim_(dim), dir_(dir), syms_(syms), qnums_(qnums), degs_(degs) {}

Bond::Bond(ssot::BondDir dir, const std::vector<std::vector<std::int64_t>>& qnums,
           const std::vector<std::uint64_t>& degs, const std::vector<Symmetry>& syms)
    : dim_(0), dir_(ssot::BondDir::Regular) {
  init(dir, qnums, degs, syms);
}

Bond::Bond(ssot::BondDir dir, std::initializer_list<std::vector<std::int64_t>> qnums,
           const std::vector<std::uint64_t>& degs, const std::vector<Symmetry>& syms)
    : dim_(0), dir_(ssot::BondDir::Regular) {
  init(dir, std::vector<std::vector<std::int64_t>>(qnums), degs, syms);
}

Bond::Bond(ssot::BondDir dir,
           const std::vector<std::pair<std::vector<std::int64_t>, std::uint64_t>>& qnums_dims,
           const std::vector<Symmetry>& syms)
    : dim_(0), dir_(ssot::BondDir::Regular) {
  init(dir, qnums_dims, syms);
}

Bond& Bond::operator=(const Bond& rhs) {
  if (this == &rhs) return *this;
  dim_ = rhs.dim_;
  dir_ = rhs.dir_;
  syms_ = rhs.syms_;
  qnums_ = rhs.qnums_;
  degs_ = rhs.degs_;
  return *this;
}

void Bond::init(std::uint64_t dim, ssot::BondDir dir) {
  dir_ = dir;
  dim_ = dim;
}

void Bond::init(ssot::BondDir dir, const std::vector<std::vector<std::int64_t>>& qnums,
                const std::vector<std::uint64_t>& degs, const std::vector<Symmetry>& syms) {
  if (degs.size() != qnums.size()) throw error("degs list must have same size as qnum list");
  if (degs.empty()) throw error("degs and qnums lists cannot be empty");
  dim_ = 0;
  for (std::uint64_t deg : degs) dim_ += deg;
  const std::size_t n_syms = qnums[0].size();
  for (std::size_t i = 0; i < qnums.size(); ++i) {
    if (qnums[i].size() != n_syms) throw error("invalid syms number on qnum");
  }
  if (syms.empty()) {
    syms_.assign(n_syms, Symmetry::u1());
  } else {
    if (syms.size() != n_syms) throw error("the number of symmetry should match the qnum columns");
    syms_ = syms;
  }
  qnums_ = qnums;
  degs_ = degs;
  dir_ = dir;
  if (dir == ssot::BondDir::Regular) {
    throw error("bond with qnums can only have type Ket or Bra");
  }
  for (std::size_t d = 0; d < qnums_.size(); ++d) {
    for (std::size_t i = 0; i < n_syms; ++i) {
      if (!syms_[i].check_qnum(qnums_[d][i])) throw error("invalid qnums");
    }
  }
}

void Bond::init(ssot::BondDir dir,
                const std::vector<std::pair<std::vector<std::int64_t>, std::uint64_t>>& qnums_dims,
                const std::vector<Symmetry>& syms) {
  std::vector<std::vector<std::int64_t>> qnums(qnums_dims.size());
  std::vector<std::uint64_t> degs(qnums_dims.size());
  for (std::size_t i = 0; i < qnums_dims.size(); ++i) {
    qnums[i] = qnums_dims[i].first;
    degs[i] = qnums_dims[i].second;
  }
  init(dir, qnums, degs, syms);
}

ssot::BondDir Bond::type() const { return dir_; }

ssot::BondDir Bond::dir() const { return dir_; }

const std::vector<std::vector<std::int64_t>>& Bond::qnums() const { return qnums_; }

std::vector<std::vector<std::int64_t>> Bond::qnums_clone() const { return qnums_; }

std::uint64_t Bond::dim() const { return dim_; }

std::uint32_t Bond::n_sym() const { return static_cast<std::uint32_t>(syms_.size()); }

const std::vector<Symmetry>& Bond::syms() const { return syms_; }

std::vector<Symmetry> Bond::syms_clone() const { return syms_; }

bool Bond::has_qnums() const { return !qnums_.empty(); }

void Bond::set_type(ssot::BondDir new_type) {
  if (dir_ != ssot::BondDir::Regular) {
    if (new_type == ssot::BondDir::Regular && !qnums_.empty()) {
      throw error("Cannot change type to Regular for a symmetry bond.");
    }
  }
  dir_ = new_type;
}

void Bond::clear_type() {
  if (dir_ != ssot::BondDir::Regular && !qnums_.empty()) {
    throw error("Cannot clear type for a symmetry bond.");
  }
  dir_ = ssot::BondDir::Regular;
}

Bond Bond::retype(ssot::BondDir new_type) const {
  Bond out = clone();
  out.set_type(new_type);
  return out;
}

Bond Bond::redirect() const {
  Bond out = clone();
  if (out.dir_ == ssot::BondDir::Ket) out.dir_ = ssot::BondDir::Bra;
  else if (out.dir_ == ssot::BondDir::Bra) out.dir_ = ssot::BondDir::Ket;
  return out;
}

Bond Bond::clone() const { return Bond(*this); }

void Bond::combine_bond_(const Bond& bd_in, bool is_grp) {
  const Bond rhs = bd_in.clone();
  if (dir_ != rhs.dir_) throw error("Cannot combine two Bonds with different types.");
  if (syms_.size() != rhs.syms_.size()) {
    throw error("Cannot combine two Bonds with different symmetry.");
  }
  dim_ *= rhs.dim_;
  if (syms_.empty()) return;
  if (syms_ != rhs.syms_) throw error("Cannot combine two Bonds with different symmetry.");
  if ((degs_.size() != 0) != (rhs.degs_.size() != 0)) {
    throw error("Cannot combine two symmetry bond with different format!");
  }
  if (!degs_.empty()) {
    const std::uint64_t count = qnums_.size() * rhs.qnums_.size();
    std::vector<std::uint64_t> new_degs(count, 0);
    if (is_grp) {
      std::map<std::vector<std::int64_t>, std::vector<int>> pool;
      std::vector<std::int64_t> tmp(syms_.size());
      for (std::uint64_t d = 0; d < count; ++d) {
        for (std::uint32_t i = 0; i < n_sym(); ++i) {
          const std::size_t left = static_cast<std::size_t>(d / rhs.qnums_.size());
          const std::size_t right = static_cast<std::size_t>(d % rhs.qnums_.size());
          if (rhs.dir_ != dir_) {
            syms_[i].combine_rule_(tmp[i], qnums_[left][i], syms_[i].reverse_rule(rhs.qnums_[right][i]));
          } else {
            syms_[i].combine_rule_(tmp[i], qnums_[left][i], rhs.qnums_[right][i]);
          }
        }
        pool[tmp].push_back(static_cast<int>(d));
        new_degs[d] = degs_[static_cast<std::size_t>(d / rhs.qnums_.size())] *
                      rhs.degs_[static_cast<std::size_t>(d % rhs.qnums_.size())];
      }
      qnums_.resize(pool.size());
      degs_.resize(pool.size());
      std::size_t cnt = 0;
      for (const auto& elem : pool) {
        qnums_[cnt] = elem.first;
        std::uint64_t sum = 0;
        for (int idx : elem.second) sum += new_degs[static_cast<std::size_t>(idx)];
        degs_[cnt] = sum;
        ++cnt;
      }
    } else {
      std::vector<std::vector<std::int64_t>> new_qnums(count, std::vector<std::int64_t>(n_sym()));
      for (std::size_t d = 0; d < new_qnums.size(); ++d) {
        for (std::uint32_t i = 0; i < n_sym(); ++i) {
          const std::size_t left = d / rhs.qnums_.size();
          const std::size_t right = d % rhs.qnums_.size();
          if (rhs.dir_ != dir_) {
            syms_[i].combine_rule_(new_qnums[d][i], qnums_[left][i],
                                   syms_[i].reverse_rule(rhs.qnums_[right][i]));
          } else {
            syms_[i].combine_rule_(new_qnums[d][i], qnums_[left][i], rhs.qnums_[right][i]);
          }
        }
        new_degs[d] = degs_[d / rhs.qnums_.size()] * rhs.degs_[d % rhs.qnums_.size()];
      }
      degs_ = new_degs;
      qnums_ = new_qnums;
    }
  } else {
    std::vector<std::vector<std::int64_t>> new_qnums(dim_, std::vector<std::int64_t>(n_sym()));
    for (std::uint64_t d = 0; d < dim_; ++d) {
      for (std::uint32_t i = 0; i < n_sym(); ++i) {
        const std::size_t left = static_cast<std::size_t>(d / rhs.dim_);
        const std::size_t right = static_cast<std::size_t>(d % rhs.dim_);
        if (rhs.dir_ != dir_) {
          syms_[i].combine_rule_(new_qnums[d][i], qnums_[left][i],
                                 syms_[i].reverse_rule(rhs.qnums_[right][i]));
        } else {
          syms_[i].combine_rule_(new_qnums[d][i], qnums_[left][i], rhs.qnums_[right][i]);
        }
      }
    }
    qnums_ = new_qnums;
  }
}

Bond Bond::combine_bond(const Bond& bd_in, bool is_grp) const {
  Bond out = clone();
  out.combine_bond_(bd_in, is_grp);
  return out;
}

Bond Bond::combine_bond(const std::vector<Bond>& bds, bool is_grp) const {
  Bond out = clone();
  for (const Bond& bd : bds) out.combine_bond_(bd, is_grp);
  return out;
}

Bond Bond::combine_bonds(const std::vector<Bond>& bds, bool is_grp) const {
  return combine_bond(bds, is_grp);
}

std::vector<std::vector<std::int64_t>> Bond::get_unique_qnums(
    std::vector<std::uint64_t>& counts) {
  if (qnums_.empty()) throw error("Cannot call get_unique_qnums on a non-symmetry bond.");
  std::vector<std::vector<std::int64_t>> tmp = qnums_;
  if (!degs_.empty()) {
    counts = degs_;
  } else {
    std::sort(tmp.begin(), tmp.end(),
              [](const std::vector<std::int64_t>& a, const std::vector<std::int64_t>& b) {
                return a > b;
              });
    tmp.erase(std::unique(tmp.begin(), tmp.end()), tmp.end());
    counts.resize(tmp.size());
    for (std::size_t i = 0; i < tmp.size(); ++i) {
      counts[i] = static_cast<std::uint64_t>(std::count(qnums_.begin(), qnums_.end(), tmp[i]));
    }
  }
  return tmp;
}

std::vector<std::vector<std::int64_t>> Bond::get_unique_qnums() {
  std::vector<std::uint64_t> tmp;
  if (qnums_.empty()) throw error("Cannot call get_unique_qnums on a non-symmetry bond.");
  std::vector<std::vector<std::int64_t>> out = qnums_;
  if (degs_.empty()) {
    std::sort(out.begin(), out.end(),
              [](const std::vector<std::int64_t>& a, const std::vector<std::int64_t>& b) {
                return a > b;
              });
    out.erase(std::unique(out.begin(), out.end()), out.end());
  }
  (void)tmp;
  return out;
}

std::uint64_t Bond::get_degeneracy(const std::vector<std::int64_t>& qnum) const {
  std::vector<std::uint64_t> tmp;
  if (qnums_.empty()) return 0;
  if (qnum.size() != n_sym()) throw error("the qnum specify does not match the number of symmetries.");
  if (!degs_.empty()) {
    auto it = std::find(qnums_.begin(), qnums_.end(), qnum);
    if (it == qnums_.end()) return 0;
    return degs_[static_cast<std::size_t>(it - qnums_.begin())];
  }
  return static_cast<std::uint64_t>(std::count(qnums_.begin(), qnums_.end(), qnum));
}

std::uint64_t Bond::get_degeneracy(const std::vector<std::int64_t>& qnum,
                                  std::vector<std::uint64_t>& indices) const {
  indices.clear();
  if (qnums_.empty()) return 0;
  if (qnum.size() != n_sym()) throw error("the qnum specify does not match the number of symmetries.");
  if (!degs_.empty()) {
    auto it = std::find(qnums_.begin(), qnums_.end(), qnum);
    if (it == qnums_.end()) return 0;
    const std::uint64_t loc = static_cast<std::uint64_t>(it - qnums_.begin());
    indices = {loc};
    return degs_[static_cast<std::size_t>(loc)];
  }
  std::uint64_t cnt = 0;
  for (std::size_t i = 0; i < qnums_.size(); ++i) {
    if (qnums_[i] == qnum) {
      ++cnt;
      indices.push_back(i);
    }
  }
  return cnt;
}

const std::vector<std::uint64_t>& Bond::get_degeneracies() const { return degs_; }

fermionParity Bond::get_fermion_parity(const std::vector<std::int64_t>& qnum) {
  if (qnums_.empty()) return EVEN;
  if (qnum.size() != n_sym()) {
    throw error("the qnum specify does not match the number of symmetries.");
  }
  fermionParity out = EVEN;
  for (std::size_t i = 0; i < qnum.size(); ++i) {
    out = static_cast<fermionParity>(out != syms_[i].get_fermion_parity(qnum[i]));
  }
  return out;
}

Bond Bond::group_duplicates(std::vector<std::uint64_t>& mapper) const {
  Bond out = clone();
  if (out.degs_.empty()) {
    throw error("group_duplicates only work for new Bond format and with symmetry!");
  }
  if (out.qnums_.empty()) {
    throw error("group_duplicates only work for new Bond format and with symmetry!");
  }
  std::vector<std::uint64_t> order(out.qnums_.size());
  std::iota(order.begin(), order.end(), 0);
  std::sort(order.begin(), order.end(), [&](std::uint64_t i, std::uint64_t j) {
    return out.qnums_[i] < out.qnums_[j];
  });
  const auto old_qnums = out.qnums_;
  for (std::size_t i = 0; i < order.size(); ++i) out.qnums_[i] = old_qnums[order[i]];
  std::vector<std::uint64_t> tmp_degs(out.degs_.size());
  for (std::size_t i = 0; i < order.size(); ++i) tmp_degs[i] = out.degs_[order[i]];
  std::uint64_t cnt = 0;
  std::size_t loc = 0;
  std::vector<std::uint64_t> return_order(out.qnums_.size());
  std::vector<std::uint64_t> idx_erase;
  return_order[order[0]] = cnt;
  const std::vector<std::int64_t>* last = &out.qnums_[0];
  for (std::size_t q = 1; q < out.qnums_.size(); ++q) {
    if (out.qnums_[q] != *last) {
      last = &out.qnums_[q];
      ++cnt;
      loc = q;
    } else {
      idx_erase.push_back(q);
      tmp_degs[loc] += tmp_degs[q];
    }
    return_order[order[q]] = cnt;
  }
  out.degs_ = tmp_degs;
  std::vector<std::uint64_t> idxs = idx_erase;
  std::sort(idxs.begin(), idxs.end(), std::greater<std::uint64_t>());
  for (std::uint64_t idx : idxs) {
    out.qnums_.erase(out.qnums_.begin() + static_cast<std::ptrdiff_t>(idx));
    out.degs_.erase(out.degs_.begin() + static_cast<std::ptrdiff_t>(idx));
  }
  mapper = return_order;
  return out;
}

bool Bond::has_duplicate_qnums() const {
  if (degs_.empty()) return false;
  auto tmp = qnums_;
  std::sort(tmp.begin(), tmp.end());
  return std::adjacent_find(tmp.begin(), tmp.end()) != tmp.end();
}

std::vector<std::vector<std::int64_t>> Bond::calc_reverse_qnums() {
  std::vector<std::vector<std::int64_t>> out(qnums_.size(), std::vector<std::int64_t>(syms_.size()));
  for (std::size_t i = 0; i < out.size(); ++i) {
    for (std::size_t j = 0; j < out[i].size(); ++j) {
      syms_[j].reverse_rule_(out[i][j], qnums_[i][j]);
    }
  }
  return out;
}

void Bond::save(const std::string&) const {
  throw error("save stays a named gap until @P_persistence exists.");
}

void Bond::save(const char* fname) const { save(std::string(fname)); }

Bond Bond::load(const std::string&) {
  throw error("load stays a named gap until @P_persistence exists.");
}

Bond Bond::load(const char* fname) { return load(std::string(fname)); }

bool Bond::operator==(const Bond& rhs) const {
  if (dim_ != rhs.dim_) return false;
  if (dir_ != rhs.dir_) return false;
  if (n_sym() != rhs.n_sym()) return false;
  if (degs_.size() != rhs.degs_.size()) return false;
  if (n_sym() != 0 && syms_ != rhs.syms_) return false;
  if (!degs_.empty()) {
    if (degs_ != rhs.degs_) return false;
    if (qnums_ != rhs.qnums_) return false;
  }
  return true;
}

bool Bond::operator!=(const Bond& rhs) const { return !this->operator==(rhs); }

Bond Bond::operator*(const Bond& rhs) const { return combine_bond(rhs); }

}  // namespace cytnx
