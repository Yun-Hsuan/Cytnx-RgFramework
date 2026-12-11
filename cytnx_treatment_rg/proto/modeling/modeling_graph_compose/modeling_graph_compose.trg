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
caller_line = 15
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
caller_line = 16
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
caller_line = 17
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
caller_symbol = "modeling_graph_compose::wire_invm"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 18
callee_symbol = "invm_owned"
callee_site = "array_invm_operate"
bond_id = "edge_compose_to_invm"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_invm_operate/array_invm_operate.hpp"
target_start_line = 12
target_end_line = 12

[[edges]]
edge_id = "e005"
caller_symbol = "modeling_graph_compose::wire_qr"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 19
callee_symbol = "qr_owned"
callee_site = "array_qr_operate"
bond_id = "edge_compose_to_qr"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_qr_operate/array_qr_operate.hpp"
target_start_line = 14
target_end_line = 14

[[edges]]
edge_id = "e006"
caller_symbol = "modeling_graph_compose::wire_gesvd"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 20
callee_symbol = "gesvd_owned"
callee_site = "array_gesvd_operate"
bond_id = "edge_compose_to_gesvd"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_gesvd_operate/array_gesvd_operate.hpp"
target_start_line = 16
target_end_line = 16

[[edges]]
edge_id = "e007"
caller_symbol = "modeling_graph_compose::wire_svd"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 21
callee_symbol = "svd_owned"
callee_site = "array_svd_operate"
bond_id = "edge_compose_to_svd"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_svd_operate/array_svd_operate.hpp"
target_start_line = 16
target_end_line = 16

[[edges]]
edge_id = "e008"
caller_symbol = "modeling_graph_compose::wire_eigh"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 22
callee_symbol = "eigh_owned"
callee_site = "array_eigh_operate"
bond_id = "edge_compose_to_eigh"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_eigh_operate/array_eigh_operate.hpp"
target_start_line = 15
target_end_line = 15

[[edges]]
edge_id = "e009"
caller_symbol = "modeling_graph_compose::wire_eig"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 23
callee_symbol = "eig_owned"
callee_site = "array_eig_operate"
bond_id = "edge_compose_to_eig"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_eig_operate/array_eig_operate.hpp"
target_start_line = 16
target_end_line = 16

[[edges]]
edge_id = "e010"
caller_symbol = "modeling_graph_compose::wire_lstsq"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 24
callee_symbol = "lstsq_owned"
callee_site = "array_lstsq_operate"
bond_id = "edge_compose_to_lstsq"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_lstsq_operate/array_lstsq_operate.hpp"
target_start_line = 16
target_end_line = 16

[[edges]]
edge_id = "e011"
caller_symbol = "modeling_graph_compose::wire_pair"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 25
callee_symbol = "pair_compose"
callee_site = "array_pair_compose"
bond_id = "edge_compose_to_pair"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_pair_compose/array_pair_compose.hpp"
target_start_line = 6
target_end_line = 8

[[edges]]
edge_id = "e012"
caller_symbol = "modeling_graph_compose::wire_sv_truncate"
caller_file = "impl/modeling/modeling_graph_compose/modeling_graph_compose.hpp"
caller_line = 26
callee_symbol = "sv_truncate"
callee_site = "array_sv_truncate"
bond_id = "edge_compose_to_sv_trunc"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_sv_truncate/array_sv_truncate.hpp"
target_start_line = 8
target_end_line = 9
