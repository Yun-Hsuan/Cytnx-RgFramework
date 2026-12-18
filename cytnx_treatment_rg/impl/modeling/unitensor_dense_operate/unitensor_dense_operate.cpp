#include "impl/modeling/unitensor_dense_operate/unitensor_dense_operate.hpp"
#include "impl/modeling/array_diag_operate/array_diag_operate.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include <cstring>
#include <vector>

namespace cytnx {
namespace modeling {
namespace unitensor_dense_operate {
namespace {

bool axes_valid(std::uint64_t rank, const std::uint64_t* axes) {
  if (!axes || rank == 0 || rank > ssot::k_rank_n_cap) return false;
  bool seen[ssot::k_rank_n_cap] = {};
  for (std::uint64_t i = 0; i < rank; ++i) {
    if (axes[i] >= rank || seen[axes[i]]) return false;
    seen[axes[i]] = true;
  }
  return true;
}

ssot::RankNLayout layout_from_meta(const ssot::TensorMeta& m) {
  ssot::RankNLayout L{};
  L.rank = m.n_bonds;
  L.row_major = true;
  L.contiguous = true;
  if (m.n_bonds > ssot::k_rank_n_cap) return L;
  for (std::uint64_t i = 0; i < m.n_bonds; ++i) {
    L.dims[i] = m.bonds[i].dim;
    L.mapper[i] = i;
    L.invmapper[i] = i;
  }
  return L;
}

std::uint64_t product_dims(const ssot::TensorMeta& m) {
  return ssot::dim_product(layout_from_meta(m));
}

ssot::TensorMeta reorder_meta(const ssot::TensorMeta& in,
                              const std::uint64_t* axes) {
  ssot::TensorMeta out = in;
  for (std::uint64_t i = 0; i < in.n_bonds; ++i) {
    out.bonds[i] = in.bonds[axes[i]];
  }
  if (in.n_labels == in.n_bonds) {
    for (std::uint64_t i = 0; i < in.n_labels; ++i) {
      std::memcpy(out.label_stubs[i], in.label_stubs[axes[i]],
                  sizeof(out.label_stubs[i]));
    }
  }
  return out;
}

DenseOwnedResult fail(ssot::ErrorCode code) {
  DenseOwnedResult out{};
  out.code = code;
  out.meta = ssot::TensorMeta{};
  out.view = ssot::DenseBufferView{};
  return out;
}

bool require_f64_buffer(const ssot::TensorMeta& m, const void* data,
                        std::uint64_t nbytes, DenseOwnedResult* out,
                        std::uint64_t* nelem_out) {
  if (m.dtype != ssot::Dtype::Float64) {
    *out = fail(ssot::ErrorCode::Dtype);
    return false;
  }
  if (!data) {
    *out = fail(ssot::ErrorCode::Invalid);
    return false;
  }
  const std::uint64_t nelem = product_dims(m);
  if (nbytes != nelem * sizeof(double)) {
    *out = fail(ssot::ErrorCode::Extent);
    return false;
  }
  *nelem_out = nelem;
  return true;
}

DenseOwnedResult own_copy(const ssot::TensorMeta& meta, const void* data,
                          std::uint64_t nbytes) {
  DenseOwnedResult out{};
  ssot::ArenaLease lease{};
  out.code = conn_modeling_planner::allocate_owned(nbytes, false, &lease, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  if (nbytes > 0 && data != nullptr && lease.data != nullptr) {
    std::memcpy(lease.data, data, static_cast<std::size_t>(nbytes));
  }
  out.meta = meta;
  out.view.dtype = ssot::Dtype::Float64;
  out.view.layout = layout_from_meta(meta);
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, nbytes};
  out.code = ssot::ErrorCode::Ok;
  return out;
}

DenseOwnedResult own_alloc(const ssot::TensorMeta& meta, std::uint64_t nelem) {
  DenseOwnedResult out{};
  const std::uint64_t nbytes = nelem * sizeof(double);
  ssot::ArenaLease lease{};
  out.code = conn_modeling_planner::allocate_owned(nbytes, true, &lease, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.meta = meta;
  out.view.dtype = ssot::Dtype::Float64;
  out.view.layout = layout_from_meta(meta);
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, nbytes};
  out.code = ssot::ErrorCode::Ok;
  return out;
}

}  // namespace

std::uint64_t flattened_dimension(const ssot::TensorMeta& m) {
  return product_dims(m);
}

DenseOwnedResult from_buffer(const ssot::TensorMeta& meta, const void* data,
                             std::uint64_t nbytes) {
  DenseOwnedResult out{};
  std::uint64_t nelem = 0;
  if (!require_f64_buffer(meta, data, nbytes, &out, &nelem)) return out;
  return own_copy(meta, data, nbytes);
}

DenseOwnedResult relabel_owned(const ssot::TensorMeta& in,
                               const char labels[][16], std::uint64_t n) {
  if (!labels || n != in.n_bonds || n > ssot::k_rank_n_cap) {
    return fail(ssot::ErrorCode::Invalid);
  }
  ssot::TensorMeta meta = in;
  meta.n_labels = n;
  for (std::uint64_t i = 0; i < n; ++i) {
    std::memcpy(meta.label_stubs[i], labels[i], sizeof(meta.label_stubs[i]));
    meta.label_stubs[i][15] = '\0';
  }
  // Meta-only: empty keep_alive; caller supplies buffer separately when needed.
  DenseOwnedResult out{};
  out.code = ssot::ErrorCode::Ok;
  out.meta = meta;
  out.view = ssot::DenseBufferView{};
  return out;
}

DenseOwnedResult set_rowrank_owned(const ssot::TensorMeta& in, const void* data,
                                   std::uint64_t nbytes, std::uint64_t rowrank) {
  if (rowrank > in.n_bonds) return fail(ssot::ErrorCode::Invalid);
  DenseOwnedResult out{};
  std::uint64_t nelem = 0;
  if (!require_f64_buffer(in, data, nbytes, &out, &nelem)) return out;
  ssot::TensorMeta meta = in;
  meta.rowrank = rowrank;
  return own_copy(meta, data, nbytes);
}

DenseOwnedResult permute_owned(const ssot::TensorMeta& in_meta, const void* data,
                               std::uint64_t nbytes, const std::uint64_t* axes,
                               std::uint64_t rowrank) {
  DenseOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  out.meta = ssot::TensorMeta{};
  out.view = ssot::DenseBufferView{};

  const std::uint64_t rank = in_meta.n_bonds;
  if (!axes_valid(rank, axes)) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  if (rowrank != k_rowrank_keep && rowrank > rank) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  if (in_meta.dtype != ssot::Dtype::Float64) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  if (!data) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }

  const std::uint64_t nelem = ssot::dim_product(layout_from_meta(in_meta));
  const std::uint64_t expect_bytes = nelem * sizeof(double);
  if (nbytes != expect_bytes) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }

  out.meta = reorder_meta(in_meta, axes);
  if (rowrank != k_rowrank_keep) out.meta.rowrank = rowrank;

  ssot::RankNLayout view_layout = layout_from_meta(out.meta);
  view_layout.contiguous = false;
  for (std::uint64_t i = 0; i < rank; ++i) {
    view_layout.mapper[i] = axes[i];
    view_layout.invmapper[axes[i]] = i;
  }

  ssot::ArenaLease lease{};
  out.code = conn_modeling_planner::allocate_owned(nbytes, false, &lease, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  if (nbytes > 0 && data != nullptr && lease.data != nullptr) {
    std::memcpy(lease.data, data, static_cast<std::size_t>(nbytes));
  }
  out.view.dtype = ssot::Dtype::Float64;
  out.view.layout = view_layout;
  out.view.buffer = ssot::BufferHandle{lease.id, lease.data, static_cast<std::uint64_t>(nbytes)};
  out.code = ssot::ErrorCode::Ok;
  return out;
}

DenseOwnedResult contiguous_owned(const DenseOwnedResult& view) {
  if (view.code != ssot::ErrorCode::Ok) return view;
  if (view.view.layout.contiguous) return view;
  const ssot::RankNLayout& layout = view.view.layout;
  if (!view.view.buffer.data || layout.rank == 0 || layout.rank > ssot::k_rank_n_cap) {
    return fail(ssot::ErrorCode::Invalid);
  }
  const std::uint64_t nelem = ssot::dim_product(layout);
  ssot::OpRequestSpec req{};
  req.dtype_a = ssot::Dtype::Float64;
  req.dtype_b = ssot::Dtype::Float64;
  req.dtype_out = ssot::Dtype::Float64;
  req.layout_a = layout;
  req.layout_b = layout_from_meta(view.meta);
  req.layout_out = req.layout_b;
  req.a = view.view.buffer.data;
  req.b = view.view.buffer.data;
  req.nbytes_out = nelem * sizeof(double);
  req.has_op_kind_seed = true;
  req.op_kind_seed = ssot::OpKind::Permute;
  ssot::ColdPlanResult cold{};
  DenseOwnedResult out = view;
  out.code = conn_modeling_planner::adapt_forward_cold(req, &cold, &out.keep_alive);
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.code = conn_modeling_backend::adapt_forward_hot(cold.req, cold.lease, cold.schedule);
  if (out.code != ssot::ErrorCode::Ok) return out;
  out.view.dtype = ssot::Dtype::Float64;
  out.view.layout = layout_from_meta(view.meta);
  out.view.buffer = ssot::BufferHandle{cold.lease.id, cold.lease.data, cold.lease.nbytes};
  return out;
}

DenseOwnedResult reshape_owned(const ssot::TensorMeta& in, const void* data,
                               std::uint64_t nbytes, const std::uint64_t* new_dims,
                               std::uint64_t new_rank, std::uint64_t rowrank,
                               bool source_contiguous) {
  if (!source_contiguous) return fail(ssot::ErrorCode::Invalid);
  if (!new_dims || new_rank > ssot::k_rank_n_cap || rowrank > new_rank) {
    return fail(ssot::ErrorCode::Invalid);
  }
  DenseOwnedResult out{};
  std::uint64_t nelem = 0;
  if (!require_f64_buffer(in, data, nbytes, &out, &nelem)) return out;

  std::uint64_t product = 1;
  for (std::uint64_t i = 0; i < new_rank; ++i) {
    if (new_dims[i] == 0 && nelem != 0) return fail(ssot::ErrorCode::Extent);
    product *= new_dims[i];
  }
  if (new_rank == 0) product = 1;
  if (product != nelem) return fail(ssot::ErrorCode::Extent);

  ssot::TensorMeta meta = in;
  meta.n_bonds = new_rank;
  meta.rowrank = rowrank;
  meta.is_diag = false;
  meta.n_labels = 0;
  for (std::uint64_t i = 0; i < new_rank; ++i) {
    meta.bonds[i] = {ssot::BondDir::Regular, ssot::SymmetryKind::None,
                     new_dims[i], false};
  }
  return own_copy(meta, data, nbytes);
}

DenseOwnedResult combine_bonds_owned(const ssot::TensorMeta& in, const void* data,
                                     std::uint64_t nbytes,
                                     const std::uint64_t* axes,
                                     std::uint64_t n_axes) {
  if (!axes || n_axes == 0 || n_axes > in.n_bonds) {
    return fail(ssot::ErrorCode::Invalid);
  }
  // Contiguous increasing axis range required (no silent permute).
  const std::uint64_t start = axes[0];
  for (std::uint64_t i = 0; i < n_axes; ++i) {
    if (axes[i] != start + i || axes[i] >= in.n_bonds) {
      return fail(ssot::ErrorCode::Invalid);
    }
  }

  DenseOwnedResult out{};
  std::uint64_t nelem = 0;
  if (!require_f64_buffer(in, data, nbytes, &out, &nelem)) return out;

  std::uint64_t combined = 1;
  for (std::uint64_t i = 0; i < n_axes; ++i) {
    combined *= in.bonds[axes[i]].dim;
  }

  const std::uint64_t new_rank = in.n_bonds - n_axes + 1;
  ssot::TensorMeta meta{};
  meta.rowrank = (in.rowrank <= new_rank) ? in.rowrank : new_rank;
  meta.is_diag = false;
  meta.is_braket_form = in.is_braket_form;
  meta.dtype = in.dtype;
  meta.n_bonds = new_rank;
  meta.n_labels = new_rank;

  std::uint64_t o = 0;
  for (std::uint64_t i = 0; i < start; ++i) {
    meta.bonds[o] = in.bonds[i];
    if (in.n_labels == in.n_bonds) {
      std::memcpy(meta.label_stubs[o], in.label_stubs[i],
                  sizeof(meta.label_stubs[o]));
    } else {
      meta.label_stubs[o][0] = '\0';
    }
    ++o;
  }
  meta.bonds[o] = {ssot::BondDir::Regular, ssot::SymmetryKind::None, combined,
                   false};
  std::memset(meta.label_stubs[o], 0, sizeof(meta.label_stubs[o]));
  std::memcpy(meta.label_stubs[o], "c0", 3);
  ++o;
  for (std::uint64_t i = start + n_axes; i < in.n_bonds; ++i) {
    meta.bonds[o] = in.bonds[i];
    if (in.n_labels == in.n_bonds) {
      std::memcpy(meta.label_stubs[o], in.label_stubs[i],
                  sizeof(meta.label_stubs[o]));
    } else {
      meta.label_stubs[o][0] = '\0';
    }
    ++o;
  }
  return own_copy(meta, data, nbytes);
}

DenseOwnedResult transpose_owned(const ssot::TensorMeta& in, const void* data,
                                 std::uint64_t nbytes) {
  const std::uint64_t rank = in.n_bonds;
  if (rank == 0) return fail(ssot::ErrorCode::Invalid);
  std::uint64_t axes[ssot::k_rank_n_cap];
  for (std::uint64_t i = 0; i < rank; ++i) axes[i] = rank - 1 - i;
  return permute_owned(in, data, nbytes, axes, k_rowrank_keep);
}

DenseOwnedResult dagger_owned(const ssot::TensorMeta& in, const void* data,
                              std::uint64_t nbytes) {
  // Float64: dagger == transpose (no conj).
  return transpose_owned(in, data, nbytes);
}

DenseOwnedResult conj_owned(const ssot::TensorMeta& in, const void* data,
                            std::uint64_t nbytes) {
  // Float64: conj == copy.
  DenseOwnedResult out{};
  std::uint64_t nelem = 0;
  if (!require_f64_buffer(in, data, nbytes, &out, &nelem)) return out;
  return own_copy(in, data, nbytes);
}

DenseOwnedResult trace_owned(const ssot::TensorMeta& in, const void* data,
                             std::uint64_t nbytes, std::uint64_t ax0,
                             std::uint64_t ax1) {
  const std::uint64_t rank = in.n_bonds;
  if (rank < 2 || ax0 >= rank || ax1 >= rank || ax0 == ax1) {
    return fail(ssot::ErrorCode::Invalid);
  }
  if (in.bonds[ax0].dim != in.bonds[ax1].dim) {
    return fail(ssot::ErrorCode::Extent);
  }

  DenseOwnedResult chk{};
  std::uint64_t nelem = 0;
  if (!require_f64_buffer(in, data, nbytes, &chk, &nelem)) return chk;

  const std::uint64_t D = in.bonds[ax0].dim;
  std::uint64_t shape[ssot::k_rank_n_cap];
  std::uint64_t stride[ssot::k_rank_n_cap];
  for (std::uint64_t i = 0; i < rank; ++i) shape[i] = in.bonds[i].dim;
  stride[rank - 1] = 1;
  for (std::int64_t i = static_cast<std::int64_t>(rank) - 2; i >= 0; --i) {
    stride[i] = stride[i + 1] * shape[i + 1];
  }

  const std::uint64_t out_rank = rank - 2;
  ssot::TensorMeta meta{};
  meta.rowrank = (in.rowrank <= out_rank) ? in.rowrank : out_rank;
  meta.is_diag = false;
  meta.is_braket_form = in.is_braket_form;
  meta.dtype = in.dtype;
  meta.n_bonds = out_rank;
  meta.n_labels = 0;
  std::uint64_t keep[ssot::k_rank_n_cap];
  std::uint64_t nk = 0;
  for (std::uint64_t i = 0; i < rank; ++i) {
    if (i == ax0 || i == ax1) continue;
    keep[nk] = i;
    meta.bonds[nk] = in.bonds[i];
    ++nk;
  }

  std::uint64_t out_nelem = 1;
  for (std::uint64_t i = 0; i < out_rank; ++i) out_nelem *= meta.bonds[i].dim;
  if (out_rank == 0) out_nelem = 1;

  DenseOwnedResult out = own_alloc(meta, out_nelem);
  auto* dst = static_cast<double*>(
      const_cast<void*>(static_cast<const void*>(out.view.buffer.data)));
  const auto* src = static_cast<const double*>(data);

  if (out_rank == 0) {
    double s = 0.0;
    for (std::uint64_t d = 0; d < D; ++d) {
      s += src[d * stride[ax0] + d * stride[ax1]];
    }
    dst[0] = s;
    out.code = ssot::ErrorCode::Ok;
    return out;
  }

  std::uint64_t out_shape[ssot::k_rank_n_cap];
  std::uint64_t out_stride[ssot::k_rank_n_cap];
  for (std::uint64_t i = 0; i < out_rank; ++i) out_shape[i] = meta.bonds[i].dim;
  out_stride[out_rank - 1] = 1;
  for (std::int64_t i = static_cast<std::int64_t>(out_rank) - 2; i >= 0; --i) {
    out_stride[i] = out_stride[i + 1] * out_shape[i + 1];
  }

  for (std::uint64_t oi = 0; oi < out_nelem; ++oi) {
    std::uint64_t rem = oi;
    std::uint64_t coords[ssot::k_rank_n_cap] = {};
    for (std::uint64_t a = 0; a < out_rank; ++a) {
      coords[a] = rem / out_stride[a];
      rem %= out_stride[a];
    }
    double s = 0.0;
    for (std::uint64_t d = 0; d < D; ++d) {
      std::uint64_t idx = 0;
      std::uint64_t k = 0;
      for (std::uint64_t a = 0; a < rank; ++a) {
        std::uint64_t c = 0;
        if (a == ax0 || a == ax1) {
          c = d;
        } else {
          c = coords[k++];
        }
        idx += c * stride[a];
      }
      s += src[idx];
    }
    dst[oi] = s;
  }
  out.code = ssot::ErrorCode::Ok;
  return out;
}

DenseOwnedResult mul_scalar_owned(const ssot::TensorMeta& in, const void* data,
                                  std::uint64_t nbytes, double alpha) {
  DenseOwnedResult out{};
  std::uint64_t nelem = 0;
  if (!require_f64_buffer(in, data, nbytes, &out, &nelem)) return out;
  out = own_alloc(in, nelem);
  const auto* src = static_cast<const double*>(data);
  auto* dst = static_cast<double*>(
      const_cast<void*>(static_cast<const void*>(out.view.buffer.data)));
  for (std::uint64_t i = 0; i < nelem; ++i) dst[i] = src[i] * alpha;
  out.code = ssot::ErrorCode::Ok;
  return out;
}

DenseOwnedResult add_same_owned(const ssot::TensorMeta& in, const void* a,
                                std::uint64_t a_nbytes, const void* b,
                                std::uint64_t b_nbytes) {
  DenseOwnedResult out{};
  std::uint64_t nelem = 0;
  if (!require_f64_buffer(in, a, a_nbytes, &out, &nelem)) return out;
  if (!b) return fail(ssot::ErrorCode::Invalid);
  if (b_nbytes != a_nbytes) return fail(ssot::ErrorCode::Extent);
  out = own_alloc(in, nelem);
  const auto* sa = static_cast<const double*>(a);
  const auto* sb = static_cast<const double*>(b);
  auto* dst = static_cast<double*>(
      const_cast<void*>(static_cast<const void*>(out.view.buffer.data)));
  for (std::uint64_t i = 0; i < nelem; ++i) dst[i] = sa[i] + sb[i];
  out.code = ssot::ErrorCode::Ok;
  return out;
}

DenseOwnedResult to_dense_from_diag_owned(const ssot::TensorMeta& in,
                                          const void* data,
                                          std::uint64_t nbytes) {
  if (!in.is_diag) return fail(ssot::ErrorCode::Invalid);
  if (in.dtype != ssot::Dtype::Float64) return fail(ssot::ErrorCode::Dtype);
  if (!data) return fail(ssot::ErrorCode::Invalid);

  std::uint64_t N = 0;
  if (in.n_bonds == 2 && in.bonds[0].dim == in.bonds[1].dim) {
    N = in.bonds[0].dim;
  } else if (in.n_bonds == 1) {
    N = in.bonds[0].dim;
  } else {
    return fail(ssot::ErrorCode::Invalid);
  }
  if (nbytes != N * sizeof(double)) return fail(ssot::ErrorCode::Extent);

  ssot::TensorMeta meta{};
  meta.rowrank = 1;
  meta.is_diag = false;
  meta.is_braket_form = in.is_braket_form;
  meta.dtype = ssot::Dtype::Float64;
  meta.n_bonds = 2;
  meta.bonds[0] = {ssot::BondDir::Regular, ssot::SymmetryKind::None, N, false};
  meta.bonds[1] = {ssot::BondDir::Regular, ssot::SymmetryKind::None, N, false};
  meta.n_labels = 0;

  DenseOwnedResult out = own_alloc(meta, N * N);
  const auto* src = static_cast<const double*>(data);
  auto* dst = static_cast<double*>(
      const_cast<void*>(static_cast<const void*>(out.view.buffer.data)));
  for (std::uint64_t i = 0; i < N; ++i) dst[i * N + i] = src[i];
  out.code = ssot::ErrorCode::Ok;
  return out;
}

namespace {

bool diag_len(const ssot::TensorMeta& in, std::uint64_t* n) {
  if (!in.is_diag || n == nullptr) return false;
  if (in.n_bonds == 2 && in.bonds[0].dim == in.bonds[1].dim && in.bonds[0].dim > 0) {
    *n = in.bonds[0].dim;
    return true;
  }
  if (in.n_bonds == 1 && in.bonds[0].dim > 0) {
    *n = in.bonds[0].dim;
    return true;
  }
  return false;
}

}  // namespace

DenseOwnedResult clone_owned(const ssot::TensorMeta& in, const void* data,
                             std::uint64_t nbytes) {
  if (in.dtype != ssot::Dtype::Float64) return fail(ssot::ErrorCode::Dtype);
  if (!data || nbytes == 0 || (nbytes % sizeof(double)) != 0) {
    return fail(ssot::ErrorCode::Invalid);
  }
  return own_copy(in, data, nbytes);
}

double item_scalar(const ssot::TensorMeta& meta, const void* data,
                   std::uint64_t nbytes, ssot::ErrorCode* code) {
  if (meta.n_bonds != 0) {
    if (code) *code = ssot::ErrorCode::Invalid;
    return 0.0;
  }
  if (meta.dtype != ssot::Dtype::Float64) {
    if (code) *code = ssot::ErrorCode::Dtype;
    return 0.0;
  }
  if (!data || nbytes < sizeof(double)) {
    if (code) *code = ssot::ErrorCode::Invalid;
    return 0.0;
  }
  if (code) *code = ssot::ErrorCode::Ok;
  return *static_cast<const double*>(data);
}

DenseOwnedResult put_block_owned(const ssot::TensorMeta& in, const void* data,
                                 std::uint64_t nbytes, const void* block,
                                 std::uint64_t block_nbytes) {
  if (in.dtype != ssot::Dtype::Float64) return fail(ssot::ErrorCode::Dtype);
  std::uint64_t n = 0;
  if (in.n_bonds != 2 || !diag_len(in, &n)) return fail(ssot::ErrorCode::Invalid);
  if (!data || !block) return fail(ssot::ErrorCode::Invalid);
  if (nbytes != n * sizeof(double) || block_nbytes != n * sizeof(double)) {
    return fail(ssot::ErrorCode::Extent);
  }
  DenseOwnedResult out = own_copy(in, block, block_nbytes);
  out.meta.is_diag = true;
  out.code = ssot::ErrorCode::Ok;
  return out;
}

DenseOwnedResult normalize_diag_owned(const ssot::TensorMeta& in, const void* data,
                                      std::uint64_t nbytes) {
  if (in.dtype != ssot::Dtype::Float64) return fail(ssot::ErrorCode::Dtype);
  std::uint64_t n = 0;
  if (!diag_len(in, &n)) return fail(ssot::ErrorCode::Invalid);
  if (!data || nbytes != n * sizeof(double)) return fail(ssot::ErrorCode::Invalid);
  DenseOwnedResult out = own_copy(in, data, nbytes);
  auto* s = static_cast<double*>(
      const_cast<void*>(static_cast<const void*>(out.view.buffer.data)));
  const ssot::ErrorCode rc = normalize_diag(s, static_cast<std::size_t>(n));
  if (rc != ssot::ErrorCode::Ok) return fail(rc);
  out.meta.is_diag = true;
  out.code = ssot::ErrorCode::Ok;
  return out;
}

DenseOwnedResult diag_inv_owned(const ssot::TensorMeta& in, const void* data,
                                std::uint64_t nbytes, double eps) {
  if (in.dtype != ssot::Dtype::Float64) return fail(ssot::ErrorCode::Dtype);
  std::uint64_t n = 0;
  if (!diag_len(in, &n)) return fail(ssot::ErrorCode::Invalid);
  if (!data || nbytes != n * sizeof(double)) return fail(ssot::ErrorCode::Invalid);
  DenseOwnedResult out = own_copy(in, data, nbytes);
  auto* s = static_cast<double*>(
      const_cast<void*>(static_cast<const void*>(out.view.buffer.data)));
  const ssot::ErrorCode rc = diag_inv(s, static_cast<std::size_t>(n), eps);
  if (rc != ssot::ErrorCode::Ok) return fail(rc);
  out.meta.is_diag = true;
  out.code = ssot::ErrorCode::Ok;
  return out;
}

DenseOwnedResult truncate_owned_stub(const ssot::TensorMeta& /*in*/,
                                     const void* /*data*/,
                                     std::uint64_t /*nbytes*/) {
  // Full Dense truncate deferred to P3/P5; explicit Invalid stub.
  return fail(ssot::ErrorCode::Invalid);
}

}  // namespace unitensor_dense_operate
}  // namespace modeling
}  // namespace cytnx
