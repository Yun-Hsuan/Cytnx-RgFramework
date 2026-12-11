[header]
schema_version = "1.9"
trg_id = "trg_layout_backend_negotiate_001"
rg_ref = "proto/planner/layout_backend_negotiate/layout_backend_negotiate.rg"
site_id = "layout_backend_negotiate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:8fff528884b9b0bf9cab738239a13022544648b128edee83f75f0890b4f2f742"

[[edges]]
edge_id = "e001"
caller_symbol = "layout_backend_negotiate::negotiate_from_meta"
caller_file = "impl/planner/layout_backend_negotiate/layout_backend_negotiate.hpp"
caller_line = 81
callee_symbol = "classify_meta"
callee_site = "layout_backend_negotiate"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/planner/layout_backend_negotiate/layout_backend_negotiate.hpp"
target_start_line = 48
target_end_line = 56

