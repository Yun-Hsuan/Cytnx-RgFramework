#pragma once
#include <cstdint>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
namespace cytnx { namespace modeling {

struct SymmetryScan {
  bool is_sym;
  bool is_fermionic;
  ssot::ErrorCode code;
};

// Baseline UniTensor::Init: no mixing of sym and non-sym bonds; fermion if any fermionic sym.
inline SymmetryScan scan_symmetry(const ssot::BondSpec* bonds, std::uint64_t n) {
  SymmetryScan out{false, false, ssot::ErrorCode::Ok};
  if (!bonds && n > 0) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  for (std::uint64_t i = 0; i < n; ++i) {
    const bool has = bonds[i].sym != ssot::SymmetryKind::None;
    if (has) {
      out.is_sym = true;
      if (bonds[i].sym == ssot::SymmetryKind::FermionParity ||
          bonds[i].sym == ssot::SymmetryKind::FermionNumber) {
        out.is_fermionic = true;
      }
    } else if (out.is_sym) {
      out.code = ssot::ErrorCode::Invalid;
      return out;
    }
  }
  if (out.is_sym) {
    for (std::uint64_t i = 0; i < n; ++i) {
      if (bonds[i].sym == ssot::SymmetryKind::None) {
        out.code = ssot::ErrorCode::Invalid;
        return out;
      }
    }
  }
  return out;
}

}}  // namespace cytnx::modeling
