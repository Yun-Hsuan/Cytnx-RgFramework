#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"

#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <vector>

namespace cytnx {

namespace {

void require_kind(ssot::SymmetryKind kind) {
  switch (kind) {
    case ssot::SymmetryKind::U1:
    case ssot::SymmetryKind::Zn:
    case ssot::SymmetryKind::FermionParity:
    case ssot::SymmetryKind::FermionNumber:
      return;
    case ssot::SymmetryKind::None:
      throw error("unmapped symmetry.");
  }
  throw error("unmapped symmetry.");
}

void validate_zn_qnum(std::int64_t qnum, int n) {
  if (qnum < 0 || qnum >= n) throw error("Zn quantum number is out of range.");
}

void validate_zn_qnums(const std::vector<std::int64_t>& qnums, int n) {
  for (std::int64_t qnum : qnums) validate_zn_qnum(qnum, n);
}

}  // namespace

Symmetry::Symmetry() : kind_(ssot::SymmetryKind::U1), n_(1) {}

Symmetry::Symmetry(ssot::SymmetryKind kind, int n) : kind_(kind), n_(n) {
  if (kind == ssot::SymmetryKind::U1) n_ = 1;
  else if (kind == ssot::SymmetryKind::Zn) {
    if (n <= 1) throw error("ZnSymmetry can only have n > 1");
    n_ = n;
  } else if (kind == ssot::SymmetryKind::FermionParity) n_ = -2;
  else if (kind == ssot::SymmetryKind::FermionNumber) n_ = -1;
}

Symmetry::Symmetry(int stype, int n) : kind_(ssot::SymmetryKind::U1), n_(1) { init(stype, n); }

void Symmetry::init(int stype, int n) {
  if (stype == U) {
    kind_ = ssot::SymmetryKind::U1;
    n_ = 1;
  } else if (stype == Z) {
    if (n <= 1) throw error("ZnSymmetry can only have n > 1");
    kind_ = ssot::SymmetryKind::Zn;
    n_ = n;
  } else if (stype == fPar) {
    kind_ = ssot::SymmetryKind::FermionParity;
    n_ = -2;
  } else if (stype == fNum) {
    kind_ = ssot::SymmetryKind::FermionNumber;
    n_ = -1;
  } else {
    throw error("invalid symmetry type.");
  }
}

Symmetry Symmetry::u1() { return Symmetry(ssot::SymmetryKind::U1); }

Symmetry Symmetry::zn(int n) { return Symmetry(ssot::SymmetryKind::Zn, n); }

Symmetry Symmetry::fermion_parity() { return Symmetry(ssot::SymmetryKind::FermionParity); }

Symmetry Symmetry::fermion_number() { return Symmetry(ssot::SymmetryKind::FermionNumber); }

Symmetry Symmetry::clone() const { return *this; }

ssot::SymmetryKind Symmetry::kind() const { return kind_; }

int Symmetry::n() const { return n_; }

int Symmetry::stype() const {
  require_kind(kind_);
  if (kind_ == ssot::SymmetryKind::U1) return U;
  if (kind_ == ssot::SymmetryKind::Zn) return Z;
  if (kind_ == ssot::SymmetryKind::FermionParity) return fPar;
  if (kind_ == ssot::SymmetryKind::FermionNumber) return fNum;
  throw error("unmapped symmetry.");
}

std::string Symmetry::stype_str() const {
  require_kind(kind_);
  if (kind_ == ssot::SymmetryKind::U1) return "U1";
  if (kind_ == ssot::SymmetryKind::Zn) return "Z" + std::to_string(n_);
  if (kind_ == ssot::SymmetryKind::FermionParity) return "fP";
  if (kind_ == ssot::SymmetryKind::FermionNumber) return "f#";
  throw error("unmapped symmetry.");
}

bool Symmetry::check_qnum(std::int64_t qnum) const {
  require_kind(kind_);
  if (kind_ == ssot::SymmetryKind::U1) return true;
  if (kind_ == ssot::SymmetryKind::Zn) return qnum >= 0 && qnum < n_;
  if (kind_ == ssot::SymmetryKind::FermionParity) return qnum >= 0 && qnum < 2;
  if (kind_ == ssot::SymmetryKind::FermionNumber) return true;
  throw error("unmapped symmetry.");
}

bool Symmetry::check_qnums(const std::vector<std::int64_t>& qnums) const {
  for (std::int64_t qnum : qnums) {
    if (!check_qnum(qnum)) return false;
  }
  return true;
}

std::vector<std::int64_t> Symmetry::combine_rule(const std::vector<std::int64_t>& in_l,
                                                 const std::vector<std::int64_t>& in_r) const {
  std::vector<std::int64_t> out;
  combine_rule_(out, in_l, in_r);
  return out;
}

void Symmetry::combine_rule_(std::vector<std::int64_t>& out, const std::vector<std::int64_t>& in_l,
                             const std::vector<std::int64_t>& in_r) const {
  require_kind(kind_);
  if (kind_ == ssot::SymmetryKind::Zn) {
    validate_zn_qnums(in_l, n_);
    validate_zn_qnums(in_r, n_);
  }
  out.resize(in_l.size() * in_r.size());
  if (in_r.empty()) return;
  for (std::size_t i = 0; i < out.size(); ++i) {
    const std::int64_t left = in_l[i / in_r.size()];
    const std::int64_t right = in_r[i % in_r.size()];
    if (kind_ == ssot::SymmetryKind::U1 || kind_ == ssot::SymmetryKind::FermionNumber) {
      out[i] = left + right;
    } else if (kind_ == ssot::SymmetryKind::Zn) {
      out[i] = (left + right) % n_;
    } else if (kind_ == ssot::SymmetryKind::FermionParity) {
      out[i] = (left + right) % 2;
    } else {
      throw error("unmapped symmetry.");
    }
  }
}

std::int64_t Symmetry::combine_rule(std::int64_t in_l, std::int64_t in_r, bool is_reverse) const {
  std::int64_t out = 0;
  combine_rule_(out, in_l, in_r, is_reverse);
  return out;
}

void Symmetry::combine_rule_(std::int64_t& out, std::int64_t in_l, std::int64_t in_r,
                             bool is_reverse) const {
  require_kind(kind_);
  std::int64_t combined = 0;
  if (kind_ == ssot::SymmetryKind::U1 || kind_ == ssot::SymmetryKind::FermionNumber) {
    combined = in_l + in_r;
  } else if (kind_ == ssot::SymmetryKind::Zn) {
    validate_zn_qnum(in_l, n_);
    validate_zn_qnum(in_r, n_);
    combined = (in_l + in_r) % n_;
  } else if (kind_ == ssot::SymmetryKind::FermionParity) {
    combined = (in_l + in_r) % 2;
  } else {
    throw error("unmapped symmetry.");
  }
  if (is_reverse) reverse_rule_(out, combined);
  else out = combined;
}

void Symmetry::reverse_rule_(std::int64_t& out, std::int64_t in) const {
  require_kind(kind_);
  if (kind_ == ssot::SymmetryKind::U1 || kind_ == ssot::SymmetryKind::FermionNumber) {
    out = in * -1;
  } else if (kind_ == ssot::SymmetryKind::Zn) {
    validate_zn_qnum(in, n_);
    out = (n_ - in) % n_;
  } else if (kind_ == ssot::SymmetryKind::FermionParity) {
    out = -in + 2;
  } else {
    throw error("unmapped symmetry.");
  }
}

std::int64_t Symmetry::reverse_rule(std::int64_t in) const {
  std::int64_t out = 0;
  reverse_rule_(out, in);
  return out;
}

fermionParity Symmetry::get_fermion_parity(std::int64_t in_qnum) const {
  require_kind(kind_);
  if (kind_ == ssot::SymmetryKind::U1 || kind_ == ssot::SymmetryKind::Zn) return EVEN;
  if (kind_ == ssot::SymmetryKind::FermionParity) {
    if (in_qnum == 0) return EVEN;
    if (in_qnum == 1) return ODD;
    throw error("invalid quantum number for fermionic parity symmetry.");
  }
  if (kind_ == ssot::SymmetryKind::FermionNumber) return (in_qnum % 2 == 0) ? EVEN : ODD;
  throw error("unmapped symmetry.");
}

bool Symmetry::is_fermionic() const {
  require_kind(kind_);
  if (kind_ == ssot::SymmetryKind::U1 || kind_ == ssot::SymmetryKind::Zn) return false;
  if (kind_ == ssot::SymmetryKind::FermionParity || kind_ == ssot::SymmetryKind::FermionNumber) {
    return true;
  }
  throw error("unmapped symmetry.");
}

void Symmetry::save(const std::string&) const {
  throw error("save stays a named gap until @P_persistence exists.");
}

void Symmetry::save(const char* fname) const { save(std::string(fname)); }

Symmetry Symmetry::load(const std::string&) {
  throw error("load stays a named gap until @P_persistence exists.");
}

Symmetry Symmetry::load(const char* fname) { return load(std::string(fname)); }

void Symmetry::print_info() const {
  require_kind(kind_);
  std::cout << "--------------------\n";
  std::cout << "[Symmetry]" << std::endl;
  if (kind_ == ssot::SymmetryKind::U1) {
    std::cout << "type : Abelian, U1" << std::endl;
    std::cout << "combine rule : Q1 + Q2" << std::endl;
    std::cout << "reverse rule : Q*(-1) " << std::endl;
  } else if (kind_ == ssot::SymmetryKind::Zn) {
    std::cout << "type : Abelian, Z(" << n_ << ")" << std::endl;
    std::cout << "combine rule : (Q1 + Q2)%" << n_ << std::endl;
    std::cout << "reverse rule : Q*(-1) " << std::endl;
  } else if (kind_ == ssot::SymmetryKind::FermionParity) {
    std::cout << "type : fermionic, FermionParity" << std::endl;
    std::cout << "combine rule : (Q1 + Q2)%2" << std::endl;
    std::cout << "reverse rule : Q*(-1) " << std::endl;
  } else if (kind_ == ssot::SymmetryKind::FermionNumber) {
    std::cout << "type : fermionic, FermionNumber" << std::endl;
    std::cout << "combine rule : Q1 + Q2" << std::endl;
    std::cout << "reverse rule : Q*(-1) " << std::endl;
  } else {
    throw error("unmapped symmetry.");
  }
  std::cout << "--------------------\n";
}

bool Symmetry::operator==(const Symmetry& rhs) const { return kind_ == rhs.kind_ && n_ == rhs.n_; }

bool Symmetry::operator!=(const Symmetry& rhs) const { return !this->operator==(rhs); }

}  // namespace cytnx
