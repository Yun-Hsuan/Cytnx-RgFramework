#pragma once
#include <cstdint>
#include <limits>
#include <memory>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"

namespace cytnx {
namespace modeling {
namespace unitensor_dense_operate {

// Dense UniTensor operate surface (f64). Byte reorder via OpKind::Permute;
// meta-only and elementwise use LOCAL_EPHEMERAL owned buffers.
struct DenseOwnedResult {
  ssot::ErrorCode code;
  ssot::TensorMeta meta;
  ssot::DenseBufferView view;
  std::shared_ptr<void> keep_alive;
};

using PermuteOwnedResult = DenseOwnedResult;

inline constexpr std::uint64_t k_rowrank_keep =
    std::numeric_limits<std::uint64_t>::max();

std::uint64_t flattened_dimension(const ssot::TensorMeta& m);

DenseOwnedResult from_buffer(const ssot::TensorMeta& meta, const void* data,
                             std::uint64_t nbytes);

DenseOwnedResult relabel_owned(const ssot::TensorMeta& in,
                               const char labels[][16], std::uint64_t n);

DenseOwnedResult set_rowrank_owned(const ssot::TensorMeta& in, const void* data,
                                   std::uint64_t nbytes, std::uint64_t rowrank);

// axes[i] = source axis that lands in destination position i.
// rowrank == k_rowrank_keep => preserve in.rowrank; else set if <= rank.
DenseOwnedResult permute_owned(const ssot::TensorMeta& in_meta, const void* data,
                               std::uint64_t nbytes, const std::uint64_t* axes,
                               std::uint64_t rowrank = k_rowrank_keep);

DenseOwnedResult contiguous_owned(const DenseOwnedResult& view);

DenseOwnedResult reshape_owned(const ssot::TensorMeta& in, const void* data,
                               std::uint64_t nbytes, const std::uint64_t* new_dims,
                               std::uint64_t new_rank, std::uint64_t rowrank,
                               bool source_contiguous = true);

DenseOwnedResult combine_bonds_owned(const ssot::TensorMeta& in, const void* data,
                                     std::uint64_t nbytes,
                                     const std::uint64_t* axes,
                                     std::uint64_t n_axes);

DenseOwnedResult transpose_owned(const ssot::TensorMeta& in, const void* data,
                                 std::uint64_t nbytes);

DenseOwnedResult dagger_owned(const ssot::TensorMeta& in, const void* data,
                              std::uint64_t nbytes);

DenseOwnedResult conj_owned(const ssot::TensorMeta& in, const void* data,
                            std::uint64_t nbytes);

DenseOwnedResult trace_owned(const ssot::TensorMeta& in, const void* data,
                             std::uint64_t nbytes, std::uint64_t ax0,
                             std::uint64_t ax1);

DenseOwnedResult mul_scalar_owned(const ssot::TensorMeta& in, const void* data,
                                  std::uint64_t nbytes, double alpha);

DenseOwnedResult add_same_owned(const ssot::TensorMeta& in, const void* a,
                                std::uint64_t a_nbytes, const void* b,
                                std::uint64_t b_nbytes);

DenseOwnedResult to_dense_from_diag_owned(const ssot::TensorMeta& in,
                                          const void* data,
                                          std::uint64_t nbytes);

DenseOwnedResult clone_owned(const ssot::TensorMeta& in, const void* data,
                             std::uint64_t nbytes);
double item_scalar(const ssot::TensorMeta& meta, const void* data,
                   std::uint64_t nbytes, ssot::ErrorCode* code);
DenseOwnedResult put_block_owned(const ssot::TensorMeta& in, const void* data,
                                 std::uint64_t nbytes, const void* block,
                                 std::uint64_t block_nbytes);
DenseOwnedResult normalize_diag_owned(const ssot::TensorMeta& in, const void* data,
                                      std::uint64_t nbytes);
DenseOwnedResult diag_inv_owned(const ssot::TensorMeta& in, const void* data,
                                std::uint64_t nbytes, double eps);

// Full truncate deferred; stub returns Invalid.
DenseOwnedResult truncate_owned_stub(const ssot::TensorMeta& in, const void* data,
                                     std::uint64_t nbytes);

}  // namespace unitensor_dense_operate
}  // namespace modeling
}  // namespace cytnx
