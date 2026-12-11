#pragma once
#include <cmath>
#include <cstdint>
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
#include "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
#include "impl/modeling/bond_space_validate/bond_space_validate.hpp"
#include "impl/modeling/symmetry_rule_validate/symmetry_rule_validate.hpp"
namespace cytnx {
namespace modeling {

enum class PauliGate : std::uint8_t { X = 0, Y = 1, Z = 2 };

struct PauliFixture {
  ssot::ErrorCode code;
  ssot::TensorMeta meta;
  ssot::RankNLayout layout;
  // Complex128 2x2 row-major: 8 doubles (re,im) interleaved. Local POD buffer.
  double buf[8];
};

using GateFixture = PauliFixture;

inline PauliFixture build_pauli(PauliGate gate,
                                ssot::Dtype dtype = ssot::Dtype::Complex128) {
  PauliFixture out{};
  out.layout = ssot::contiguous_rank2(2, 2);
  for (int i = 0; i < 8; ++i) out.buf[i] = 0.0;
  if (dtype != ssot::Dtype::Complex128 && dtype != ssot::Dtype::Float64) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  ssot::BondSpec bonds[2] = {
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
  };
  const UtInitResult id = init_identity(bonds, 2, 1, false, dtype);
  out.code = id.code;
  out.meta = id.meta;
  if (out.code != ssot::ErrorCode::Ok) return out;
  if (dtype == ssot::Dtype::Float64) {
    if (gate == PauliGate::X) {
      out.buf[0] = 0.0;
      out.buf[1] = 1.0;
      out.buf[2] = 1.0;
      out.buf[3] = 0.0;
    } else if (gate == PauliGate::Z) {
      out.buf[0] = 1.0;
      out.buf[1] = 0.0;
      out.buf[2] = 0.0;
      out.buf[3] = -1.0;
    }
    return out;
  }
  if (gate == PauliGate::X) {
    out.buf[2] = 1.0;
    out.buf[3] = 0.0;  // (0,1)
    out.buf[4] = 1.0;
    out.buf[5] = 0.0;  // (1,0)
  } else if (gate == PauliGate::Y) {
    out.buf[2] = 0.0;
    out.buf[3] = -1.0;  // (0,1) = -i
    out.buf[4] = 0.0;
    out.buf[5] = 1.0;  // (1,0) = +i
  } else {
    out.buf[0] = 1.0;
    out.buf[1] = 0.0;  // (0,0)
    out.buf[6] = -1.0;
    out.buf[7] = 0.0;  // (1,1)
  }
  return out;
}

// Baseline qgates::hadamard unnormalized [[1,1],[1,-1]].
inline GateFixture build_hadamard() {
  GateFixture out{};
  out.layout = ssot::contiguous_rank2(2, 2);
  for (int i = 0; i < 8; ++i) out.buf[i] = 0.0;
  ssot::BondSpec bonds[2] = {
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
  };
  const UtInitResult id =
      init_identity(bonds, 2, 1, false, ssot::Dtype::Complex128);
  out.code = id.code;
  out.meta = id.meta;
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.buf[0] = 1.0;
  out.buf[1] = 0.0;  // (0,0)
  out.buf[2] = 1.0;
  out.buf[3] = 0.0;  // (0,1)
  out.buf[4] = 1.0;
  out.buf[5] = 0.0;  // (1,0)
  out.buf[6] = -1.0;
  out.buf[7] = 0.0;  // (1,1)
  return out;
}

// no-QN Sz_shalf ~= pauli Z real: diag(1,-1)
inline GateFixture build_sz_shalf() {
  GateFixture out{};
  out.layout = ssot::contiguous_rank2(2, 2);
  for (int i = 0; i < 8; ++i) out.buf[i] = 0.0;
  ssot::BondSpec bonds[2] = {
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
  };
  const UtInitResult id =
      init_identity(bonds, 2, 1, false, ssot::Dtype::Complex128);
  out.code = id.code;
  out.meta = id.meta;
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.buf[0] = 1.0;
  out.buf[1] = 0.0;
  out.buf[6] = -1.0;
  out.buf[7] = 0.0;
  return out;
}

// no-QN Sp_shalf: (0,1)=1
inline GateFixture build_sp_shalf() {
  GateFixture out{};
  out.layout = ssot::contiguous_rank2(2, 2);
  for (int i = 0; i < 8; ++i) out.buf[i] = 0.0;
  ssot::BondSpec bonds[2] = {
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
  };
  const UtInitResult id =
      init_identity(bonds, 2, 1, false, ssot::Dtype::Complex128);
  out.code = id.code;
  out.meta = id.meta;
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.buf[2] = 1.0;
  out.buf[3] = 0.0;
  return out;
}

// no-QN Sn_shalf: (1,0)=1
inline GateFixture build_sn_shalf() {
  GateFixture out{};
  out.layout = ssot::contiguous_rank2(2, 2);
  for (int i = 0; i < 8; ++i) out.buf[i] = 0.0;
  ssot::BondSpec bonds[2] = {
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
  };
  const UtInitResult id =
      init_identity(bonds, 2, 1, false, ssot::Dtype::Complex128);
  out.code = id.code;
  out.meta = id.meta;
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.buf[4] = 1.0;
  out.buf[5] = 0.0;
  return out;
}

struct WideGate {
  ssot::ErrorCode code;
  ssot::TensorMeta meta;
  ssot::Dtype dtype;
  std::uint64_t n_stored;
  double buf[64];
};

// Baseline qgates::swap: Complex128 zeros {4,4}; ones at (0,0) (3,3) (1,2) (2,1);
// reshape {2,2,2,2}; rowrank 2. Interleaved real, imag. n_stored is 32 doubles.
inline WideGate build_swap() {
  WideGate out{};
  ssot::BondSpec bonds[4] = {
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
  };
  const UtInitResult id =
      init_identity(bonds, 4, 2, false, ssot::Dtype::Complex128);
  out.code = id.code;
  out.meta = id.meta;
  out.dtype = ssot::Dtype::Complex128;
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.n_stored = 32;
  const int ones_k[] = {0, 15, 6, 9};
  for (int k : ones_k) {
    out.buf[2 * k] = 1.0;
    out.buf[2 * k + 1] = 0.0;
  }
  return out;
}

// Baseline qgates::toffoli: Float64 zeros {8,8}; diag ones for i in 0..5;
// ones at (6,7) and (7,6); reshape six 2s; rowrank 3.
inline WideGate build_toffoli() {
  WideGate out{};
  ssot::BondSpec bonds[6] = {
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
  };
  const UtInitResult id =
      init_identity(bonds, 6, 3, false, ssot::Dtype::Float64);
  out.code = id.code;
  out.meta = id.meta;
  out.dtype = ssot::Dtype::Float64;
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.n_stored = 64;
  for (int i = 0; i < 6; ++i) out.buf[i * 8 + i] = 1.0;
  out.buf[55] = 1.0;
  out.buf[62] = 1.0;
  return out;
}

// Baseline qgates::cntl_gate_2q: ones at (0,0) and (1,1); copy the 1q block
// into (2,2) (2,3) (3,2) (3,3); reshape {2,2,2,2}; rowrank 2.
// Output is Complex128. Float64 1q entries are promoted with imag 0.
inline WideGate build_cntl_2q(const GateFixture& gate_1q) {
  WideGate out{};
  const bool layout_ok = gate_1q.layout.dims[0] == 2 && gate_1q.layout.dims[1] == 2;
  const bool code_ok = gate_1q.code == ssot::ErrorCode::Ok;
  const bool c128 = gate_1q.meta.dtype == ssot::Dtype::Complex128;
  const bool f64 = gate_1q.meta.dtype == ssot::Dtype::Float64;
  if (!layout_ok || !code_ok || (!c128 && !f64)) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  ssot::BondSpec bonds[4] = {
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
      {ssot::BondDir::Regular, ssot::SymmetryKind::None, 2, false},
  };
  const UtInitResult id =
      init_identity(bonds, 4, 2, false, ssot::Dtype::Complex128);
  out.code = id.code;
  out.meta = id.meta;
  out.dtype = ssot::Dtype::Complex128;
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.n_stored = 32;
  out.buf[0] = 1.0;
  out.buf[2 * 5] = 1.0;
  if (f64) {
    out.buf[2 * 10] = gate_1q.buf[0];
    out.buf[2 * 11] = gate_1q.buf[1];
    out.buf[2 * 14] = gate_1q.buf[2];
    out.buf[2 * 15] = gate_1q.buf[3];
  } else {
    out.buf[2 * 10] = gate_1q.buf[0];
    out.buf[2 * 10 + 1] = gate_1q.buf[1];
    out.buf[2 * 11] = gate_1q.buf[2];
    out.buf[2 * 11 + 1] = gate_1q.buf[3];
    out.buf[2 * 14] = gate_1q.buf[4];
    out.buf[2 * 14 + 1] = gate_1q.buf[5];
    out.buf[2 * 15] = gate_1q.buf[6];
    out.buf[2 * 15 + 1] = gate_1q.buf[7];
  }
  return out;
}

struct QnSpinFixture {
  ssot::ErrorCode code;
  ssot::TensorMeta meta;
  std::int64_t qnum[2];
  std::uint64_t deg[2];
  double block0;
  double block1;
  std::uint64_t n_bonds;
  ssot::BondDir aux_dir;
  std::int64_t aux_qnum;
  bool has_aux;
};

// Phy bonds are Ket then Bra, U1, dim 2, has_qnums. Charges {1, -1}, deg 1.
// rowrank follows the baseline default: count of Ket bonds.
inline QnSpinFixture build_sz_shalf_qn() {
  QnSpinFixture out{};
  ssot::BondSpec bonds[2] = {
      {ssot::BondDir::Ket, ssot::SymmetryKind::U1, 2, true},
      {ssot::BondDir::Bra, ssot::SymmetryKind::U1, 2, true},
  };
  const ssot::ErrorCode bond_rc = validate_bond_space(bonds, 2);
  if (bond_rc != ssot::ErrorCode::Ok) {
    out.code = bond_rc;
    return out;
  }
  const SymmetryScan scan = scan_symmetry(bonds, 2);
  if (scan.code != ssot::ErrorCode::Ok || !scan.is_sym || scan.is_fermionic) {
    out.code = scan.code != ssot::ErrorCode::Ok ? scan.code : ssot::ErrorCode::Invalid;
    return out;
  }
  const UtInitResult id =
      init_identity(bonds, 2, 1, false, ssot::Dtype::Float64);
  out.code = id.code;
  out.meta = id.meta;
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.qnum[0] = 1;
  out.qnum[1] = -1;
  out.deg[0] = 1;
  out.deg[1] = 1;
  out.n_bonds = 2;
  out.has_aux = false;
  out.block0 = 0.5;
  out.block1 = -0.5;
  return out;
}

inline QnSpinFixture build_sp_shalf_qn(const char* aux_dir) {
  QnSpinFixture out{};
  if (!aux_dir || aux_dir[0] == '\0' || aux_dir[1] != '\0') {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  ssot::BondDir aux = ssot::BondDir::Ket;
  std::int64_t aux_q = 0;
  std::uint64_t rowrank = 1;
  if (aux_dir[0] == 'L' || aux_dir[0] == 'l') {
    aux = ssot::BondDir::Ket;
    aux_q = 1;
    rowrank = 2;
  } else if (aux_dir[0] == 'R' || aux_dir[0] == 'r') {
    aux = ssot::BondDir::Bra;
    aux_q = -1;
    rowrank = 1;
  } else {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  ssot::BondSpec bonds[3] = {
      {ssot::BondDir::Ket, ssot::SymmetryKind::U1, 2, true},
      {ssot::BondDir::Bra, ssot::SymmetryKind::U1, 2, true},
      {aux, ssot::SymmetryKind::U1, 1, true},
  };
  const ssot::ErrorCode bond_rc = validate_bond_space(bonds, 3);
  if (bond_rc != ssot::ErrorCode::Ok) {
    out.code = bond_rc;
    return out;
  }
  const SymmetryScan scan = scan_symmetry(bonds, 3);
  if (scan.code != ssot::ErrorCode::Ok || !scan.is_sym || scan.is_fermionic) {
    out.code = scan.code != ssot::ErrorCode::Ok ? scan.code : ssot::ErrorCode::Invalid;
    return out;
  }
  const UtInitResult id =
      init_identity(bonds, 3, rowrank, false, ssot::Dtype::Float64);
  out.code = id.code;
  out.meta = id.meta;
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.qnum[0] = 1;
  out.qnum[1] = -1;
  out.deg[0] = 1;
  out.deg[1] = 1;
  out.n_bonds = 3;
  out.has_aux = true;
  out.aux_dir = aux;
  out.aux_qnum = aux_q;
  out.block0 = 0.0;
  out.block1 = 1.0;
  return out;
}

inline QnSpinFixture build_sn_shalf_qn(const char* aux_dir) {
  QnSpinFixture out{};
  if (!aux_dir || aux_dir[0] == '\0' || aux_dir[1] != '\0') {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  ssot::BondDir aux = ssot::BondDir::Ket;
  std::int64_t aux_q = 0;
  std::uint64_t rowrank = 1;
  if (aux_dir[0] == 'L' || aux_dir[0] == 'l') {
    aux = ssot::BondDir::Ket;
    aux_q = -1;
    rowrank = 2;
  } else if (aux_dir[0] == 'R' || aux_dir[0] == 'r') {
    aux = ssot::BondDir::Bra;
    aux_q = 1;
    rowrank = 1;
  } else {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  ssot::BondSpec bonds[3] = {
      {ssot::BondDir::Ket, ssot::SymmetryKind::U1, 2, true},
      {ssot::BondDir::Bra, ssot::SymmetryKind::U1, 2, true},
      {aux, ssot::SymmetryKind::U1, 1, true},
  };
  const ssot::ErrorCode bond_rc = validate_bond_space(bonds, 3);
  if (bond_rc != ssot::ErrorCode::Ok) {
    out.code = bond_rc;
    return out;
  }
  const SymmetryScan scan = scan_symmetry(bonds, 3);
  if (scan.code != ssot::ErrorCode::Ok || !scan.is_sym || scan.is_fermionic) {
    out.code = scan.code != ssot::ErrorCode::Ok ? scan.code : ssot::ErrorCode::Invalid;
    return out;
  }
  const UtInitResult id =
      init_identity(bonds, 3, rowrank, false, ssot::Dtype::Float64);
  out.code = id.code;
  out.meta = id.meta;
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.qnum[0] = 1;
  out.qnum[1] = -1;
  out.deg[0] = 1;
  out.deg[1] = 1;
  out.n_bonds = 3;
  out.has_aux = true;
  out.aux_dir = aux;
  out.aux_qnum = aux_q;
  out.block0 = 1.0;
  out.block1 = 0.0;
  return out;
}

// Complex128 source-body copies of Physics.cpp. No gtest publishes these buffers.
// Sz_shalf stays diag(1, -1) and is not rewritten here.
struct PhysicsDense {
  ssot::ErrorCode code;
  ssot::Dtype dtype;
  std::uint64_t rank;
  std::uint64_t shape[4];
  std::uint64_t n_complex;
  double re_im[32];
};

inline PhysicsDense phase_shift(double phase) {
  PhysicsDense out{};
  out.dtype = ssot::Dtype::Complex128;
  out.rank = 2;
  out.shape[0] = 2;
  out.shape[1] = 2;
  out.n_complex = 4;
  const PauliFixture z = build_pauli(PauliGate::Z, ssot::Dtype::Complex128);
  out.code = z.code;
  if (out.code != ssot::ErrorCode::Ok) return out;
  for (int i = 0; i < 8; ++i) out.re_im[i] = z.buf[i];
  out.re_im[6] = std::cos(phase);
  out.re_im[7] = std::sin(phase);
  return out;
}

inline PhysicsDense sqrt_swap() {
  PhysicsDense out{};
  out.code = ssot::ErrorCode::Ok;
  out.dtype = ssot::Dtype::Complex128;
  out.rank = 4;
  out.shape[0] = out.shape[1] = out.shape[2] = out.shape[3] = 2;
  out.n_complex = 16;
  for (int i = 0; i < 32; ++i) out.re_im[i] = 0.0;
  auto set = [&](int r, int c, double re, double im) {
    const int k = (r * 4 + c) * 2;
    out.re_im[k] = re;
    out.re_im[k + 1] = im;
  };
  set(0, 0, 1.0, 0.0);
  set(3, 3, 1.0, 0.0);
  set(1, 1, 0.5, 0.5);
  set(2, 2, 0.5, 0.5);
  set(1, 2, 0.5, -0.5);
  set(2, 1, 0.5, -0.5);
  return out;
}

inline PhysicsDense spin(double s, char comp) {
  PhysicsDense out{};
  out.dtype = ssot::Dtype::Complex128;
  out.rank = 2;
  if (s < 0.5) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  double intp = 0.0;
  const double frac = std::modf(s * 2.0, &intp);
  if (frac > 1.0e-10) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  const std::uint64_t dim = static_cast<std::uint64_t>(s * 2.0) + 1;
  if (dim > 4) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }
  out.code = ssot::ErrorCode::Ok;
  out.shape[0] = dim;
  out.shape[1] = dim;
  out.n_complex = dim * dim;
  for (int i = 0; i < 32; ++i) out.re_im[i] = 0.0;
  auto at = [&](std::uint64_t r, std::uint64_t c) -> double* {
    return out.re_im + (r * dim + c) * 2;
  };
  if (comp == 'z' || comp == 'Z') {
    for (std::uint64_t a = 0; a < dim; ++a) at(a, a)[0] = s - static_cast<double>(a);
  } else if (comp == 'y' || comp == 'Y') {
    for (std::uint64_t a = 0; a < dim; ++a) {
      if (a != 0) {
        const double v =
            std::sqrt((s + 1.0) * (2.0 * static_cast<double>(a)) -
                      (static_cast<double>(a) + 1.0) * static_cast<double>(a)) /
            2.0;
        at(a, a - 1)[1] = v;
      }
      if (a + 1 != dim) {
        const double v =
            std::sqrt((s + 1.0) * (2.0 * static_cast<double>(a) + 2.0) -
                      (static_cast<double>(a) + 2.0) *
                          (static_cast<double>(a) + 1.0)) /
            2.0;
        at(a, a + 1)[1] = -v;
      }
    }
  } else if (comp == 'x' || comp == 'X') {
    for (std::uint64_t a = 0; a < dim; ++a) {
      if (a != 0) {
        at(a, a - 1)[0] =
            std::sqrt((s + 1.0) * (2.0 * static_cast<double>(a)) -
                      (static_cast<double>(a) + 1.0) * static_cast<double>(a)) /
            2.0;
      }
      if (a + 1 != dim) {
        at(a, a + 1)[0] =
            std::sqrt((s + 1.0) * (2.0 * static_cast<double>(a) + 2.0) -
                      (static_cast<double>(a) + 2.0) *
                          (static_cast<double>(a) + 1.0)) /
            2.0;
      }
    }
  } else {
    out.code = ssot::ErrorCode::Invalid;
  }
  return out;
}

}  // namespace modeling
}  // namespace cytnx
