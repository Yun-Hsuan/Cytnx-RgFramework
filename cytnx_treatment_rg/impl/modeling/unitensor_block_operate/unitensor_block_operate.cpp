#include "impl/modeling/unitensor_block_operate/unitensor_block_operate.hpp"
#include "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
#include <cstring>
#include <vector>
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"

namespace cytnx {
namespace modeling {
namespace unitensor_block_operate {
namespace {

ssot::ErrorCode own_f64(std::uint64_t nelem, bool zero, const double* src,
                        ssot::ArenaLease* lease, std::shared_ptr<void>* keep) {
  const std::uint64_t nbytes = nelem * sizeof(double);
  const ssot::ErrorCode ec =
      conn_modeling_planner::allocate_owned(nbytes, zero || src == nullptr, lease, keep);
  if (ec != ssot::ErrorCode::Ok) return ec;
  if (src != nullptr && lease->data != nullptr && nbytes > 0) {
    std::memcpy(lease->data, src, static_cast<std::size_t>(nbytes));
  }
  return ssot::ErrorCode::Ok;
}


BlockOwnedResult fail(ssot::ErrorCode code) {
  BlockOwnedResult out{};
  out.code = code;
  out.n_sectors = 0;
  out.sym_kind = ssot::SymmetryKind::None;
  out.meta = ssot::TensorMeta{};
  out.view = ssot::DenseBufferView{};
  return out;
}

std::uint64_t total_elems(const BlockDiagSector* sectors, std::uint64_t n) {
  std::uint64_t t = 0;
  for (std::uint64_t i = 0; i < n; ++i) t += sectors[i].deg;
  return t;
}

std::uint64_t sector_offset(const BlockOwnedResult& in, std::uint64_t bkidx) {
  std::uint64_t off = 0;
  for (std::uint64_t i = 0; i < bkidx; ++i) off += in.sectors[i].deg;
  return off;
}

bool copy_labels(char dst[16], const char src[16]) {
  if (!src) return false;
  std::memcpy(dst, src, 16);
  dst[15] = '\0';
  return true;
}

bool labels_complementary_full_leg(const ssot::TensorMeta& L,
                                   const ssot::TensorMeta& R) {
  if (L.n_labels != 2 || R.n_labels != 2) return false;
  return std::strncmp(L.label_stubs[0], R.label_stubs[1], 16) == 0 &&
         std::strncmp(L.label_stubs[1], R.label_stubs[0], 16) == 0;
}

double sector_fill_const(const double* base, std::uint64_t deg) {
  if (deg == 0) return 0.0;
  return base[0];
}

BlockOwnedResult clone_diag_buffer(const BlockOwnedResult& in) {
  const std::uint64_t nelem = total_elems(in.sectors, in.n_sectors);
  if (!in.view.buffer.data || nelem == 0) return fail(ssot::ErrorCode::Invalid);
  ssot::ArenaLease lease{};
  BlockOwnedResult out = in;
  out.code = own_f64(nelem, false, static_cast<const double*>(in.view.buffer.data), &lease,
                     &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, nelem * sizeof(double)};
  out.code = ssot::ErrorCode::Ok;
  return out;
}

}  // namespace

BlockOwnedResult init_diag_u1_owned(const BlockDiagSector* sectors,
                                    std::uint64_t n_sectors,
                                    const char label0[16],
                                    const char label1[16]) {
  if (!sectors || n_sectors == 0 || n_sectors > k_block_sector_cap) {
    return fail(ssot::ErrorCode::Invalid);
  }
  if (!label0 || !label1) return fail(ssot::ErrorCode::Invalid);

  std::uint64_t dim = 0;
  for (std::uint64_t i = 0; i < n_sectors; ++i) {
    if (sectors[i].deg == 0) return fail(ssot::ErrorCode::Extent);
    dim += sectors[i].deg;
  }

  ssot::BondSpec bonds[2];
  bonds[0] = {ssot::BondDir::Ket, ssot::SymmetryKind::U1, dim, true};
  bonds[1] = {ssot::BondDir::Bra, ssot::SymmetryKind::U1, dim, true};

  const UtInitResult id =
      init_identity(bonds, 2, /*rowrank=*/1, /*is_diag=*/true,
                    ssot::Dtype::Float64);
  if (id.code != ssot::ErrorCode::Ok || id.kind != UtKind::Block) {
    return fail(id.code != ssot::ErrorCode::Ok ? id.code
                                               : ssot::ErrorCode::Invalid);
  }

  BlockOwnedResult out{};
  out.code = ssot::ErrorCode::Ok;
  out.meta = id.meta;
  out.meta.n_labels = 2;
  copy_labels(out.meta.label_stubs[0], label0);
  copy_labels(out.meta.label_stubs[1], label1);
  out.n_sectors = n_sectors;
  out.sym_kind = ssot::SymmetryKind::U1;
  for (std::uint64_t i = 0; i < n_sectors; ++i) out.sectors[i] = sectors[i];

  const std::uint64_t nelem = total_elems(sectors, n_sectors);
  ssot::ArenaLease lease{};
  out.code = own_f64(nelem, true, nullptr, &lease, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.view.dtype = ssot::Dtype::Float64;
  out.view.layout.row_major = true;
  out.view.layout = cytnx::ssot::contiguous_rank2(nelem, 1);
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, nelem * sizeof(double)};
  return out;
}

BlockOwnedResult put_sector_fill_owned(const BlockOwnedResult& in,
                                       std::uint64_t bkidx, double fill) {
  if (in.code != ssot::ErrorCode::Ok) return fail(ssot::ErrorCode::Invalid);
  if (!in.meta.is_diag || bkidx >= in.n_sectors) {
    return fail(ssot::ErrorCode::Invalid);
  }
  if (!in.view.buffer.data || !in.keep_alive) {
    return fail(ssot::ErrorCode::Invalid);
  }

  const std::uint64_t nelem = total_elems(in.sectors, in.n_sectors);
  ssot::ArenaLease lease{};
  BlockOwnedResult out = in;
  out.code = own_f64(nelem, false, static_cast<const double*>(in.view.buffer.data), &lease,
                     &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  auto* dst = static_cast<double*>(lease.data);
  const std::uint64_t off = sector_offset(in, bkidx);
  const std::uint64_t deg = in.sectors[bkidx].deg;
  for (std::uint64_t j = 0; j < deg; ++j) dst[off + j] = fill;
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, nelem * sizeof(double)};
  out.code = ssot::ErrorCode::Ok;
  return out;
}

BlockOwnedResult get_sector_view(const BlockOwnedResult& in, std::uint64_t bkidx,
                                 const double** data, std::uint64_t* len) {
  BlockOwnedResult out = fail(ssot::ErrorCode::Invalid);
  if (data) *data = nullptr;
  if (len) *len = 0;
  if (in.code != ssot::ErrorCode::Ok || !data || !len) return out;
  if (!in.meta.is_diag || bkidx >= in.n_sectors || !in.view.buffer.data) {
    return out;
  }
  const std::uint64_t off = sector_offset(in, bkidx);
  *len = in.sectors[bkidx].deg;
  *data = static_cast<const double*>(in.view.buffer.data) + off;
  out.code = ssot::ErrorCode::Ok;
  out.meta = in.meta;
  out.n_sectors = in.n_sectors;
  out.sym_kind = in.sym_kind;
  for (std::uint64_t i = 0; i < in.n_sectors; ++i) out.sectors[i] = in.sectors[i];
  return out;
}

BlockOwnedResult contract_diag_full_owned(const BlockOwnedResult& left,
                                          const BlockOwnedResult& right) {
  if (left.code != ssot::ErrorCode::Ok || right.code != ssot::ErrorCode::Ok) {
    return fail(ssot::ErrorCode::Invalid);
  }
  if (!left.meta.is_diag || !right.meta.is_diag) {
    return fail(ssot::ErrorCode::Invalid);
  }
  if (left.n_sectors != right.n_sectors || left.n_sectors == 0) {
    return fail(ssot::ErrorCode::Invalid);
  }
  if (left.sym_kind != right.sym_kind) return fail(ssot::ErrorCode::Invalid);
  if (!labels_complementary_full_leg(left.meta, right.meta)) {
    return fail(ssot::ErrorCode::Invalid);
  }
  if (!left.view.buffer.data || !right.view.buffer.data) {
    return fail(ssot::ErrorCode::Invalid);
  }

  for (std::uint64_t i = 0; i < left.n_sectors; ++i) {
    if (left.sectors[i].deg != right.sectors[i].deg ||
        left.sectors[i].u1_qnum != right.sectors[i].u1_qnum) {
      return fail(ssot::ErrorCode::Extent);
    }
  }

  const auto* L = static_cast<const double*>(left.view.buffer.data);
  const auto* R = static_cast<const double*>(right.view.buffer.data);
  double sum = 0.0;
  std::uint64_t off = 0;
  for (std::uint64_t i = 0; i < left.n_sectors; ++i) {
    const std::uint64_t deg = left.sectors[i].deg;
    const double fL = sector_fill_const(L + off, deg);
    const double fR = sector_fill_const(R + off, deg);
    sum += fL * fR * static_cast<double>(deg);
    off += deg;
  }

  BlockOwnedResult out{};
  ssot::ArenaLease lease{};
  out.code = own_f64(1, false, nullptr, &lease, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  *static_cast<double*>(lease.data) = sum;
  out.meta = {};
  out.meta.dtype = ssot::Dtype::Float64;
  out.meta.n_bonds = 0;
  out.meta.n_labels = 0;
  out.meta.rowrank = 0;
  out.meta.is_diag = false;
  out.n_sectors = 0;
  out.sym_kind = left.sym_kind;
  out.view.dtype = ssot::Dtype::Float64;
  out.view.layout.row_major = true;
  out.view.layout = cytnx::ssot::contiguous_rank2(1, 1);
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, sizeof(double)};
  out.code = ssot::ErrorCode::Ok;
  return out;
}

BlockOwnedResult permute_diag_owned(const BlockOwnedResult& in,
                                   const std::uint64_t* axes,
                                   std::uint64_t n_axes) {
  if (in.code != ssot::ErrorCode::Ok || !in.meta.is_diag) {
    return fail(ssot::ErrorCode::Invalid);
  }
  if (!axes || n_axes != 2 || in.meta.n_bonds != 2 || in.meta.n_labels != 2) {
    return fail(ssot::ErrorCode::Invalid);
  }
  const bool keep = axes[0] == 0 && axes[1] == 1;
  const bool swap = axes[0] == 1 && axes[1] == 0;
  if (!keep && !swap) return fail(ssot::ErrorCode::Invalid);

  BlockOwnedResult out = clone_diag_buffer(in);
  if (out.code != ssot::ErrorCode::Ok) return out;
  if (swap) {
    char tmp[16];
    std::memcpy(tmp, out.meta.label_stubs[0], 16);
    std::memcpy(out.meta.label_stubs[0], out.meta.label_stubs[1], 16);
    std::memcpy(out.meta.label_stubs[1], tmp, 16);
    const ssot::BondSpec b0 = out.meta.bonds[0];
    out.meta.bonds[0] = out.meta.bonds[1];
    out.meta.bonds[1] = b0;
  }
  return out;
}

BlockOwnedResult elemwise_diag(const BlockOwnedResult& left,
                                const BlockOwnedResult& right, double sign) {
  if (left.code != ssot::ErrorCode::Ok || right.code != ssot::ErrorCode::Ok ||
      !left.meta.is_diag || !right.meta.is_diag) {
    return fail(ssot::ErrorCode::Invalid);
  }
  if (left.n_sectors != right.n_sectors || left.n_sectors == 0) {
    return fail(ssot::ErrorCode::Invalid);
  }
  for (std::uint64_t i = 0; i < left.n_sectors; ++i) {
    if (left.sectors[i].deg != right.sectors[i].deg ||
        left.sectors[i].u1_qnum != right.sectors[i].u1_qnum) {
      return fail(ssot::ErrorCode::Invalid);
    }
  }
  const std::uint64_t nelem = total_elems(left.sectors, left.n_sectors);
  if (!left.view.buffer.data || !right.view.buffer.data || nelem == 0) {
    return fail(ssot::ErrorCode::Invalid);
  }
  ssot::ArenaLease lease{};
  BlockOwnedResult out = left;
  out.code = own_f64(nelem, true, nullptr, &lease, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  auto* dst = static_cast<double*>(lease.data);
  const auto* L = static_cast<const double*>(left.view.buffer.data);
  const auto* R = static_cast<const double*>(right.view.buffer.data);
  for (std::uint64_t i = 0; i < nelem; ++i) {
    dst[static_cast<std::size_t>(i)] = L[i] + sign * R[i];
  }
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, nelem * sizeof(double)};
  out.code = ssot::ErrorCode::Ok;
  return out;
}

BlockOwnedResult add_diag_owned(const BlockOwnedResult& left,
                                const BlockOwnedResult& right) {
  return elemwise_diag(left, right, 1.0);
}

BlockOwnedResult sub_diag_owned(const BlockOwnedResult& left,
                                const BlockOwnedResult& right) {
  return elemwise_diag(left, right, -1.0);
}

BlockOwnedResult transpose_diag_owned(const BlockOwnedResult& in) {
  if (in.code != ssot::ErrorCode::Ok || !in.meta.is_diag || in.meta.n_bonds != 2) {
    return fail(ssot::ErrorCode::Invalid);
  }
  const std::uint64_t axes[2] = {1, 0};
  return permute_diag_owned(in, axes, 2);
}

BlockOwnedResult dagger_diag_owned(const BlockOwnedResult& in) {
  if (in.meta.dtype != ssot::Dtype::Float64) return fail(ssot::ErrorCode::Dtype);
  return transpose_diag_owned(in);
}

BlockOwnedResult group_basis_diag_owned(const BlockOwnedResult& in) {
  if (in.code != ssot::ErrorCode::Ok || !in.meta.is_diag || !in.view.buffer.data) {
    return fail(ssot::ErrorCode::Invalid);
  }
  if (in.n_sectors == 0 || in.n_sectors > k_block_sector_cap) {
    return fail(ssot::ErrorCode::Invalid);
  }

  std::int64_t qorder[k_block_sector_cap];
  std::uint64_t qdeg[k_block_sector_cap];
  std::uint64_t nq = 0;
  for (std::uint64_t i = 0; i < in.n_sectors; ++i) {
    const std::int64_t q = in.sectors[i].u1_qnum;
    std::uint64_t slot = nq;
    for (std::uint64_t k = 0; k < nq; ++k) {
      if (qorder[k] == q) {
        slot = k;
        break;
      }
    }
    if (slot == nq) {
      qorder[nq] = q;
      qdeg[nq] = 0;
      ++nq;
    }
    qdeg[slot] += in.sectors[i].deg;
  }

  const std::uint64_t nelem = total_elems(in.sectors, in.n_sectors);
  ssot::ArenaLease lease{};
  BlockOwnedResult out = in;
  out.code = own_f64(nelem, true, nullptr, &lease, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  auto* dstp = static_cast<double*>(lease.data);
  const auto* src = static_cast<const double*>(in.view.buffer.data);
  std::uint64_t dst = 0;
  for (std::uint64_t k = 0; k < nq; ++k) {
    std::uint64_t off = 0;
    for (std::uint64_t i = 0; i < in.n_sectors; ++i) {
      const std::uint64_t deg = in.sectors[i].deg;
      if (in.sectors[i].u1_qnum == qorder[k]) {
        for (std::uint64_t j = 0; j < deg; ++j) dstp[dst++] = src[off + j];
      }
      off += deg;
    }
  }
  if (dst != nelem) return fail(ssot::ErrorCode::Internal);

  out.n_sectors = nq;
  for (std::uint64_t k = 0; k < nq; ++k) {
    out.sectors[k].u1_qnum = qorder[k];
    out.sectors[k].deg = qdeg[k];
  }
  for (std::uint64_t k = nq; k < k_block_sector_cap; ++k) out.sectors[k] = {};
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, nelem * sizeof(double)};
  out.code = ssot::ErrorCode::Ok;
  return out;
}

BlockOwnedResult combine_bonds_diag_owned(const BlockOwnedResult& in,
                                         const std::uint64_t* axes,
                                         std::uint64_t n_axes) {
  (void)in;
  (void)axes;
  (void)n_axes;
  return fail(ssot::ErrorCode::Invalid);
}

BlockOwnedResult trace_diag_owned(const BlockOwnedResult& in) {
  if (in.code != ssot::ErrorCode::Ok || !in.meta.is_diag || !in.view.buffer.data) {
    return fail(ssot::ErrorCode::Invalid);
  }
  const std::uint64_t nelem = total_elems(in.sectors, in.n_sectors);
  if (nelem == 0 || in.n_sectors == 0) return fail(ssot::ErrorCode::Invalid);
  const auto* src = static_cast<const double*>(in.view.buffer.data);
  double sum = 0.0;
  for (std::uint64_t i = 0; i < nelem; ++i) sum += src[i];

  BlockOwnedResult out{};
  ssot::ArenaLease lease{};
  out.code = own_f64(1, false, nullptr, &lease, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  *static_cast<double*>(lease.data) = sum;
  out.meta = {};
  out.meta.dtype = ssot::Dtype::Float64;
  out.meta.n_bonds = 0;
  out.meta.n_labels = 0;
  out.meta.rowrank = 0;
  out.meta.is_diag = false;
  out.n_sectors = 0;
  out.sym_kind = in.sym_kind;
  out.view.dtype = ssot::Dtype::Float64;
  out.view.layout.row_major = true;
  out.view.layout = cytnx::ssot::contiguous_rank2(1, 1);
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, sizeof(double)};
  out.code = ssot::ErrorCode::Ok;
  return out;
}

ElemExistsResult elem_exists_diag(const BlockOwnedResult& in, std::uint64_t row,
                                  std::uint64_t col) {
  ElemExistsResult out{ssot::ErrorCode::Invalid, false};
  if (in.code != ssot::ErrorCode::Ok || !in.meta.is_diag || in.meta.n_bonds < 1) {
    return out;
  }
  const std::uint64_t dim = in.meta.bonds[0].dim;
  if (row >= dim || col >= dim) return out;
  out.code = ssot::ErrorCode::Ok;
  out.exists = row == col;
  return out;
}

BlockOwnedResult truncate_diag_owned(const BlockOwnedResult& in,
                                    std::uint64_t keep_dim) {
  if (in.code != ssot::ErrorCode::Ok || !in.meta.is_diag || !in.view.buffer.data ||
      in.meta.n_bonds < 2) {
    return fail(ssot::ErrorCode::Invalid);
  }
  const std::uint64_t dim = in.meta.bonds[0].dim;
  if (keep_dim == 0) return fail(ssot::ErrorCode::Invalid);
  if (keep_dim > dim) return fail(ssot::ErrorCode::Extent);
  if (keep_dim == dim) return clone_diag_buffer(in);

  BlockDiagSector kept[k_block_sector_cap];
  std::uint64_t nkeep = 0;
  std::uint64_t consumed = 0;
  for (std::uint64_t i = 0; i < in.n_sectors && consumed < keep_dim; ++i) {
    const std::uint64_t room = keep_dim - consumed;
    const std::uint64_t deg = in.sectors[i].deg;
    const std::uint64_t take = deg < room ? deg : room;
    if (take == 0) break;
    kept[nkeep].u1_qnum = in.sectors[i].u1_qnum;
    kept[nkeep].deg = take;
    ++nkeep;
    consumed += take;
  }
  if (consumed != keep_dim || nkeep == 0) return fail(ssot::ErrorCode::Extent);

  const auto* src = static_cast<const double*>(in.view.buffer.data);
  ssot::ArenaLease lease{};
  BlockOwnedResult out = in;
  out.code = own_f64(keep_dim, false, src, &lease, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.n_sectors = nkeep;
  for (std::uint64_t k = 0; k < nkeep; ++k) out.sectors[k] = kept[k];
  for (std::uint64_t k = nkeep; k < k_block_sector_cap; ++k) out.sectors[k] = {};
  out.meta.bonds[0].dim = keep_dim;
  out.meta.bonds[1].dim = keep_dim;
  out.view.layout = cytnx::ssot::contiguous_rank2(keep_dim, 1);
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, keep_dim * sizeof(double)};
  out.code = ssot::ErrorCode::Ok;
  return out;
}

}  // namespace unitensor_block_operate
}  // namespace modeling
}  // namespace cytnx
