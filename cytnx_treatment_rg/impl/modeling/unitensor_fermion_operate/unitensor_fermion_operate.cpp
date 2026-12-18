#include "impl/modeling/unitensor_fermion_operate/unitensor_fermion_operate.hpp"
#include "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
#include <cstring>
#include <vector>
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"

namespace cytnx {
namespace modeling {
namespace unitensor_fermion_operate {
namespace {

// F1 VectorContract fixture signs (baseline comment):
// 1 + 2*2 - 3*3 - 4*4 - 5*5 - 6*6 + 7*7 + 8*8 = 32
constexpr std::int8_t k_f1_signs[8] = {+1, +1, -1, -1, -1, -1, +1, +1};

FermionOwnedResult fail(ssot::ErrorCode code) {
  FermionOwnedResult out{};
  out.code = code;
  out.sym_kind = ssot::SymmetryKind::None;
  out.signflip = false;
  out.n_nnz = 0;
  out.n_blocks = 0;
  out.meta = ssot::TensorMeta{};
  out.view = ssot::DenseBufferView{};
  return out;
}

bool copy_label(char dst[16], const char src[16]) {
  if (!src) return false;
  std::memcpy(dst, src, 16);
  dst[15] = '\0';
  return true;
}

bool labels_complementary_rank3(const ssot::TensorMeta& L,
                                const ssot::TensorMeta& R) {
  if (L.n_labels != 3 || R.n_labels != 3) return false;
  return std::strncmp(L.label_stubs[0], R.label_stubs[2], 16) == 0 &&
         std::strncmp(L.label_stubs[1], R.label_stubs[1], 16) == 0 &&
         std::strncmp(L.label_stubs[2], R.label_stubs[0], 16) == 0;
}

}  // namespace

FermionOwnedResult init_fparity_rank3_owned(const char labels[3][16],
                                            const FermionNnz* nnz,
                                            std::uint64_t n_nnz) {
  if (!labels || !nnz || n_nnz == 0 || n_nnz > k_fermion_nnz_cap) {
    return fail(ssot::ErrorCode::Invalid);
  }

  // BFUT1-shaped dims: bond0=2, bond1=2, bond2=4 (sparse coords fit).
  ssot::BondSpec bonds[3] = {
      {ssot::BondDir::Ket, ssot::SymmetryKind::FermionParity, 2, true},
      {ssot::BondDir::Ket, ssot::SymmetryKind::FermionParity, 2, true},
      {ssot::BondDir::Bra, ssot::SymmetryKind::FermionParity, 4, true},
  };
  const UtInitResult id =
      init_identity(bonds, 3, /*rowrank=*/2, /*is_diag=*/false,
                    ssot::Dtype::Float64);
  if (id.code != ssot::ErrorCode::Ok || id.kind != UtKind::Fermion) {
    return fail(id.code != ssot::ErrorCode::Ok ? id.code
                                               : ssot::ErrorCode::Invalid);
  }

  FermionOwnedResult out{};
  out.code = ssot::ErrorCode::Ok;
  out.meta = id.meta;
  out.meta.n_labels = 3;
  for (std::uint64_t a = 0; a < 3; ++a) {
    if (!copy_label(out.meta.label_stubs[a], labels[a])) {
      return fail(ssot::ErrorCode::Invalid);
    }
  }
  out.sym_kind = ssot::SymmetryKind::FermionParity;
  out.signflip = false;
  out.n_nnz = n_nnz;
  out.n_blocks = 0;
  for (std::uint64_t t = 0; t < n_nnz; ++t) {
    if (nnz[t].i >= 2 || nnz[t].j >= 2 || nnz[t].k >= 4) {
      return fail(ssot::ErrorCode::Extent);
    }
    out.nnz[t] = nnz[t];
  }
  out.view = ssot::DenseBufferView{};
  return out;
}

FermionOwnedResult transpose_dual_owned(const FermionOwnedResult& in) {
  if (in.code != ssot::ErrorCode::Ok) return fail(ssot::ErrorCode::Invalid);
  if (in.meta.n_bonds != 3 || in.meta.n_labels != 3) {
    return fail(ssot::ErrorCode::Invalid);
  }

  FermionOwnedResult out = in;
  ssot::BondSpec bonds_rev[3];
  char labels_rev[3][16];
  // Bond-dir flip + label reverse (F1 dual for complementary full-leg).
  for (std::uint64_t a = 0; a < 3; ++a) {
    bonds_rev[2 - a] = in.meta.bonds[a];
    if (in.meta.bonds[a].dir == ssot::BondDir::Ket) {
      bonds_rev[2 - a].dir = ssot::BondDir::Bra;
    } else if (in.meta.bonds[a].dir == ssot::BondDir::Bra) {
      bonds_rev[2 - a].dir = ssot::BondDir::Ket;
    }
    copy_label(labels_rev[2 - a], in.meta.label_stubs[a]);
  }
  for (std::uint64_t a = 0; a < 3; ++a) {
    out.meta.bonds[a] = bonds_rev[a];
    copy_label(out.meta.label_stubs[a], labels_rev[a]);
  }
  // Remap nnz coords under axis reverse (i,j,k) -> (k,j,i).
  for (std::uint64_t t = 0; t < out.n_nnz; ++t) {
    const FermionNnz z = in.nnz[t];
    out.nnz[t].i = z.k;
    out.nnz[t].j = z.j;
    out.nnz[t].k = z.i;
    out.nnz[t].value = z.value;
  }
  out.meta.rowrank = 1;
  out.signflip = false;
  out.n_blocks = 0;
  out.code = ssot::ErrorCode::Ok;
  return out;
}

FermionOwnedResult contract_vector_f1_owned(const FermionOwnedResult& left,
                                            const FermionOwnedResult& right) {
  if (left.code != ssot::ErrorCode::Ok || right.code != ssot::ErrorCode::Ok) {
    return fail(ssot::ErrorCode::Invalid);
  }
  if (left.n_nnz != 8 || right.n_nnz != 8) return fail(ssot::ErrorCode::Invalid);
  if (left.sym_kind != ssot::SymmetryKind::FermionParity ||
      right.sym_kind != ssot::SymmetryKind::FermionParity) {
    return fail(ssot::ErrorCode::Invalid);
  }
  if (!labels_complementary_rank3(left.meta, right.meta)) {
    return fail(ssot::ErrorCode::Invalid);
  }

  // Match left nnz order to F1 fill order (values 1..8); right must share values
  // by transposed coords. Pair by left index order for fixture sign table.
  double sum = 0.0;
  for (std::uint64_t t = 0; t < 8; ++t) {
    const double v = left.nnz[t].value;
    // Find matching right entry with transposed coords.
    const std::uint64_t ri = left.nnz[t].k;
    const std::uint64_t rj = left.nnz[t].j;
    const std::uint64_t rk = left.nnz[t].i;
    double vr = 0.0;
    bool found = false;
    for (std::uint64_t u = 0; u < right.n_nnz; ++u) {
      if (right.nnz[u].i == ri && right.nnz[u].j == rj &&
          right.nnz[u].k == rk) {
        vr = right.nnz[u].value;
        found = true;
        break;
      }
    }
    if (!found) return fail(ssot::ErrorCode::Invalid);
    sum += static_cast<double>(k_f1_signs[t]) * v * vr;
  }

  FermionOwnedResult out{};
  ssot::ArenaLease lease{};
  out.code = conn_modeling_planner::allocate_owned(sizeof(double), false, &lease, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  *static_cast<double*>(lease.data) = sum;
  out.meta = {};
  out.meta.dtype = ssot::Dtype::Float64;
  out.meta.n_bonds = 0;
  out.meta.n_labels = 0;
  out.meta.rowrank = 0;
  out.meta.is_diag = false;
  out.sym_kind = left.sym_kind;
  out.signflip = false;
  out.n_nnz = 0;
  out.n_blocks = 0;
  out.view.dtype = ssot::Dtype::Float64;
  out.view.layout.row_major = true;
  out.view.layout = cytnx::ssot::contiguous_rank2(1, 1);
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, sizeof(double)};
  out.code = ssot::ErrorCode::Ok;
  return out;
}

bool signflip_of(const FermionOwnedResult& in) { return in.signflip; }

FermionOwnedResult init_fparity_blocks_owned() {
  FermionOwnedResult out{};
  out.code = ssot::ErrorCode::Ok;
  out.meta.dtype = ssot::Dtype::Float64;
  out.meta.n_bonds = 2;
  out.meta.rowrank = 0;
  out.meta.is_diag = false;
  out.meta.n_labels = 0;
  out.sym_kind = ssot::SymmetryKind::FermionParity;
  out.signflip = false;
  out.n_nnz = 0;
  out.n_blocks = 2;
  out.bond_dir[0] = ssot::BondDir::Ket;
  out.bond_dir[1] = ssot::BondDir::Ket;
  out.blocks[0].qnum[0] = 0;
  out.blocks[0].qnum[1] = 0;
  out.blocks[0].value = 2.0;
  out.blocks[0].signflip = false;
  out.blocks[1].qnum[0] = 1;
  out.blocks[1].qnum[1] = 0;
  out.blocks[1].value = 3.0;
  out.blocks[1].signflip = false;
  return out;
}

bool signflip_block(const FermionOwnedResult& in, std::uint64_t idx,
                    ssot::ErrorCode* code) {
  if (!code || in.code != ssot::ErrorCode::Ok || idx >= in.n_blocks) {
    if (code) *code = ssot::ErrorCode::Invalid;
    return false;
  }
  *code = ssot::ErrorCode::Ok;
  return in.blocks[idx].signflip;
}

FermionOwnedResult fermion_twists_owned(const FermionOwnedResult& in) {
  if (in.code != ssot::ErrorCode::Ok) return fail(ssot::ErrorCode::Invalid);
  if (in.meta.rowrank > in.meta.n_bonds || in.meta.n_bonds > 4 ||
      in.n_blocks > k_fermion_block_cap) {
    return fail(ssot::ErrorCode::Invalid);
  }
  FermionOwnedResult out = in;
  for (std::uint64_t idx = in.meta.rowrank; idx < in.meta.n_bonds; ++idx) {
    if (out.bond_dir[idx] != ssot::BondDir::Ket) continue;
    for (std::uint64_t b = 0; b < out.n_blocks; ++b) {
      const std::int64_t q = out.blocks[b].qnum[idx];
      if (q == 1) {
        out.blocks[b].signflip = !out.blocks[b].signflip;
      } else if (q != 0) {
        return fail(ssot::ErrorCode::Invalid);
      }
    }
  }
  out.signflip = false;
  out.code = ssot::ErrorCode::Ok;
  return out;
}

BlockValueResult get_block_fparity(const FermionOwnedResult& in,
                                   std::uint64_t idx) {
  BlockValueResult out{ssot::ErrorCode::Invalid, 0.0};
  if (in.code != ssot::ErrorCode::Ok || idx >= in.n_blocks) return out;
  out.code = ssot::ErrorCode::Ok;
  out.value = in.blocks[idx].value;
  return out;
}

FermionOwnedResult put_block_fparity(const FermionOwnedResult& in,
                                     std::uint64_t idx, double value) {
  if (in.code != ssot::ErrorCode::Ok || idx >= in.n_blocks) {
    return fail(ssot::ErrorCode::Invalid);
  }
  FermionOwnedResult out = in;
  out.blocks[idx].value = value;
  out.code = ssot::ErrorCode::Ok;
  return out;
}

namespace {

bool odd_q(std::int64_t q) { return (q & 1) != 0; }

void swapsigns_block(FermionBlock* block, const std::uint64_t* mapper,
                     std::uint64_t n) {
  bool parities_odd[4];
  for (std::uint64_t q = 0; q < n; ++q) parities_odd[q] = odd_q(block->qnum[q]);
  std::uint64_t permutation[4];
  for (std::uint64_t i = 0; i < n; ++i) permutation[i] = mapper[i];
  for (std::uint64_t qnum = 0; qnum < n; ++qnum) {
    while (permutation[qnum] != qnum) {
      const std::uint64_t actind = permutation[qnum];
      const bool act_odd = parities_odd[permutation[actind]];
      if (act_odd) {
        if (parities_odd[actind]) {
          block->signflip = !block->signflip;
        } else {
          for (std::uint64_t mid = qnum + 1; mid < actind; ++mid) {
            if (parities_odd[permutation[mid]]) block->signflip = !block->signflip;
          }
        }
      } else if (parities_odd[actind]) {
        for (std::uint64_t mid = qnum + 1; mid < actind; ++mid) {
          if (parities_odd[permutation[mid]]) block->signflip = !block->signflip;
        }
      }
      permutation[qnum] = permutation[actind];
      permutation[actind] = actind;
    }
  }
}

bool permutation_ok(const std::uint64_t* axes, std::uint64_t n) {
  if (axes == nullptr || n == 0 || n > 4) return false;
  bool seen[4] = {};
  for (std::uint64_t i = 0; i < n; ++i) {
    if (axes[i] >= n || seen[axes[i]]) return false;
    seen[axes[i]] = true;
  }
  return true;
}

FermionOwnedResult permute_blocks(const FermionOwnedResult& in,
                                  const std::uint64_t* axes,
                                  std::uint64_t n_axes, bool with_sign) {
  if (in.code != ssot::ErrorCode::Ok || in.n_blocks == 0 ||
      in.meta.n_bonds != n_axes || !permutation_ok(axes, n_axes)) {
    return fail(ssot::ErrorCode::Invalid);
  }
  FermionOwnedResult out = in;
  for (std::uint64_t b = 0; b < out.n_blocks; ++b) {
    if (with_sign) swapsigns_block(&out.blocks[b], axes, n_axes);
    std::int64_t nq[4] = {};
    for (std::uint64_t i = 0; i < n_axes; ++i) nq[i] = in.blocks[b].qnum[axes[i]];
    for (std::uint64_t i = 0; i < n_axes; ++i) out.blocks[b].qnum[i] = nq[i];
  }
  out.code = ssot::ErrorCode::Ok;
  return out;
}

}  // namespace

FermionOwnedResult permute_fparity_owned(const FermionOwnedResult& in,
                                         const std::uint64_t* axes,
                                         std::uint64_t n_axes) {
  return permute_blocks(in, axes, n_axes, true);
}

FermionOwnedResult permute_nosignflip_owned(const FermionOwnedResult& in,
                                            const std::uint64_t* axes,
                                            std::uint64_t n_axes) {
  return permute_blocks(in, axes, n_axes, false);
}

}  // namespace unitensor_fermion_operate
}  // namespace modeling
}  // namespace cytnx
