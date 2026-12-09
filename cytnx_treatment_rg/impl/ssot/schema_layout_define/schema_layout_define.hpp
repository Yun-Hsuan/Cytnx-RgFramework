#pragma once
#include <cstdint>
namespace cytnx { namespace ssot {
struct LayoutDesc {
  std::uint64_t rows;
  std::uint64_t cols;
  bool row_major;
};
}}  // namespace cytnx::ssot
