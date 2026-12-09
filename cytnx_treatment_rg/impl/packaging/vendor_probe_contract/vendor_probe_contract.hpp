#pragma once
// Pure interface documentation for private vendor link properties.
// Real props are injected via CMake INTERFACE on cytnx_kernel_backend only.
namespace cytnx { namespace packaging {
struct VendorLinkProps {
  const char* blas_vendor;  // "OpenBLAS"
};
}}  // namespace cytnx::packaging
