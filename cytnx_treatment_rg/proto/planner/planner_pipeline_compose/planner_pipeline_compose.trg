[header]
schema_version = "1.9"
trg_id = "trg_planner_pipeline_compose_001"
rg_ref = "proto/planner/planner_pipeline_compose/planner_pipeline_compose.rg"
site_id = "planner_pipeline_compose"
law_rank = 0
lang = "cpp"
source_digest = "sha256:6704ec6a7afa504067439ccddbe8ad78328ad1381b92ab94a7b592eff59943e8"

[[edges]]
edge_id = "e001"
caller_symbol = "planner::run_cold"
caller_file = "impl/planner/planner_pipeline_compose/planner_pipeline_compose.cpp"
caller_line = 102
callee_symbol = "conn_planner_memory::create_workspace"
callee_site = "protocol_adapt_forward"
bond_id = "conn_planner_memory"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 10
target_end_line = 10

[[edges]]
edge_id = "e002"
caller_symbol = "planner::run_cold"
caller_file = "impl/planner/planner_pipeline_compose/planner_pipeline_compose.cpp"
caller_line = 115
callee_symbol = "conn_planner_memory::adapt_forward_materialize"
callee_site = "protocol_adapt_forward"
bond_id = "conn_planner_memory"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 12
target_end_line = 14

[[edges]]
edge_id = "e003"
caller_symbol = "planner::run_cold"
caller_file = "impl/planner/planner_pipeline_compose/planner_pipeline_compose.cpp"
caller_line = 112
callee_symbol = "conn_planner_memory::adapt_forward_materialize_zero"
callee_site = "protocol_adapt_forward"
bond_id = "conn_planner_memory"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 16
target_end_line = 18

[[edges]]
edge_id = "e004"
caller_symbol = "planner::run_cold"
caller_file = "impl/planner/planner_pipeline_compose/planner_pipeline_compose.cpp"
caller_line = 33
callee_symbol = "conn_planner_memory::acquire_scratch"
callee_site = "protocol_adapt_forward"
bond_id = "conn_planner_memory"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 20
target_end_line = 21
