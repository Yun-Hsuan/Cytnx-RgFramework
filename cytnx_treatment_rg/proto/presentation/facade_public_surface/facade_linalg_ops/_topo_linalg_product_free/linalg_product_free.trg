[header]
schema_version = "1.9"
trg_id = "trg_linalg_product_free_001"
rg_ref = "proto/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_product_free/linalg_product_free.rg"
site_id = "linalg_product_free"
law_rank = 0
lang = "cpp"
source_digest = "sha256:d0254c6d01ffc605bb9474cd633ca57a5b3c2cecf962f43d6ef8b8f29b833d60"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::linalg::kron"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_product_free/linalg_product_free.cpp"
caller_line = 112
callee_symbol = "cytnx::linalg::kron"
callee_site = "linalg_product_free"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_product_free/linalg_product_free.cpp"
target_start_line = 112
target_end_line = 165
