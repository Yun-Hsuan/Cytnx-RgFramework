#pragma once
#include <cstdint>
#include <memory>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"

namespace cytnx {
namespace modeling {
namespace unitensor_pair_contract {

// Dense Float64 pairwise label contract (Case-port C1/C2). Thin modeling:
// match labels -> gather m,k,n -> OpKind::Contract control plane.
struct ContractOwnedResult {
  ssot::ErrorCode code;
  ssot::TensorMeta meta;
  ssot::DenseBufferView view;
  std::shared_ptr<void> keep_alive;
};

ContractOwnedResult contract_pair_owned(
    const ssot::TensorMeta& a_meta, const void* a, std::uint64_t a_nbytes,
    const ssot::TensorMeta& b_meta, const void* b, std::uint64_t b_nbytes);

// Left-fold chain (((T0*T1)*T2)*...); n_tensors < 2 => Invalid.
ContractOwnedResult contract_chain_owned(const ssot::TensorMeta* metas,
                                         const void* const* datas,
                                         const std::uint64_t* nbytes,
                                         std::uint64_t n_tensors);

}  // namespace unitensor_pair_contract
}  // namespace modeling
}  // namespace cytnx
