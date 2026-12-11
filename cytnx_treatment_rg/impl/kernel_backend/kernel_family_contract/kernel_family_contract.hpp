#pragma once
#include <cstddef>
#include <cstdint>
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
namespace cytnx { namespace kernel {

// Align control PORT family tokens with schedule VendorKind (Matmul path).
enum class KernelFamily : std::uint8_t { HostNative = 0, DenseBlas = 1 };

inline constexpr std::size_t k_vendor_kind_count = 4;  // HostNative..Cublas

// Dense VendorKind -> KernelFamily. Undeclared/out-of-range => HostNative reject
// at execute via vendor checks; table never silently maps unknown to DenseBlas.
inline KernelFamily family_from_vendor(ssot::VendorKind vendor) {
  static constexpr KernelFamily k_table[k_vendor_kind_count] = {
      KernelFamily::HostNative,  // HostNative
      KernelFamily::DenseBlas,   // OpenBlas
      KernelFamily::DenseBlas,   // Mkl (capability reserved; execute still OpenBlas-gated)
      KernelFamily::HostNative,  // Cublas (no CPU dense path)
  };
  const auto idx = static_cast<std::size_t>(vendor);
  if (idx >= k_vendor_kind_count) return KernelFamily::HostNative;
  return k_table[idx];
}

}}  // namespace cytnx::kernel
