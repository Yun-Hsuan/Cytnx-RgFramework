[header]
schema_version = "1.9"
trg_id = "trg_protocol_adapt_forward_001"
rg_ref = "proto/connectors/conn_packaging_backend/protocol_adapt_forward/protocol_adapt_forward.rg"
site_id = "protocol_adapt_forward"
law_rank = 0
lang = "cpp"
source_digest = "sha256:1036c0b7408dd7201f706d088cb7e74cde5f55d4d6ade3110f04fa0dfaf24dec"

[[edges]]
edge_id = "e001"
caller_symbol = "conn_packaging_backend::adapt_forward_vendor"
caller_file = "impl/connectors/conn_packaging_backend/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 7
callee_symbol = "packaging::VendorLinkProps"
callee_site = "vendor_probe_contract"
bond_id = "conn_packaging_backend"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/packaging/vendor_probe_contract/vendor_probe_contract.hpp"
target_start_line = 5
target_end_line = 7
