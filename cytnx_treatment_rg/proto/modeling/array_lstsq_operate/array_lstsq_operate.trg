[header]
schema_version = "1.9"
trg_id = "trg_array_lstsq_operate_001"
rg_ref = "proto/modeling/array_lstsq_operate/array_lstsq_operate.rg"
site_id = "array_lstsq_operate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:dcd4aa5525c972ade8911140c1a56909fbc191a58196d8ed0d89c098dc92121d"

[[edges]]
edge_id = "e001"
caller_symbol = "array_lstsq_operate::lstsq_owned"
caller_file = "impl/modeling/array_lstsq_operate/array_lstsq_operate.cpp"
caller_line = 37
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
caller_symbol = "array_lstsq_operate::lstsq_owned"
caller_file = "impl/modeling/array_lstsq_operate/array_lstsq_operate.cpp"
caller_line = 54
callee_symbol = "conn_modeling_backend::adapt_forward_hot"
callee_site = "protocol_adapt_forward"
bond_id = "conn_modeling_backend"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 7
target_end_line = 9
