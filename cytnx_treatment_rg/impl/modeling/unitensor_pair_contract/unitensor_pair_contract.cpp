#include "impl/modeling/unitensor_pair_contract/unitensor_pair_contract.hpp"
#include "impl/modeling/unitensor_dense_operate/unitensor_dense_operate.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include <cstring>
#include <vector>

namespace cytnx {
namespace modeling {
namespace unitensor_pair_contract {
namespace {

constexpr std::uint64_t k_rank_cap = ssot::k_rank_n_cap;

struct KeepBundle {
  std::vector<double> a_g;
  std::vector<double> b_g;
  std::shared_ptr<void> arena;
};

bool label_eq(const char* a, const char* b) {
  return std::strncmp(a, b, 16) == 0;
}

void stamp_diag_labels(const ssot::TensorMeta& src, ssot::TensorMeta* dst) {
  dst->n_labels = src.n_labels;
  dst->rowrank = src.rowrank;
  const std::uint64_t n = src.n_labels < ssot::k_rank_n_cap
                              ? src.n_labels
                              : ssot::k_rank_n_cap;
  for (std::uint64_t i = 0; i < n; ++i) {
    std::memcpy(dst->label_stubs[i], src.label_stubs[i], 16);
  }
}

std::uint64_t nelem_of(const ssot::TensorMeta& m) {
  if (m.n_bonds == 0) return 1;
  std::uint64_t n = 1;
  for (std::uint64_t i = 0; i < m.n_bonds; ++i) n *= m.bonds[i].dim;
  return n;
}

std::uint64_t flat_index(const std::uint64_t* idx, const std::uint64_t* shape,
                         std::uint64_t rank) {
  std::uint64_t off = 0;
  std::uint64_t stride = 1;
  for (std::uint64_t d = rank; d > 0; --d) {
    const std::uint64_t ax = d - 1;
    off += idx[ax] * stride;
    stride *= shape[ax];
  }
  return off;
}

void gather_by_axes(const double* src, const std::uint64_t* shape,
                    std::uint64_t rank, const std::uint64_t* axis_order,
                    std::uint64_t n_order, double* dst) {
  if (n_order == 0) {
    dst[0] = src[0];
    return;
  }
  std::uint64_t out_shape[k_rank_cap];
  for (std::uint64_t i = 0; i < n_order; ++i) {
    out_shape[i] = shape[axis_order[i]];
  }
  std::uint64_t total = 1;
  for (std::uint64_t i = 0; i < n_order; ++i) total *= out_shape[i];

  for (std::uint64_t t = 0; t < total; ++t) {
    std::uint64_t tmp = t;
    std::uint64_t out_idx[k_rank_cap] = {};
    for (std::uint64_t d = n_order; d > 0; --d) {
      const std::uint64_t ax = d - 1;
      out_idx[ax] = tmp % out_shape[ax];
      tmp /= out_shape[ax];
    }
    std::uint64_t src_idx[k_rank_cap] = {};
    for (std::uint64_t i = 0; i < n_order; ++i) {
      src_idx[axis_order[i]] = out_idx[i];
    }
    // Axes not in order must be rank==n_order for full gather.
    dst[t] = src[flat_index(src_idx, shape, rank)];
  }
}

ContractOwnedResult run_gemm_contract(ssot::TensorMeta out_meta,
                                      std::shared_ptr<KeepBundle> keep, std::uint64_t m,
                                      std::uint64_t k, std::uint64_t n) {
  ContractOwnedResult out{};
  out.meta = out_meta;
  out.keep_alive = keep;

  ssot::OpRequestSpec req{};
  req.dtype_a = ssot::Dtype::Float64;
  req.dtype_b = ssot::Dtype::Float64;
  req.dtype_out = ssot::Dtype::Float64;
  req.layout_a = cytnx::ssot::contiguous_rank2(m, k);
  req.layout_a.row_major = true;
  req.layout_b = cytnx::ssot::contiguous_rank2(k, n);
  req.layout_b.row_major = true;
  req.layout_out = cytnx::ssot::contiguous_rank2(m, n);
  req.layout_out.row_major = true;
  req.a = keep->a_g.data();
  req.b = keep->b_g.data();
  req.nbytes_out = m * n * sizeof(double);
  req.has_op_kind_seed = true;
  req.op_kind_seed = ssot::OpKind::Contract;

  ssot::ColdPlanResult cold{};
  out.code =
      conn_modeling_planner::adapt_forward_cold(req, &cold, &keep->arena);
  if (out.code != ssot::ErrorCode::Ok) return out;

  cold.schedule.op_kind = ssot::OpKind::Contract;
  cold.schedule.alpha = 1.0;
  cold.schedule.beta = 0.0;
  cold.schedule.use_blas = true;

  out.view.dtype = ssot::Dtype::Float64;
  out.view.layout = req.layout_out;
  out.view.buffer =
      ssot::BufferHandle{cold.lease.id, cold.lease.data, cold.lease.nbytes};

  if (m == 0 || n == 0 || k == 0) {
    out.code = ssot::ErrorCode::Ok;
    return out;
  }
  out.code = conn_modeling_backend::adapt_forward_hot(cold.req, cold.lease,
                                                     cold.schedule);
  return out;
}

}  // namespace

ContractOwnedResult contract_pair_owned(
    const ssot::TensorMeta& a_meta, const void* a, std::uint64_t a_nbytes,
    const ssot::TensorMeta& b_meta, const void* b, std::uint64_t b_nbytes) {
  ContractOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  out.meta = ssot::TensorMeta{};
  out.view = ssot::DenseBufferView{};

  if (a_meta.dtype != ssot::Dtype::Float64 ||
      b_meta.dtype != ssot::Dtype::Float64) {
    out.code = ssot::ErrorCode::Dtype;
    return out;
  }
  if (a_meta.is_diag || b_meta.is_diag) {
    ssot::TensorMeta a_m = a_meta;
    ssot::TensorMeta b_m = b_meta;
    const void* a_use = a;
    const void* b_use = b;
    std::uint64_t a_nb = a_nbytes;
    std::uint64_t b_nb = b_nbytes;
    unitensor_dense_operate::DenseOwnedResult a_exp{};
    unitensor_dense_operate::DenseOwnedResult b_exp{};
    if (a_meta.is_diag) {
      a_exp = unitensor_dense_operate::to_dense_from_diag_owned(a_meta, a, a_nbytes);
      if (a_exp.code != ssot::ErrorCode::Ok) {
        out.code = a_exp.code;
        return out;
      }
      stamp_diag_labels(a_meta, &a_exp.meta);
      a_m = a_exp.meta;
      a_use = a_exp.view.buffer.data;
      a_nb = a_exp.view.buffer.nbytes;
    }
    if (b_meta.is_diag) {
      b_exp = unitensor_dense_operate::to_dense_from_diag_owned(b_meta, b, b_nbytes);
      if (b_exp.code != ssot::ErrorCode::Ok) {
        out.code = b_exp.code;
        return out;
      }
      stamp_diag_labels(b_meta, &b_exp.meta);
      b_m = b_exp.meta;
      b_use = b_exp.view.buffer.data;
      b_nb = b_exp.view.buffer.nbytes;
    }
    return contract_pair_owned(a_m, a_use, a_nb, b_m, b_use, b_nb);
  }
  if (!a || !b) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  if (a_meta.n_bonds > k_rank_cap || b_meta.n_bonds > k_rank_cap) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }

  const std::uint64_t a_n = nelem_of(a_meta);
  const std::uint64_t b_n = nelem_of(b_meta);
  if (a_nbytes != a_n * sizeof(double) || b_nbytes != b_n * sizeof(double)) {
    out.code = ssot::ErrorCode::Extent;
    return out;
  }

  const double* a_ptr = static_cast<const double*>(a);
  const double* b_ptr = static_cast<const double*>(b);
  auto keep = std::make_shared<KeepBundle>();

  // Rank-0 scalar physics (C2): no label match required.
  if (a_meta.n_bonds == 0 && b_meta.n_bonds == 0) {
    keep->a_g = {a_ptr[0]};
    keep->b_g = {b_ptr[0]};
    ssot::TensorMeta meta{};
    meta.dtype = ssot::Dtype::Float64;
    meta.n_bonds = 0;
    meta.n_labels = 0;
    meta.rowrank = 0;
    return run_gemm_contract(meta, keep, 1, 1, 1);
  }
  if (a_meta.n_bonds == 0) {
    keep->a_g = {a_ptr[0]};
    keep->b_g.assign(b_ptr, b_ptr + b_n);
    // (1x1) * (1 x nelem)
    return run_gemm_contract(b_meta, keep, 1, 1, b_n);
  }
  if (b_meta.n_bonds == 0) {
    keep->a_g.assign(a_ptr, a_ptr + a_n);
    keep->b_g = {b_ptr[0]};
    // (nelem x 1) * (1x1)
    return run_gemm_contract(a_meta, keep, a_n, 1, 1);
  }

  if (a_meta.n_labels != a_meta.n_bonds || b_meta.n_labels != b_meta.n_bonds) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }

  bool a_contract[k_rank_cap] = {};
  bool b_contract[k_rank_cap] = {};
  std::uint64_t a_c_axes[k_rank_cap];
  std::uint64_t b_c_axes[k_rank_cap];
  std::uint64_t n_c = 0;

  for (std::uint64_t i = 0; i < a_meta.n_bonds; ++i) {
    for (std::uint64_t j = 0; j < b_meta.n_bonds; ++j) {
      if (b_contract[j]) continue;
      if (!label_eq(a_meta.label_stubs[i], b_meta.label_stubs[j])) continue;
      if (a_meta.bonds[i].dim != b_meta.bonds[j].dim) {
        out.code = ssot::ErrorCode::Extent;
        return out;
      }
      a_contract[i] = true;
      b_contract[j] = true;
      a_c_axes[n_c] = i;
      b_c_axes[n_c] = j;
      ++n_c;
      break;
    }
  }
  if (n_c == 0) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }

  std::uint64_t a_free[k_rank_cap];
  std::uint64_t b_free[k_rank_cap];
  std::uint64_t n_af = 0;
  std::uint64_t n_bf = 0;
  for (std::uint64_t i = 0; i < a_meta.n_bonds; ++i) {
    if (!a_contract[i]) a_free[n_af++] = i;
  }
  for (std::uint64_t j = 0; j < b_meta.n_bonds; ++j) {
    if (!b_contract[j]) b_free[n_bf++] = j;
  }

  std::uint64_t a_shape[k_rank_cap];
  std::uint64_t b_shape[k_rank_cap];
  for (std::uint64_t i = 0; i < a_meta.n_bonds; ++i) {
    a_shape[i] = a_meta.bonds[i].dim;
  }
  for (std::uint64_t j = 0; j < b_meta.n_bonds; ++j) {
    b_shape[j] = b_meta.bonds[j].dim;
  }

  std::uint64_t a_order[k_rank_cap];
  std::uint64_t b_order[k_rank_cap];
  std::uint64_t n_ao = 0;
  std::uint64_t n_bo = 0;
  for (std::uint64_t i = 0; i < n_af; ++i) a_order[n_ao++] = a_free[i];
  for (std::uint64_t i = 0; i < n_c; ++i) a_order[n_ao++] = a_c_axes[i];
  for (std::uint64_t i = 0; i < n_c; ++i) b_order[n_bo++] = b_c_axes[i];
  for (std::uint64_t i = 0; i < n_bf; ++i) b_order[n_bo++] = b_free[i];

  std::uint64_t m = 1;
  std::uint64_t k = 1;
  std::uint64_t n = 1;
  for (std::uint64_t i = 0; i < n_af; ++i) m *= a_meta.bonds[a_free[i]].dim;
  for (std::uint64_t i = 0; i < n_c; ++i) k *= a_meta.bonds[a_c_axes[i]].dim;
  for (std::uint64_t i = 0; i < n_bf; ++i) n *= b_meta.bonds[b_free[i]].dim;

  keep->a_g.resize(m * k);
  keep->b_g.resize(k * n);
  gather_by_axes(a_ptr, a_shape, a_meta.n_bonds, a_order, n_ao,
                 keep->a_g.data());
  gather_by_axes(b_ptr, b_shape, b_meta.n_bonds, b_order, n_bo,
                 keep->b_g.data());

  ssot::TensorMeta meta{};
  meta.dtype = ssot::Dtype::Float64;
  meta.is_diag = false;
  meta.is_braket_form = false;
  meta.n_bonds = n_af + n_bf;
  meta.n_labels = meta.n_bonds;
  meta.rowrank = n_af;
  for (std::uint64_t i = 0; i < n_af; ++i) {
    meta.bonds[i] = a_meta.bonds[a_free[i]];
    std::memcpy(meta.label_stubs[i], a_meta.label_stubs[a_free[i]], 16);
  }
  for (std::uint64_t i = 0; i < n_bf; ++i) {
    meta.bonds[n_af + i] = b_meta.bonds[b_free[i]];
    std::memcpy(meta.label_stubs[n_af + i], b_meta.label_stubs[b_free[i]], 16);
  }

  return run_gemm_contract(meta, keep, m, k, n);
}

ContractOwnedResult contract_chain_owned(const ssot::TensorMeta* metas,
                                         const void* const* datas,
                                         const std::uint64_t* nbytes,
                                         std::uint64_t n_tensors) {
  ContractOwnedResult out{};
  out.code = ssot::ErrorCode::Invalid;
  out.meta = ssot::TensorMeta{};
  out.view = ssot::DenseBufferView{};
  if (!metas || !datas || !nbytes || n_tensors < 2) {
    out.code = ssot::ErrorCode::Invalid;
    return out;
  }
  for (std::uint64_t i = 0; i < n_tensors; ++i) {
    if (!datas[i]) {
      out.code = ssot::ErrorCode::Invalid;
      return out;
    }
  }

  out = contract_pair_owned(metas[0], datas[0], nbytes[0], metas[1], datas[1],
                            nbytes[1]);
  if (out.code != ssot::ErrorCode::Ok) return out;

  for (std::uint64_t i = 2; i < n_tensors; ++i) {
    out = contract_pair_owned(out.meta, out.view.buffer.data,
                              out.view.buffer.nbytes, metas[i], datas[i],
                              nbytes[i]);
    if (out.code != ssot::ErrorCode::Ok) return out;
  }
  return out;
}

}  // namespace unitensor_pair_contract
}  // namespace modeling
}  // namespace cytnx
