#include "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
#include "impl/modeling/array_gemm_operate/array_gemm_operate.hpp"
#include "impl/modeling/array_det_operate/array_det_operate.hpp"
#include "impl/modeling/array_kron_operate/array_kron_operate.hpp"
#include "impl/modeling/array_invm_operate/array_invm_operate.hpp"
#include "impl/modeling/array_fill_operate/array_fill_operate.hpp"
#include "impl/modeling/array_svd_operate/array_svd_operate.hpp"
#include "impl/modeling/array_gesvd_operate/array_gesvd_operate.hpp"
#include "impl/modeling/array_qr_operate/array_qr_operate.hpp"
#include "impl/modeling/array_eigh_operate/array_eigh_operate.hpp"
#include "impl/modeling/array_eig_operate/array_eig_operate.hpp"
#include "impl/modeling/array_lstsq_operate/array_lstsq_operate.hpp"
#include "impl/modeling/array_exph_operate/array_exph_operate.hpp"
#include "impl/modeling/array_algo_arrange/array_algo_arrange.hpp"
#include "impl/modeling/unitensor_pair_contract/unitensor_pair_contract.hpp"
#include "impl/modeling/unitensor_block_operate/unitensor_block_operate.hpp"
#include "impl/modeling/unitensor_fermion_operate/unitensor_fermion_operate.hpp"
#include <cstring>

namespace cytnx {
namespace conn_presentation_modeling {

MatmulWire adapt_forward_matmul(ssot::Dtype dtype_a, ssot::Dtype dtype_b,
                                const ssot::RankNLayout& layout_a,
                                const ssot::RankNLayout& layout_b, const void* a,
                                const void* b) {
  ssot::OpRequestSpec req{};
  req.dtype_a = dtype_a;
  req.dtype_b = dtype_b;
  req.layout_a = layout_a;
  req.layout_b = layout_b;
  req.a = a;
  req.b = b;
  req.out = nullptr;
  modeling::MatmulOwnedResult owned = modeling::matmul_owned(req);
  MatmulWire wire{};
  wire.code = owned.code;
  wire.dtype = owned.view.dtype;
  wire.layout = owned.view.layout;
  wire.data = owned.view.buffer.data;
  wire.nbytes = owned.view.buffer.nbytes;
  wire.keep_alive = owned.keep_alive;
  return wire;
}

namespace {

MatmulWire pack_view(ssot::ErrorCode code, const ssot::DenseBufferView& view,
                     std::shared_ptr<void> keep) {
  MatmulWire wire{};
  wire.code = code;
  wire.dtype = view.dtype;
  wire.layout = view.layout;
  wire.data = view.buffer.data;
  wire.nbytes = view.buffer.nbytes;
  wire.keep_alive = std::move(keep);
  return wire;
}

ssot::OpRequestSpec make_req(ssot::Dtype dtype_a, ssot::Dtype dtype_b,
                             const ssot::RankNLayout& layout_a,
                             const ssot::RankNLayout& layout_b, const void* a,
                             const void* b) {
  ssot::OpRequestSpec req{};
  req.dtype_a = dtype_a;
  req.dtype_b = dtype_b;
  req.layout_a = layout_a;
  req.layout_b = layout_b;
  req.a = a;
  req.b = b;
  req.out = nullptr;
  return req;
}

}  // namespace

MatmulWire adapt_forward_gemm(ssot::Dtype dtype_a, ssot::Dtype dtype_b,
                              const ssot::RankNLayout& layout_a,
                              const ssot::RankNLayout& layout_b, const void* a,
                              const void* b, double alpha, double beta) {
  modeling::GemmOwnedResult owned =
      modeling::gemm_owned(make_req(dtype_a, dtype_b, layout_a, layout_b, a, b),
                           alpha, beta);
  return pack_view(owned.code, owned.view, owned.keep_alive);
}

MatmulWire adapt_forward_det(ssot::Dtype dtype, const ssot::RankNLayout& layout,
                             const void* a) {
  modeling::DetOwnedResult owned =
      modeling::det_owned(make_req(dtype, dtype, layout, layout, a, a));
  return pack_view(owned.code, owned.view, owned.keep_alive);
}

MatmulWire adapt_forward_kron(ssot::Dtype dtype_a, ssot::Dtype dtype_b,
                              const ssot::RankNLayout& layout_a,
                              const ssot::RankNLayout& layout_b, const void* a,
                              const void* b) {
  modeling::KronOwnedResult owned =
      modeling::kron_owned(make_req(dtype_a, dtype_b, layout_a, layout_b, a, b));
  return pack_view(owned.code, owned.view, owned.keep_alive);
}

MatmulWire adapt_forward_invm(ssot::Dtype dtype, const ssot::RankNLayout& layout,
                              const void* a) {
  modeling::InvmOwnedResult owned =
      modeling::invm_owned(make_req(dtype, dtype, layout, layout, a, a));
  return pack_view(owned.code, owned.view, owned.keep_alive);
}

ssot::ErrorCode adapt_forward_invm_inplace(ssot::Dtype dtype, const ssot::RankNLayout& layout,
                                           void* a) {
  if (a == nullptr) return ssot::ErrorCode::Invalid;
  modeling::InvmOwnedResult owned =
      modeling::invm_owned(make_req(dtype, dtype, layout, layout, a, a));
  if (owned.code != ssot::ErrorCode::Ok) return owned.code;
  if (owned.view.buffer.data == nullptr || owned.view.buffer.nbytes == 0) {
    return ssot::ErrorCode::Invalid;
  }
  std::memcpy(a, owned.view.buffer.data, static_cast<std::size_t>(owned.view.buffer.nbytes));
  return ssot::ErrorCode::Ok;
}

ssot::ErrorCode adapt_forward_eye(ssot::Dtype dtype, void* out, std::uint64_t n) {
  return modeling::eye(dtype, out, n);
}

ssot::ErrorCode adapt_forward_ones(ssot::Dtype dtype, void* out, std::uint64_t n) {
  return modeling::ones(dtype, out, n);
}

ssot::ErrorCode adapt_forward_normal(ssot::Dtype dtype, void* out, std::uint64_t n,
                                     double mean, double stddev, std::uint64_t seed) {
  return modeling::normal(dtype, out, n, mean, stddev, seed);
}

ssot::ErrorCode adapt_forward_uniform(ssot::Dtype dtype, void* out, std::uint64_t n,
                                      double low, double high, unsigned int seed) {
  return modeling::uniform_(dtype, out, n, low, high, seed);
}

namespace {
ArrangeWire pack_arrange(const modeling::array_algo_arrange::HostBuf& buf) {
  ArrangeWire wire{};
  wire.code = buf.code;
  wire.data = buf.data;
  wire.rows = buf.rows;
  wire.cols = buf.cols;
  return wire;
}
}  // namespace

ArrangeWire adapt_forward_sort(const double* a, std::uint64_t rank, const std::uint64_t* shape) {
  return pack_arrange(modeling::array_algo_arrange::sort_last_f64(a, rank, shape));
}

ArrangeWire adapt_forward_concatenate(const double* a, std::uint64_t rank_a, std::uint64_t na,
                                      const double* b, std::uint64_t rank_b, std::uint64_t nb) {
  return pack_arrange(modeling::array_algo_arrange::concatenate_1d_f64(a, rank_a, na, b, rank_b, nb));
}

ArrangeWire adapt_forward_vstack(const double* a, std::uint64_t rows_a, std::uint64_t cols_a,
                                 const double* b, std::uint64_t rows_b, std::uint64_t cols_b) {
  return pack_arrange(modeling::array_algo_arrange::vstack_f64(a, rows_a, cols_a, b, rows_b, cols_b));
}

ArrangeWire adapt_forward_hstack(const double* a, std::uint64_t rows_a, std::uint64_t cols_a,
                                 const double* b, std::uint64_t rows_b, std::uint64_t cols_b) {
  return pack_arrange(modeling::array_algo_arrange::hstack_f64(a, rows_a, cols_a, b, rows_b, cols_b));
}

ContractWire adapt_forward_contract_pair(const ssot::TensorMeta& a_meta, const void* a,
                                         std::uint64_t a_nbytes, const ssot::TensorMeta& b_meta,
                                         const void* b, std::uint64_t b_nbytes) {
  const auto owned = modeling::unitensor_pair_contract::contract_pair_owned(
      a_meta, a, a_nbytes, b_meta, b, b_nbytes);
  ContractWire wire{};
  wire.code = owned.code;
  wire.dtype = owned.view.dtype;
  wire.meta = owned.meta;
  wire.data = owned.view.buffer.data;
  wire.nbytes = owned.view.buffer.nbytes;
  wire.keep_alive = owned.keep_alive;
  return wire;
}

namespace {

modeling::unitensor_block_operate::BlockOwnedResult pack_block(const BlockPack& pack) {
  using modeling::unitensor_block_operate::BlockDiagSector;
  using modeling::unitensor_block_operate::init_diag_u1_owned;
  using modeling::unitensor_block_operate::put_sector_fill_owned;
  std::vector<BlockDiagSector> sectors(pack.qnums.size());
  for (std::size_t i = 0; i < pack.qnums.size(); ++i) {
    sectors[i].u1_qnum = pack.qnums[i];
    sectors[i].deg = i < pack.degs.size() ? pack.degs[i] : 1;
  }
  char a[16] = {};
  char b[16] = {};
  if (!pack.labels.empty()) std::strncpy(a, pack.labels[0].c_str(), 15);
  if (pack.labels.size() > 1) std::strncpy(b, pack.labels[1].c_str(), 15);
  auto shell = init_diag_u1_owned(sectors.data(), sectors.size(), a, b);
  for (std::size_t i = 0; i < pack.fills.size(); ++i) {
    shell = put_sector_fill_owned(shell, i, pack.fills[i]);
  }
  return shell;
}

}  // namespace

ContractWire adapt_forward_contract_diag(const BlockPack& left, const BlockPack& right) {
  const auto owned = modeling::unitensor_block_operate::contract_diag_full_owned(
      pack_block(left), pack_block(right));
  ContractWire wire{};
  wire.code = owned.code;
  wire.dtype = ssot::Dtype::Float64;
  wire.meta = owned.meta;
  wire.data = owned.view.buffer.data;
  wire.nbytes = owned.view.buffer.nbytes;
  wire.keep_alive = owned.keep_alive;
  return wire;
}

namespace {

modeling::unitensor_fermion_operate::FermionOwnedResult pack_fermion(const FermionPack& pack) {
  using modeling::unitensor_fermion_operate::FermionNnz;
  using modeling::unitensor_fermion_operate::init_fparity_rank3_owned;
  std::vector<FermionNnz> nnz(pack.values.size());
  for (std::size_t t = 0; t < pack.values.size(); ++t) {
    nnz[t].i = t < pack.i.size() ? pack.i[t] : 0;
    nnz[t].j = t < pack.j.size() ? pack.j[t] : 0;
    nnz[t].k = t < pack.k.size() ? pack.k[t] : 0;
    nnz[t].value = pack.values[t];
  }
  char labels[3][16] = {};
  for (std::size_t i = 0; i < 3 && i < pack.labels.size(); ++i) {
    std::strncpy(labels[i], pack.labels[i].c_str(), 15);
  }
  return init_fparity_rank3_owned(labels, nnz.data(), nnz.size());
}

ContractWire pack_fermion_wire(const modeling::unitensor_fermion_operate::FermionOwnedResult& owned) {
  ContractWire wire{};
  wire.code = owned.code;
  wire.dtype = ssot::Dtype::Float64;
  wire.meta = owned.meta;
  wire.data = owned.view.buffer.data;
  wire.nbytes = owned.view.buffer.nbytes;
  wire.keep_alive = owned.keep_alive;
  for (std::uint64_t t = 0; t < owned.n_nnz; ++t) {
    wire.values.push_back(owned.nnz[t].value);
    wire.qnums.push_back(static_cast<std::int64_t>(owned.nnz[t].i));
    wire.degs.push_back(owned.nnz[t].j);
    wire.degs.push_back(owned.nnz[t].k);
  }
  return wire;
}

}  // namespace

ContractWire adapt_forward_contract_fermion(const FermionPack& left, const FermionPack& right) {
  auto rhs = pack_fermion(right);
  if (right.labels.size() == 3 && left.labels.size() == 3 &&
      right.labels[0] == left.labels[0]) {
    rhs = modeling::unitensor_fermion_operate::transpose_dual_owned(rhs);
  }
  const auto owned = modeling::unitensor_fermion_operate::contract_vector_f1_owned(
      pack_fermion(left), rhs);
  return pack_fermion_wire(owned);
}

ContractWire adapt_forward_fermion_dual(const FermionPack& in) {
  const auto owned = modeling::unitensor_fermion_operate::transpose_dual_owned(pack_fermion(in));
  ContractWire wire = pack_fermion_wire(owned);
  return wire;
}

namespace {

ssot::OpRequestSpec factor_req(ssot::Dtype dtype, const ssot::RankNLayout& layout, const void* a) {
  ssot::OpRequestSpec req{};
  req.dtype_a = dtype;
  req.dtype_b = dtype;
  req.layout_a = layout;
  req.layout_b = layout;
  req.a = a;
  req.b = a;
  req.out = nullptr;
  return req;
}

}  // namespace

FactorWire adapt_forward_svd(ssot::Dtype dtype, const ssot::RankNLayout& layout, const void* a,
                             bool gesdd) {
  FactorWire wire{};
  wire.code = ssot::ErrorCode::Invalid;
  if (gesdd) {
    modeling::SvdOwnedResult owned = modeling::svd_owned(factor_req(dtype, layout, a), true);
    wire.code = owned.code;
    wire.dtype = owned.u.dtype;
    wire.aux_dtype = owned.s.dtype;
    wire.layout_u = owned.u.layout;
    wire.layout_s = owned.s.layout;
    wire.layout_vt = owned.vt.layout;
    wire.u = owned.u.buffer.data;
    wire.s = owned.s.buffer.data;
    wire.vt = owned.vt.buffer.data;
    wire.u_nbytes = owned.u.buffer.nbytes;
    wire.s_nbytes = owned.s.buffer.nbytes;
    wire.vt_nbytes = owned.vt.buffer.nbytes;
    wire.keep_alive = owned.keep_alive;
  } else {
    modeling::GesvdOwnedResult owned = modeling::gesvd_owned(factor_req(dtype, layout, a), true);
    wire.code = owned.code;
    wire.dtype = owned.u.dtype;
    wire.aux_dtype = owned.s.dtype;
    wire.layout_u = owned.u.layout;
    wire.layout_s = owned.s.layout;
    wire.layout_vt = owned.vt.layout;
    wire.u = owned.u.buffer.data;
    wire.s = owned.s.buffer.data;
    wire.vt = owned.vt.buffer.data;
    wire.u_nbytes = owned.u.buffer.nbytes;
    wire.s_nbytes = owned.s.buffer.nbytes;
    wire.vt_nbytes = owned.vt.buffer.nbytes;
    wire.keep_alive = owned.keep_alive;
  }
  return wire;
}

FactorWire adapt_forward_qr(ssot::Dtype dtype, const ssot::RankNLayout& layout, const void* a) {
  modeling::QrOwnedResult owned = modeling::qr_owned(factor_req(dtype, layout, a));
  FactorWire wire{};
  wire.code = owned.code;
  wire.dtype = owned.q.dtype;
  wire.aux_dtype = owned.r.dtype;
  wire.layout_u = owned.q.layout;
  wire.layout_s = owned.r.layout;
  wire.u = owned.q.buffer.data;
  wire.s = owned.r.buffer.data;
  wire.u_nbytes = owned.q.buffer.nbytes;
  wire.s_nbytes = owned.r.buffer.nbytes;
  wire.keep_alive = owned.keep_alive;
  return wire;
}

FactorWire adapt_forward_eigh(ssot::Dtype dtype, const ssot::RankNLayout& layout, const void* a,
                              bool compute_v) {
  modeling::EighOwnedResult owned = modeling::eigh_owned(factor_req(dtype, layout, a), compute_v);
  FactorWire wire{};
  wire.code = owned.code;
  wire.dtype = owned.v.dtype;
  wire.aux_dtype = owned.w.dtype;
  wire.layout_s = owned.w.layout;
  wire.layout_u = owned.v.layout;
  wire.s = owned.w.buffer.data;
  wire.u = owned.v.buffer.data;
  wire.s_nbytes = owned.w.buffer.nbytes;
  wire.u_nbytes = owned.v.buffer.nbytes;
  wire.keep_alive = owned.keep_alive;
  return wire;
}

FactorWire adapt_forward_eig(ssot::Dtype dtype, const ssot::RankNLayout& layout, const void* a,
                             bool compute_v) {
  modeling::EigOwnedResult owned = modeling::eig_owned(factor_req(dtype, layout, a), compute_v);
  FactorWire wire{};
  wire.code = owned.code;
  wire.dtype = owned.w.dtype;
  wire.aux_dtype = owned.w.dtype;
  wire.layout_s = owned.w.layout;
  wire.layout_u = owned.v.layout;
  wire.s = owned.w.buffer.data;
  wire.u = owned.v.buffer.data;
  wire.s_nbytes = owned.w.buffer.nbytes;
  wire.u_nbytes = owned.v.buffer.nbytes;
  wire.keep_alive = owned.keep_alive;
  return wire;
}

FactorWire adapt_forward_lstsq(ssot::Dtype dtype, const ssot::RankNLayout& layout_a,
                               const ssot::RankNLayout& layout_b, const void* a, const void* b) {
  ssot::OpRequestSpec req = factor_req(dtype, layout_a, a);
  req.layout_b = layout_b;
  req.b = b;
  req.dtype_b = dtype;
  modeling::LstsqOwnedResult owned = modeling::lstsq_owned(req);
  FactorWire wire{};
  wire.code = owned.code;
  wire.dtype = owned.x.dtype;
  wire.aux_dtype = owned.s.dtype;
  wire.layout_u = owned.x.layout;
  wire.layout_s = owned.s.layout;
  wire.u = owned.x.buffer.data;
  wire.s = owned.s.buffer.data;
  wire.u_nbytes = owned.x.buffer.nbytes;
  wire.s_nbytes = owned.s.buffer.nbytes;
  wire.vt_nbytes = owned.rank;
  wire.keep_alive = owned.keep_alive;
  return wire;
}

MatmulWire adapt_forward_exph(ssot::Dtype dtype, const ssot::RankNLayout& layout, const void* a,
                              double scale) {
  modeling::ExpHOwnedResult owned = modeling::exph_owned(factor_req(dtype, layout, a), scale);
  return pack_view(owned.code, owned.view, owned.keep_alive);
}

}  // namespace conn_presentation_modeling
}  // namespace cytnx
