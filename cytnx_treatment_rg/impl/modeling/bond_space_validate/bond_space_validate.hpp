#pragma once
#include <cstdint>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
namespace cytnx { namespace modeling {

inline ssot::ErrorCode validate_bond_space(const ssot::BondSpec* bonds, std::uint64_t n) {
  if (n > ssot::k_rank_n_cap) return ssot::ErrorCode::Invalid;
  if (!bonds && n > 0) return ssot::ErrorCode::Invalid;
  for (std::uint64_t i = 0; i < n; ++i) {
    if (bonds[i].dim == 0) return ssot::ErrorCode::Extent;
  }
  return ssot::ErrorCode::Ok;
}

inline bool any_bond_has_qnums(const ssot::BondSpec* bonds, std::uint64_t n) {
  if (!bonds) return false;
  for (std::uint64_t i = 0; i < n; ++i) {
    if (bonds[i].has_qnums) return true;
  }
  return false;
}

}}  // namespace cytnx::modeling
