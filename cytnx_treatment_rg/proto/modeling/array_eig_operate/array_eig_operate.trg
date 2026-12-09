[header]
schema_version = "1.9"
trg_id = "trg_array_eig_operate_001"
rg_ref = "proto/modeling/array_eig_operate/array_eig_operate.rg"
site_id = "array_eig_operate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:6102de811809e9e6debbad9fe46d7313e59d7ee338d91bdb6e626db19c3f9579"

[[edges]]
edge_id = "e001"
caller_symbol = "array_eig_operate::eig_owned"
caller_file = "impl/modeling/array_eig_operate/array_eig_operate.cpp"
caller_line = 46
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
caller_symbol = "array_eig_operate::eig_owned"
caller_file = "impl/modeling/array_eig_operate/array_eig_operate.cpp"
caller_line = 65
callee_symbol = "conn_modeling_backend::adapt_forward_hot"
callee_site = "protocol_adapt_forward"
bond_id = "conn_modeling_backend"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 7
target_end_line = 9
