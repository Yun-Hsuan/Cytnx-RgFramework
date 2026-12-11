[header]
schema_version = "1.9"
trg_id = "trg_linop_matvec_apply_001"
rg_ref = "proto/modeling/linop_matvec_apply/linop_matvec_apply.rg"
site_id = "linop_matvec_apply"
law_rank = 0
lang = "cpp"
source_digest = "sha256:6da95a66d17124b2541bea82e618723f9dbab85121a0891eba4e040789330fdf"

[[edges]]
edge_id = "e001"
caller_symbol = "linop_matvec_apply::matvec_dense_f64"
caller_file = "impl/modeling/linop_matvec_apply/linop_matvec_apply.cpp"
caller_line = 40
callee_symbol = "array_matrix_multiply::matmul_owned"
callee_site = "array_matrix_multiply"
bond_id = "edge_linop_to_matmul"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
target_start_line = 19
target_end_line = 19
