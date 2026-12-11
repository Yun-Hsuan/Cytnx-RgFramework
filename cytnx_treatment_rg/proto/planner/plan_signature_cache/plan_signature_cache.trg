[header]
schema_version = "1.9"
trg_id = "trg_plan_signature_cache_001"
rg_ref = "proto/planner/plan_signature_cache/plan_signature_cache.rg"
site_id = "plan_signature_cache"
law_rank = 0
lang = "cpp"
source_digest = "sha256:f9de3e0e0145670d7f061b70ef1af8de149301c010140c5e1197375feebfba82"

[[edges]]
edge_id = "e001"
caller_symbol = "plan_signature_cache::get_or_negotiate"
caller_file = "impl/planner/plan_signature_cache/plan_signature_cache.hpp"
caller_line = 46
callee_symbol = "negotiate_from_meta"
callee_site = "layout_backend_negotiate"
bond_id = "edge_cache_to_negotiate"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/planner/layout_backend_negotiate/layout_backend_negotiate.hpp"
target_start_line = 48
target_end_line = 81
