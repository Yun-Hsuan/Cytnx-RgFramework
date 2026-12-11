[header]
schema_version = "1.9"
trg_id = "trg_array_pair_compose_001"
rg_ref = "proto/modeling/array_pair_compose/array_pair_compose.rg"
site_id = "array_pair_compose"
law_rank = 0
lang = "cpp"
source_digest = "sha256:618c9c7d003b4a2bfbcd61f0f771a9973ace9fac42c8cb827980904f030454a4"

[[edges]]
edge_id = "e001"
caller_symbol = "array_pair_compose::pair_compose"
caller_file = "impl/modeling/array_pair_compose/array_pair_compose.hpp"
caller_line = 7
callee_symbol = "matmul_owned"
callee_site = "array_matrix_multiply"
bond_id = "edge_pair_to_matmul"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
target_start_line = 19
target_end_line = 19
