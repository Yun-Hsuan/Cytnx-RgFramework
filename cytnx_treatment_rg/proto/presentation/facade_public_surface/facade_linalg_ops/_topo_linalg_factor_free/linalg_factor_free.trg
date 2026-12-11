[header]
schema_version = "1.9"
trg_id = "trg_linalg_factor_free_001"
rg_ref = "proto/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_factor_free/linalg_factor_free.rg"
site_id = "linalg_factor_free"
law_rank = 0
lang = "cpp"
source_digest = "sha256:873549a99a5dac6f1c5a10ef336c8ab15786b00529eb067838df22d04d8fc068"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::linalg::svd"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_factor_free/linalg_factor_free.cpp"
caller_line = 417
callee_symbol = "cytnx::linalg::svd"
callee_site = "linalg_factor_free"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_factor_free/linalg_factor_free.cpp"
target_start_line = 417
target_end_line = 419
