[header]
schema_version = "1.9"
trg_id = "trg_protocol_adapt_forward_001"
rg_ref = "proto/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.rg"
site_id = "protocol_adapt_forward"
law_rank = 0
lang = "cpp"
source_digest = "sha256:1d4262ef67beba9a3ba4bb6374f6fd94838b099814d3d9dc43f5e128a2437490"

[[edges]]
edge_id = "e001"
caller_symbol = "conn_planner_memory::create_workspace"
caller_file = "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 14
callee_symbol = "memory::WorkspacePool"
callee_site = "arena_workspace_pool"
bond_id = "conn_planner_memory"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
target_start_line = 7
target_end_line = 15

[[edges]]
edge_id = "e002"
caller_symbol = "conn_planner_memory::adapt_forward_materialize"
caller_file = "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 18
callee_symbol = "memory::materialize"
callee_site = "memory_layout_compose"
bond_id = "conn_planner_memory"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/memory_layout/memory_layout_compose/memory_layout_compose.hpp"
target_start_line = 7
target_end_line = 8

[[edges]]
edge_id = "e003"
caller_symbol = "conn_planner_memory::adapt_forward_materialize_zero"
caller_file = "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 26
callee_symbol = "memory::materialize_zero"
callee_site = "memory_layout_compose"
bond_id = "conn_planner_memory"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/memory_layout/memory_layout_compose/memory_layout_compose.hpp"
target_start_line = 9
target_end_line = 10

[[edges]]
edge_id = "e004"
caller_symbol = "conn_planner_memory::acquire_scratch"
caller_file = "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 34
callee_symbol = "WorkspacePool::acquire"
callee_site = "arena_workspace_pool"
bond_id = "conn_planner_memory"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
target_start_line = 9
target_end_line = 12
