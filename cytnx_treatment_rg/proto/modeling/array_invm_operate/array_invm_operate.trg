[header]
schema_version = "1.9"
trg_id = "trg_array_invm_operate_001"
rg_ref = "proto/modeling/array_invm_operate/array_invm_operate.rg"
site_id = "array_invm_operate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:7512ad526d123f6a9b973c55b8b242af5794fc805a7822b72cf98f29a5b23e19"

[[edges]]
edge_id = "e001"
caller_symbol = "array_invm_operate::invm_owned"
caller_file = "impl/modeling/array_invm_operate/array_invm_operate.cpp"
caller_line = 36
callee_symbol = "conn_modeling_planner::adapt_forward_cold"
callee_site = "protocol_adapt_forward"
bond_id = "conn_modeling_planner"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 8
target_end_line = 10

[[edges]]
edge_id = "e002"
caller_symbol = "array_invm_operate::invm_owned"
caller_file = "impl/modeling/array_invm_operate/array_invm_operate.cpp"
caller_line = 48
callee_symbol = "conn_modeling_backend::adapt_forward_hot"
callee_site = "protocol_adapt_forward"
bond_id = "conn_modeling_backend"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 7
target_end_line = 9
