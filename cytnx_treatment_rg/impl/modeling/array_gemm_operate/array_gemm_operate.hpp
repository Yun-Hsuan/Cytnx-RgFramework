#pragma once
#include <memory>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace modeling {

struct GemmOwnedResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView view;
  std::shared_ptr<void> keep_alive;
};

// Real alpha/beta Gemm on F32/F64 via OpenBLAS vendor subplane.
GemmOwnedResult gemm_owned(const ssot::OpRequestSpec& req, double alpha,
                           double beta);

}}  // namespace cytnx::modeling
