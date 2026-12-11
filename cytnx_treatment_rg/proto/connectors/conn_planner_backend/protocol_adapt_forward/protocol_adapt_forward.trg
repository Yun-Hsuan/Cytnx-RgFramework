[header]
schema_version = "1.9"
trg_id = "trg_protocol_adapt_forward_001"
rg_ref = "proto/connectors/conn_planner_backend/protocol_adapt_forward/protocol_adapt_forward.rg"
site_id = "protocol_adapt_forward"
law_rank = 0
lang = "cpp"
source_digest = "sha256:7c5c4ffe468ef31f5ebf599662c78ca7941f9ad91460c7ee6e0c0fae97da5cad"

[[edges]]
edge_id = "e001"
caller_symbol = "conn_planner_backend::adapt_forward_bind"
caller_file = "impl/connectors/conn_planner_backend/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 8
callee_symbol = "kernel::dispatch_bind"
callee_site = "backend_dispatch_compose"
bond_id = "conn_planner_backend"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp"
target_start_line = 6
target_end_line = 6
