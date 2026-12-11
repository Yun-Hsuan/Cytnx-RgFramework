#pragma once
#include <cstdint>
#include <initializer_list>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"

namespace cytnx {

class error : public std::logic_error {
 public:
  using std::logic_error::logic_error;
};

enum SymmetryType : int { Void = -99, U = -1, Z = 0, fPar = -2, fNum = -3 };

enum fermionParity : bool { EVEN = false, ODD = true };

class Symmetry {
 public:
  Symmetry();
  explicit Symmetry(ssot::SymmetryKind kind, int n = 0);
  Symmetry(int stype, int n);
  void init(int stype = U, int n = 0);
  static Symmetry u1();
  static Symmetry zn(int n);
  static Symmetry fermion_parity();
  static Symmetry fermion_number();
  Symmetry clone() const;
  ssot::SymmetryKind kind() const;
  int n() const;
  int stype() const;
  std::string stype_str() const;
  bool check_qnum(std::int64_t qnum) const;
  bool check_qnums(const std::vector<std::int64_t>& qnums) const;
  std::vector<std::int64_t> combine_rule(const std::vector<std::int64_t>& in_l,
                                         const std::vector<std::int64_t>& in_r) const;
  void combine_rule_(std::vector<std::int64_t>& out, const std::vector<std::int64_t>& in_l,
                     const std::vector<std::int64_t>& in_r) const;
  std::int64_t combine_rule(std::int64_t in_l, std::int64_t in_r, bool is_reverse = false) const;
  void combine_rule_(std::int64_t& out, std::int64_t in_l, std::int64_t in_r,
                     bool is_reverse = false) const;
  void reverse_rule_(std::int64_t& out, std::int64_t in) const;
  std::int64_t reverse_rule(std::int64_t in) const;
  fermionParity get_fermion_parity(std::int64_t in_qnum) const;
  bool is_fermionic() const;
  void save(const std::string& fname) const;
  void save(const char* fname) const;
  static Symmetry load(const std::string& fname);
  static Symmetry load(const char* fname);
  void print_info() const;
  bool operator==(const Symmetry& rhs) const;
  bool operator!=(const Symmetry& rhs) const;

 private:
  ssot::SymmetryKind kind_;
  int n_;
};

class Bond {
 public:
  Bond();
  Bond(std::uint64_t dim, ssot::BondDir dir = ssot::BondDir::Regular);
  Bond(std::uint64_t dim, ssot::BondDir dir, const std::vector<Symmetry>& syms,
       const std::vector<std::vector<std::int64_t>>& qnums,
       const std::vector<std::uint64_t>& degs = {});
  Bond(ssot::BondDir dir, const std::vector<std::vector<std::int64_t>>& qnums,
       const std::vector<std::uint64_t>& degs, const std::vector<Symmetry>& syms = {});
  Bond(ssot::BondDir dir, std::initializer_list<std::vector<std::int64_t>> qnums,
       const std::vector<std::uint64_t>& degs, const std::vector<Symmetry>& syms = {});
  Bond(ssot::BondDir dir,
       const std::vector<std::pair<std::vector<std::int64_t>, std::uint64_t>>& qnums_dims,
       const std::vector<Symmetry>& syms = {});
  Bond& operator=(const Bond& rhs);
  void init(std::uint64_t dim, ssot::BondDir dir = ssot::BondDir::Regular);
  void init(ssot::BondDir dir, const std::vector<std::vector<std::int64_t>>& qnums,
            const std::vector<std::uint64_t>& degs, const std::vector<Symmetry>& syms = {});
  void init(ssot::BondDir dir,
            const std::vector<std::pair<std::vector<std::int64_t>, std::uint64_t>>& qnums_dims,
            const std::vector<Symmetry>& syms = {});
  ssot::BondDir type() const;
  ssot::BondDir dir() const;
  const std::vector<std::vector<std::int64_t>>& qnums() const;
  std::vector<std::vector<std::int64_t>> qnums_clone() const;
  std::uint64_t dim() const;
  std::uint32_t n_sym() const;
  const std::vector<Symmetry>& syms() const;
  std::vector<Symmetry> syms_clone() const;
  bool has_qnums() const;
  Bond retype(ssot::BondDir new_type) const;
  Bond redirect() const;
  Bond clone() const;
  Bond combine_bond(const Bond& bd_in, bool is_grp = true) const;
  Bond combine_bond(const std::vector<Bond>& bds, bool is_grp = true) const;
  void combine_bond_(const Bond& bd_in, bool is_grp = true);
  Bond combine_bonds(const std::vector<Bond>& bds, bool is_grp = true) const;
  std::vector<std::vector<std::int64_t>> get_unique_qnums(std::vector<std::uint64_t>& counts);
  std::vector<std::vector<std::int64_t>> get_unique_qnums();
  std::uint64_t get_degeneracy(const std::vector<std::int64_t>& qnum) const;
  std::uint64_t get_degeneracy(const std::vector<std::int64_t>& qnum,
                               std::vector<std::uint64_t>& indices) const;
  const std::vector<std::uint64_t>& get_degeneracies() const;
  fermionParity get_fermion_parity(const std::vector<std::int64_t>& qnum);
  Bond group_duplicates(std::vector<std::uint64_t>& mapper) const;
  bool has_duplicate_qnums() const;
  std::vector<std::vector<std::int64_t>> calc_reverse_qnums();
  void save(const std::string& fname) const;
  void save(const char* fname) const;
  static Bond load(const std::string& fname);
  static Bond load(const char* fname);
  bool operator==(const Bond& rhs) const;
  bool operator!=(const Bond& rhs) const;
  Bond operator*(const Bond& rhs) const;
  void set_type(ssot::BondDir new_type);
  void clear_type();

 private:
  std::uint64_t dim_;
  ssot::BondDir dir_;
  std::vector<Symmetry> syms_;
  std::vector<std::vector<std::int64_t>> qnums_;
  std::vector<std::uint64_t> degs_;
};

class Accessor {
 public:
  Accessor();
  static Accessor all();
  static Accessor range(std::int64_t begin, std::int64_t end);
  static Accessor index(std::int64_t value);
  const std::vector<std::int64_t>& spec() const;

 private:
  std::vector<std::int64_t> spec_;
};

class Scalar {
 public:
  Scalar();
  Scalar(double value);
  Scalar(double real, double imag);
  double real() const;
  double imag() const;
  operator double() const;

 private:
  double real_;
  double imag_;
};

}  // namespace cytnx
