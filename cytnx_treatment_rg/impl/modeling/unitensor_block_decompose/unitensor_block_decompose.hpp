#pragma once
#include <cstdint>
#include <memory>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"

namespace cytnx {
namespace modeling {
namespace unitensor_block_decompose {

struct DecomposeSvdResult {
  ssot::ErrorCode code;
  ssot::TensorMeta u_meta;
  ssot::TensorMeta s_meta;
  ssot::TensorMeta vt_meta;
  ssot::DenseBufferView u;
  ssot::DenseBufferView s;
  ssot::DenseBufferView vt;
  std::shared_ptr<void> keep_alive;
};

struct DecomposeEighResult {
  ssot::ErrorCode code;
  ssot::TensorMeta w_meta;
  ssot::TensorMeta v_meta;
  ssot::DenseBufferView w;
  ssot::DenseBufferView v;
  std::shared_ptr<void> keep_alive;
};

DecomposeSvdResult svd_owned_ut(const ssot::TensorMeta& in, const void* data,
                                std::uint64_t nbytes, bool economy = true);

// Band3 compose: Band2 svd_owned_ut + Band1 sv_keep_chi; pack U cols / Vt rows.
DecomposeSvdResult svd_truncate_owned_ut(const ssot::TensorMeta& in,
                                         const void* data, std::uint64_t nbytes,
                                         std::uint64_t chi,
                                         bool economy = true);

DecomposeEighResult eigh_owned_ut(const ssot::TensorMeta& in, const void* data,
                                  std::uint64_t nbytes, bool compute_v = true);

}  // namespace unitensor_block_decompose
}  // namespace modeling
}  // namespace cytnx
