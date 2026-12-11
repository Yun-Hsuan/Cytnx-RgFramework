[header]
schema_version = "1.9"
trg_id = "trg_linalg_krylov_free_001"
rg_ref = "proto/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_krylov_free/linalg_krylov_free.rg"
site_id = "linalg_krylov_free"
law_rank = 0
lang = "cpp"
source_digest = "sha256:9e46880a8d17f07c6ad1c92a60da108c9c70a36240ced4594d68690aabbfb547"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::linalg::arnoldi"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_krylov_free/linalg_krylov_free.cpp"
caller_line = 323
callee_symbol = "cytnx::linalg::arnoldi"
callee_site = "linalg_krylov_free"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_krylov_free/linalg_krylov_free.cpp"
target_start_line = 323
target_end_line = 335
