[header]
schema_version = "1.9"
trg_id = "trg_memory_host_allocate_001"
rg_ref = "proto/memory_layout/memory_host_allocate/memory_host_allocate.rg"
site_id = "memory_host_allocate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:03faf735036c29fc82265fd60c5b5de6f64676df2969f52d26fa2218fbfe7c8c"

[[edges]]
edge_id = "e001"
caller_symbol = "memory::host_allocate"
caller_file = "impl/memory_layout/memory_host_allocate/memory_host_allocate.hpp"
caller_line = 15
callee_symbol = "issue_lease"
callee_site = "arena_lease_issue"
bond_id = "edge_host_to_lease"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/memory_layout/arena_lease_issue/arena_lease_issue.hpp"
target_start_line = 5
target_end_line = 12
