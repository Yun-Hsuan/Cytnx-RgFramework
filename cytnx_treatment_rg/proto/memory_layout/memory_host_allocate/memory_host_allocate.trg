[header]
schema_version = "1.9"
trg_id = "trg_memory_host_allocate_001"
rg_ref = "proto/memory_layout/memory_host_allocate/memory_host_allocate.rg"
site_id = "memory_host_allocate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:527810306f5bfa76aa8f08fd3c9f13849ea5e76dbfbc24f6ca71cdfdf3aa40f9"

[[edges]]
edge_id = "e001"
caller_symbol = "memory::host_allocate"
caller_file = "impl/memory_layout/memory_host_allocate/memory_host_allocate.hpp"
caller_line = 11
callee_symbol = "issue_lease"
callee_site = "arena_lease_issue"
bond_id = "edge_host_to_lease"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/memory_layout/arena_lease_issue/arena_lease_issue.hpp"
target_start_line = 5
target_end_line = 12
