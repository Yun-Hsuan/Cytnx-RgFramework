#pragma once
#include <cstddef>
#include <cstdint>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
namespace cytnx { namespace kernel {
ssot::ErrorCode matmul_i64(const std::int64_t* a, const std::int64_t* b,
                           std::int64_t* c, std::size_t m, std::size_t n,
                           std::size_t k);
}}  // namespace cytnx::kernel
