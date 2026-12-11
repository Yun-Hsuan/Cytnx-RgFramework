#pragma once
#include <cstdint>
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
#include "impl/modeling/symmetry_rule_validate/symmetry_rule_validate.hpp"
#include "impl/modeling/bond_space_validate/bond_space_validate.hpp"
namespace cytnx { namespace modeling {

enum class UtKind : std::uint8_t { Dense = 0, Block = 1, Fermion = 2 };

struct UtInitResult {
  ssot::ErrorCode code;
  UtKind kind;
  ssot::TensorMeta meta;
};

// Baseline Init dispatch: empty syms -> Dense; else Block; fermionic -> reject until Phase B3.
// Dense forbids qnums. Block is_diag requires rank-2 and rowrank==1.
inline UtInitResult init_identity(const ssot::BondSpec* bonds, std::uint64_t n,
                                  std::uint64_t rowrank, bool is_diag, ssot::Dtype dtype) {
  UtInitResult out{};
  out.code = ssot::ErrorCode::Ok;
  out.kind = UtKind::Dense;
  out.meta = {};
  out.meta.rowrank = rowrank;
  out.meta.is_diag = is_diag;
  out.meta.is_braket_form = false;
  out.meta.dtype = dtype;
  out.meta.n_bonds = n;
  out.meta.n_labels = 0;

  const ssot::ErrorCode bond_rc = validate_bond_space(bonds, n);
  if (bond_rc != ssot::ErrorCode::Ok) {
    out.code = bond_rc;
    return out;
  }
  const SymmetryScan scan = scan_symmetry(bonds, n);
  if (scan.code != ssot::ErrorCode::Ok) {
    out.code = scan.code;
    return out;
  }
  if (scan.is_fermionic) {
    // P4: kind Fermion is lawful; body lives in unitensor_fermion_operate.
    out.kind = UtKind::Fermion;
    out.code = ssot::ErrorCode::Ok;
    for (std::uint64_t i = 0; i < n; ++i) {
      out.meta.bonds[i] = bonds[i];
    }
    return out;
  }
  out.kind = scan.is_sym ? UtKind::Block : UtKind::Dense;
  if (out.kind == UtKind::Dense && any_bond_has_qnums(bonds, n)) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  if (is_diag) {
    if (n != 2 || rowrank != 1) {
      out.code = ssot::ErrorCode::Invalid;
      return out;
    }
  }
  for (std::uint64_t i = 0; i < n; ++i) {
    out.meta.bonds[i] = bonds[i];
  }
  return out;
}

}}  // namespace cytnx::modeling
