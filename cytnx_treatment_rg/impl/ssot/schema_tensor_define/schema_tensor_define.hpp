#pragma once
#include <cstdint>
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
namespace cytnx { namespace ssot {

enum class SymmetryKind : std::uint8_t {
  None = 0,
  U1 = 1,
  Zn = 2,
  FermionParity = 3,
  FermionNumber = 4
};

enum class BondDir : std::uint8_t { Ket = 0, Bra = 1, Regular = 2 };

struct BondSpec {
  BondDir dir;
  SymmetryKind sym;
  std::uint64_t dim;
  bool has_qnums;
};

struct TensorMeta {
  std::uint64_t rowrank;
  bool is_diag;
  bool is_braket_form;
  Dtype dtype;
  std::uint64_t n_bonds;
  BondSpec bonds[k_rank_n_cap];
  std::uint64_t n_labels;
  char label_stubs[k_rank_n_cap][16];
};

}}  // namespace cytnx::ssot
