#include "impl/connectors/conn_packaging_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/packaging/vendor_probe_contract/vendor_probe_contract.hpp"

namespace cytnx { namespace conn_packaging_backend {

const char* adapt_forward_vendor() {
  return packaging::VendorLinkProps{"OpenBLAS"}.blas_vendor;
}

}}  // namespace cytnx::conn_packaging_backend
