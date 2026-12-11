[header]
schema_version = "1.9"
trg_id = "trg_array_svd_operate_001"
rg_ref = "proto/modeling/array_svd_operate/array_svd_operate.rg"
site_id = "array_svd_operate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:c89e62a63e2fe18dd1aca63a0dcd9badd774126c3ee81a291ffd1bef42da7185"

[[edges]]
edge_id = "e001"
caller_symbol = "array_svd_operate::svd_owned"
caller_file = "impl/modeling/array_svd_operate/array_svd_operate.cpp"
caller_line = 47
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
caller_symbol = "array_svd_operate::svd_owned"
caller_file = "impl/modeling/array_svd_operate/array_svd_operate.cpp"
caller_line = 78
callee_symbol = "conn_modeling_backend::adapt_forward_hot"
callee_site = "protocol_adapt_forward"
bond_id = "conn_modeling_backend"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 7
target_end_line = 9

[[edges]]
edge_id = "e003"
caller_symbol = "array_svd_operate::svd_truncate_owned"
caller_file = "impl/modeling/array_svd_operate/array_svd_operate.cpp"
caller_line = 93
callee_symbol = "sv_truncate"
callee_site = "array_sv_truncate"
bond_id = "edge_svd_to_sv_trunc"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_sv_truncate/array_sv_truncate.hpp"
target_start_line = 8
target_end_line = 9

[[edges]]
edge_id = "e004"
caller_symbol = "array_svd_operate::svd_truncate_owned"
caller_file = "impl/modeling/array_svd_operate/array_svd_operate.cpp"
caller_line = 93
callee_symbol = "sv_truncate"
callee_site = "array_sv_truncate"
bond_id = "edge_svd_to_sv_trunc"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_sv_truncate/array_sv_truncate.hpp"
target_start_line = 8
target_end_line = 9
