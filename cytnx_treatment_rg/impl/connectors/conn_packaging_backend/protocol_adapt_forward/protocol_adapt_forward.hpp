#pragma once
#include "impl/packaging/vendor_probe_contract/vendor_probe_contract.hpp"
namespace cytnx { namespace conn_packaging_backend {
inline packaging::VendorLinkProps adapt_forward_vendor() {
  return packaging::VendorLinkProps{"OpenBLAS"};
}
}}  // namespace cytnx::conn_packaging_backend
