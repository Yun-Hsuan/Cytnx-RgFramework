[header]
schema_version = "1.9"
trg_id = "trg_protocol_adapt_forward_001"
rg_ref = "proto/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.rg"
site_id = "protocol_adapt_forward"
law_rank = 0
lang = "cpp"
source_digest = "sha256:0b973d30625fdc0b42a82ecd3307e6d99504553e85a3c1336d4cfc92a5801621"

[[edges]]
edge_id = "e001"
caller_symbol = "conn_presentation_memory::create_workspace"
caller_file = "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 14
callee_symbol = "memory::WorkspacePool"
callee_site = "arena_workspace_pool"
bond_id = "conn_presentation_memory"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
target_start_line = 7
target_end_line = 15

[[edges]]
edge_id = "e002"
caller_symbol = "conn_presentation_memory::adapt_forward_materialize"
caller_file = "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 23
callee_symbol = "memory::materialize"
callee_site = "memory_layout_compose"
bond_id = "conn_presentation_memory"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/memory_layout/memory_layout_compose/memory_layout_compose.hpp"
target_start_line = 7
target_end_line = 8

[[edges]]
edge_id = "e003"
caller_symbol = "conn_presentation_memory::adapt_forward_materialize_zero"
caller_file = "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 31
callee_symbol = "memory::materialize_zero"
callee_site = "memory_layout_compose"
bond_id = "conn_presentation_memory"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/memory_layout/memory_layout_compose/memory_layout_compose.hpp"
target_start_line = 9
target_end_line = 10

[[edges]]
edge_id = "e004"
caller_symbol = "conn_presentation_memory::allocate_bytes"
caller_file = "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 34
callee_symbol = "conn_presentation_memory::create_workspace"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 18
target_end_line = 18
