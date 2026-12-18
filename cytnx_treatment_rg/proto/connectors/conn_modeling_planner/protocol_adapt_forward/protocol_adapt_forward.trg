[header]
schema_version = "1.9"
trg_id = "trg_protocol_adapt_forward_001"
rg_ref = "proto/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.rg"
site_id = "protocol_adapt_forward"
law_rank = 0
lang = "cpp"
source_digest = "sha256:ab96fc6eb19579828c008e47638c86be39934b61804589ab86ae8fae8581fb5a"

[[edges]]
edge_id = "e001"
caller_symbol = "conn_modeling_planner::adapt_forward_cold"
caller_file = "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 10
callee_symbol = "planner::run_cold"
callee_site = "planner_pipeline_compose"
bond_id = "conn_modeling_planner"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp"
target_start_line = 8
target_end_line = 9

[[edges]]
edge_id = "e002"
caller_symbol = "conn_modeling_planner::acquire_scratch"
caller_file = "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 14
callee_symbol = "planner::acquire_scratch"
callee_site = "planner_pipeline_compose"
bond_id = "conn_modeling_planner"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp"
target_start_line = 10
target_end_line = 10

[[edges]]
edge_id = "e003"
caller_symbol = "conn_modeling_planner::allocate_owned"
caller_file = "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 27
callee_symbol = "planner::run_cold"
callee_site = "planner_pipeline_compose"
bond_id = "conn_modeling_planner"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp"
target_start_line = 8
target_end_line = 9
