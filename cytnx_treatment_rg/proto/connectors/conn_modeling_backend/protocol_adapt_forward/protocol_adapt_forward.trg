[header]
schema_version = "1.9"
trg_id = "trg_protocol_adapt_forward_001"
rg_ref = "proto/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.rg"
site_id = "protocol_adapt_forward"
law_rank = 0
lang = "cpp"
source_digest = "sha256:ce45dcb2029824f2078aec4c4caff6d39bf390fa7445ac8acf94bf0ea404da11"

[[edges]]
edge_id = "e001"
caller_symbol = "conn_modeling_backend::adapt_forward_hot"
caller_file = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 8
callee_symbol = "kernel::dispatch_execute"
callee_site = "backend_dispatch_compose"
bond_id = "conn_modeling_backend"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp"
target_start_line = 6
target_end_line = 7
