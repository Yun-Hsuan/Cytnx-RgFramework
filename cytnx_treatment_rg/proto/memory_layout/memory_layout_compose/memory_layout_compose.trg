[header]
schema_version = "1.9"
trg_id = "trg_memory_layout_compose_001"
rg_ref = "proto/memory_layout/memory_layout_compose/memory_layout_compose.rg"
site_id = "memory_layout_compose"
law_rank = 0
lang = "cpp"
source_digest = "sha256:69bcd28ab89e6738038bf84eba6a5695b658d7ff8ca3ac58b1ab0fef8dedb778"

[[edges]]
edge_id = "e001"
caller_symbol = "memory::materialize"
caller_file = "impl/memory_layout/memory_layout_compose/memory_layout_compose.cpp"
caller_line = 13
callee_symbol = "host_allocate"
callee_site = "memory_host_allocate"
bond_id = "edge_compose_to_host"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/memory_layout/memory_host_allocate/memory_host_allocate.hpp"
target_start_line = 8
target_end_line = 12

[[edges]]
edge_id = "e002"
caller_symbol = "memory::materialize"
caller_file = "impl/memory_layout/memory_layout_compose/memory_layout_compose.cpp"
caller_line = 11
callee_symbol = "issue_lease"
callee_site = "arena_lease_issue"
bond_id = "edge_compose_to_lease"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/memory_layout/arena_lease_issue/arena_lease_issue.hpp"
target_start_line = 5
target_end_line = 12

[[edges]]
edge_id = "e003"
caller_symbol = "memory::materialize_zero"
caller_file = "impl/memory_layout/memory_layout_compose/memory_layout_compose.cpp"
caller_line = 21
callee_symbol = "memory::materialize"
callee_site = "memory_layout_compose"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/memory_layout/memory_layout_compose/memory_layout_compose.cpp"
target_start_line = 6
target_end_line = 17
