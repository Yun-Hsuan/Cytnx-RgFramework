[header]
schema_version = "1.9"
trg_id = "trg_array_gesvd_operate_001"
rg_ref = "proto/modeling/array_gesvd_operate/array_gesvd_operate.rg"
site_id = "array_gesvd_operate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:b4090acfa4e550bdab466b2dd2f6593151c0010ffc8bd2bd2ef1dec291e05ce3"

[[edges]]
edge_id = "e001"
caller_symbol = "array_gesvd_operate::gesvd_owned"
caller_file = "impl/modeling/array_gesvd_operate/array_gesvd_operate.cpp"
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
caller_symbol = "array_gesvd_operate::gesvd_owned"
caller_file = "impl/modeling/array_gesvd_operate/array_gesvd_operate.cpp"
caller_line = 77
callee_symbol = "conn_modeling_backend::adapt_forward_hot"
callee_site = "protocol_adapt_forward"
bond_id = "conn_modeling_backend"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 7
target_end_line = 9
