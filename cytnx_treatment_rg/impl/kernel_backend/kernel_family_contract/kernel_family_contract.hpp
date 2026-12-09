#pragma once
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
namespace cytnx { namespace kernel {

// Align control PORT family tokens with schedule VendorKind (Matmul path).
enum class KernelFamily { DenseBlas, HostNative };

inline KernelFamily family_from_vendor(ssot::VendorKind vendor) {
  if (vendor == ssot::VendorKind::OpenBlas || vendor == ssot::VendorKind::Mkl) {
    return KernelFamily::DenseBlas;
  }
  return KernelFamily::HostNative;
}

}}  // namespace cytnx::kernel
