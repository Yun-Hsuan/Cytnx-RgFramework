[header]
schema_version = "1.9"
trg_id = "trg_array_matrix_multiply_001"
rg_ref = "proto/modeling/array_matrix_multiply/array_matrix_multiply.rg"
site_id = "array_matrix_multiply"
law_rank = 0
lang = "cpp"
source_digest = "sha256:e2c46be7069dbf949aad468669d6c08b94cf4765bb9ff3f29b79e1c2306b95a9"

[[edges]]
edge_id = "e001"
caller_symbol = "array_matrix_multiply::matmul_owned"
caller_file = "impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp"
caller_line = 26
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
caller_symbol = "array_matrix_multiply::matmul_owned"
caller_file = "impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp"
caller_line = 41
callee_symbol = "conn_modeling_backend::adapt_forward_hot"
callee_site = "protocol_adapt_forward"
bond_id = "conn_modeling_backend"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 7
target_end_line = 8

[[edges]]
edge_id = "e003"
caller_symbol = "array_matrix_multiply::matmul"
caller_file = "impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp"
caller_line = 46
callee_symbol = "array_matrix_multiply::matmul_owned"
callee_site = "array_matrix_multiply"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp"
target_start_line = 9
target_end_line = 43
