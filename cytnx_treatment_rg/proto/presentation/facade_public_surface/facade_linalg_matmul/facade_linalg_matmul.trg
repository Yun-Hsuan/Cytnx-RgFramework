[header]
schema_version = "1.9"
trg_id = "trg_facade_linalg_matmul_001"
rg_ref = "proto/presentation/facade_public_surface/facade_linalg_matmul/facade_linalg_matmul.rg"
site_id = "facade_linalg_matmul"
law_rank = 0
lang = "cpp"
source_digest = "sha256:0a26be970b656d4177eb9059c28d220218b9540941523ed6e80de9746a435271"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::linalg::matmul"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_matmul/facade_linalg_matmul.hpp"
caller_line = 7
callee_symbol = "cytnx::linalg::matmul"
callee_site = "facade_linalg_matmul"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_matmul/facade_linalg_matmul.hpp"
target_start_line = 7
target_end_line = 7
