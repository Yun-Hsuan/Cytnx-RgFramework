[header]
schema_version = "1.9"
trg_id = "trg_protocol_adapt_forward_001"
rg_ref = "proto/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.rg"
site_id = "protocol_adapt_forward"
law_rank = 0
lang = "cpp"
source_digest = "sha256:6e86b70b48f56fe6620b3319c3189fbb4b7446f3a52f8c4647d66fc5b67b06d3"

[[edges]]
edge_id = "e001"
caller_symbol = "conn_modeling_planner::adapt_forward_cold"
caller_file = "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 9
callee_symbol = "planner::run_cold"
callee_site = "planner_pipeline_compose"
bond_id = "conn_modeling_planner"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp"
target_start_line = 7
target_end_line = 8
