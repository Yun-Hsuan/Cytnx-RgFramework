[header]
schema_version = "1.9"
trg_id = "trg_array_eigh_operate_001"
rg_ref = "proto/modeling/array_eigh_operate/array_eigh_operate.rg"
site_id = "array_eigh_operate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:2e7f589686dc9054b61021da82956da8c4f17ef01d7ffe584ff4cd67dc0188a4"

[[edges]]
edge_id = "e001"
caller_symbol = "array_eigh_operate::eigh_owned"
caller_file = "impl/modeling/array_eigh_operate/array_eigh_operate.cpp"
caller_line = 38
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
caller_symbol = "array_eigh_operate::eigh_owned"
caller_file = "impl/modeling/array_eigh_operate/array_eigh_operate.cpp"
caller_line = 62
callee_symbol = "conn_modeling_backend::adapt_forward_hot"
callee_site = "protocol_adapt_forward"
bond_id = "conn_modeling_backend"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 7
target_end_line = 9
