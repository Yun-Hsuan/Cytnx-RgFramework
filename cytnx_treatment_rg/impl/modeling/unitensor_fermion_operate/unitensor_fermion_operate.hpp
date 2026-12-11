#pragma once
#include <cstdint>
#include <memory>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"

namespace cytnx {
namespace modeling {
namespace unitensor_fermion_operate {

inline constexpr std::uint64_t k_fermion_nnz_cap = 16;
inline constexpr std::uint64_t k_fermion_block_cap = 8;

struct FermionNnz {
  std::uint64_t i;
  std::uint64_t j;
  std::uint64_t k;
  double value;
};

struct FermionBlock {
  std::int64_t qnum[4];
  double value;
  bool signflip;
};

struct FermionOwnedResult {
  ssot::ErrorCode code;
  ssot::TensorMeta meta;
  ssot::SymmetryKind sym_kind;
  bool signflip;
  std::uint64_t n_nnz;
  FermionNnz nnz[k_fermion_nnz_cap];
  std::uint64_t n_blocks;
  FermionBlock blocks[k_fermion_block_cap];
  ssot::BondDir bond_dir[4];
  ssot::DenseBufferView view;
  std::shared_ptr<void> keep_alive;
};

FermionOwnedResult init_fparity_rank3_owned(const char labels[3][16],
                                            const FermionNnz* nnz,
                                            std::uint64_t n_nnz);

FermionOwnedResult transpose_dual_owned(const FermionOwnedResult& in);

FermionOwnedResult contract_vector_f1_owned(const FermionOwnedResult& left,
                                            const FermionOwnedResult& right);

bool signflip_of(const FermionOwnedResult& in);

FermionOwnedResult init_fparity_blocks_owned();

bool signflip_block(const FermionOwnedResult& in, std::uint64_t idx,
                    ssot::ErrorCode* code);

FermionOwnedResult fermion_twists_owned(const FermionOwnedResult& in);

struct BlockValueResult {
  ssot::ErrorCode code;
  double value;
};
BlockValueResult get_block_fparity(const FermionOwnedResult& in,
                                   std::uint64_t idx);
FermionOwnedResult put_block_fparity(const FermionOwnedResult& in,
                                     std::uint64_t idx, double value);

// permute_ updates sign bits through the _swapsigns_ exchange.
// permute_nosignflip permutes qnums and skips that update.
FermionOwnedResult permute_fparity_owned(const FermionOwnedResult& in,
                                         const std::uint64_t* axes,
                                         std::uint64_t n_axes);
FermionOwnedResult permute_nosignflip_owned(const FermionOwnedResult& in,
                                            const std::uint64_t* axes,
                                            std::uint64_t n_axes);

}  // namespace unitensor_fermion_operate
}  // namespace modeling
}  // namespace cytnx
