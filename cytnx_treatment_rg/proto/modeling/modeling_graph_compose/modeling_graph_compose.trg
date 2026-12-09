[header]
schema_version = "1.9"
trg_id = "trg_modeling_graph_compose_001"
rg_ref = "proto/modeling/modeling_graph_compose/modeling_graph_compose.rg"
site_id = "modeling_graph_compose"
law_rank = 0
lang = "cpp"
source_digest = "sha256:c891e76f5c362f038a4e15d70a6efccaad4fca52c9de6c514d32ae3fc57e9144"

[[edges]]
edge_id = "e001"
caller_symbol = "modeling_graph_compose::wire_matmul"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 9
callee_symbol = "matmul"
callee_site = "array_matrix_multiply"
bond_id = "edge_compose_to_matmul"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
target_start_line = 9
target_end_line = 9

[[edges]]
edge_id = "e002"
caller_symbol = "modeling_graph_compose::wire_gemm"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 13
callee_symbol = "gemm_owned"
callee_site = "array_gemm_operate"
bond_id = "edge_compose_to_gemm"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_gemm_operate/array_gemm_operate.hpp"
target_start_line = 15
target_end_line = 16

[[edges]]
edge_id = "e003"
caller_symbol = "modeling_graph_compose::wire_det"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 16
callee_symbol = "det_owned"
callee_site = "array_det_operate"
bond_id = "edge_compose_to_det"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_det_operate/array_det_operate.hpp"
target_start_line = 14
target_end_line = 14

[[edges]]
edge_id = "e004"
caller_symbol = "modeling_graph_compose::wire_pair"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 19
callee_symbol = "pair_compose"
callee_site = "array_pair_compose"
bond_id = "edge_compose_to_pair"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_pair_compose/array_pair_compose.hpp"
target_start_line = 6
target_end_line = 8

[[edges]]
edge_id = "e005"
caller_symbol = "modeling_graph_compose::wire_sv_truncate"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 23
callee_symbol = "sv_truncate"
callee_site = "array_sv_truncate"
bond_id = "edge_compose_to_sv_trunc"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_sv_truncate/array_sv_truncate.hpp"
target_start_line = 8
target_end_line = 9
