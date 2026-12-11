[header]
schema_version = "1.9"
trg_id = "trg_array_qr_operate_001"
rg_ref = "proto/modeling/array_qr_operate/array_qr_operate.rg"
site_id = "array_qr_operate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:9ba071e6126ebcae9206db3a66069cbde14fb50c62b2f726e0d6293b10f15904"

[[edges]]
edge_id = "e001"
caller_symbol = "array_qr_operate::qr_owned"
caller_file = "impl/modeling/array_qr_operate/array_qr_operate.cpp"
caller_line = 40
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
caller_symbol = "array_qr_operate::qr_owned"
caller_file = "impl/modeling/array_qr_operate/array_qr_operate.cpp"
caller_line = 58
callee_symbol = "conn_modeling_backend::adapt_forward_hot"
callee_site = "protocol_adapt_forward"
bond_id = "conn_modeling_backend"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 7
target_end_line = 9
