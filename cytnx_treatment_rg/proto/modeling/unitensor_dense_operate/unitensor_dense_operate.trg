[header]
schema_version = "1.9"
trg_id = "trg_unitensor_dense_operate_001"
rg_ref = "proto/modeling/unitensor_dense_operate/unitensor_dense_operate.rg"
site_id = "unitensor_dense_operate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:0a1d5ad320afa279fd4021c923588a7f1c9762fa2b68a5d95454fb71b4db93c6"

[[edges]]
edge_id = "e001"
caller_symbol = "unitensor_dense_operate::contiguous_owned"
caller_file = "impl/modeling/unitensor_dense_operate/unitensor_dense_operate.cpp"
caller_line = 233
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
caller_symbol = "unitensor_dense_operate::contiguous_owned"
caller_file = "impl/modeling/unitensor_dense_operate/unitensor_dense_operate.cpp"
caller_line = 235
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
caller_symbol = "unitensor_dense_operate::normalize_diag_owned"
caller_file = "impl/modeling/unitensor_dense_operate/unitensor_dense_operate.cpp"
caller_line = 594
callee_symbol = "normalize_diag"
callee_site = "array_diag_operate"
bond_id = "edge_diagut_to_diag"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_diag_operate/array_diag_operate.hpp"
target_start_line = 10
target_end_line = 18

[[edges]]
edge_id = "e004"
caller_symbol = "unitensor_dense_operate::diag_inv_owned"
caller_file = "impl/modeling/unitensor_dense_operate/unitensor_dense_operate.cpp"
caller_line = 610
callee_symbol = "diag_inv"
callee_site = "array_diag_operate"
bond_id = "edge_diagut_to_diag"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_diag_operate/array_diag_operate.hpp"
target_start_line = 21
target_end_line = 30
