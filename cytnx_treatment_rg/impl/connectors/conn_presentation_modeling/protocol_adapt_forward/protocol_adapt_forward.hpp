#pragma once
#include "impl/connectors/conn_presentation_modeling/protocol_schema_define/protocol_schema_define.hpp"

namespace cytnx {
namespace conn_presentation_modeling {

MatmulWire adapt_forward_matmul(ssot::Dtype dtype_a, ssot::Dtype dtype_b,
                                const ssot::RankNLayout& layout_a,
                                const ssot::RankNLayout& layout_b, const void* a,
                                const void* b);

MatmulWire adapt_forward_gemm(ssot::Dtype dtype_a, ssot::Dtype dtype_b,
                              const ssot::RankNLayout& layout_a,
                              const ssot::RankNLayout& layout_b, const void* a,
                              const void* b, double alpha, double beta);

MatmulWire adapt_forward_det(ssot::Dtype dtype, const ssot::RankNLayout& layout,
                             const void* a);

MatmulWire adapt_forward_kron(ssot::Dtype dtype_a, ssot::Dtype dtype_b,
                              const ssot::RankNLayout& layout_a,
                              const ssot::RankNLayout& layout_b, const void* a,
                              const void* b);

MatmulWire adapt_forward_invm(ssot::Dtype dtype, const ssot::RankNLayout& layout,
                              const void* a);

ssot::ErrorCode adapt_forward_invm_inplace(ssot::Dtype dtype, const ssot::RankNLayout& layout,
                                           void* a);

ssot::ErrorCode adapt_forward_eye(ssot::Dtype dtype, void* out, std::uint64_t n);
ssot::ErrorCode adapt_forward_ones(ssot::Dtype dtype, void* out, std::uint64_t n);
ssot::ErrorCode adapt_forward_normal(ssot::Dtype dtype, void* out, std::uint64_t n,
                                     double mean, double stddev, std::uint64_t seed);
ssot::ErrorCode adapt_forward_uniform(ssot::Dtype dtype, void* out, std::uint64_t n,
                                      double low, double high, unsigned int seed);

ArrangeWire adapt_forward_sort(const double* a, std::uint64_t rank, const std::uint64_t* shape);
ArrangeWire adapt_forward_concatenate(const double* a, std::uint64_t rank_a, std::uint64_t na,
                                      const double* b, std::uint64_t rank_b, std::uint64_t nb);
ArrangeWire adapt_forward_vstack(const double* a, std::uint64_t rows_a, std::uint64_t cols_a,
                                 const double* b, std::uint64_t rows_b, std::uint64_t cols_b);
ArrangeWire adapt_forward_hstack(const double* a, std::uint64_t rows_a, std::uint64_t cols_a,
                                 const double* b, std::uint64_t rows_b, std::uint64_t cols_b);

ContractWire adapt_forward_contract_pair(const ssot::TensorMeta& a_meta, const void* a,
                                         std::uint64_t a_nbytes, const ssot::TensorMeta& b_meta,
                                         const void* b, std::uint64_t b_nbytes);

ContractWire adapt_forward_contract_diag(const BlockPack& left, const BlockPack& right);

ContractWire adapt_forward_contract_fermion(const FermionPack& left, const FermionPack& right);

ContractWire adapt_forward_fermion_dual(const FermionPack& in);

FactorWire adapt_forward_svd(ssot::Dtype dtype, const ssot::RankNLayout& layout, const void* a,
                             bool gesdd);
FactorWire adapt_forward_qr(ssot::Dtype dtype, const ssot::RankNLayout& layout, const void* a);
FactorWire adapt_forward_eigh(ssot::Dtype dtype, const ssot::RankNLayout& layout, const void* a,
                              bool compute_v);
FactorWire adapt_forward_eig(ssot::Dtype dtype, const ssot::RankNLayout& layout, const void* a,
                             bool compute_v);
FactorWire adapt_forward_lstsq(ssot::Dtype dtype, const ssot::RankNLayout& layout_a,
                               const ssot::RankNLayout& layout_b, const void* a, const void* b);
MatmulWire adapt_forward_exph(ssot::Dtype dtype, const ssot::RankNLayout& layout, const void* a,
                              double scale);

}  // namespace conn_presentation_modeling
}  // namespace cytnx
