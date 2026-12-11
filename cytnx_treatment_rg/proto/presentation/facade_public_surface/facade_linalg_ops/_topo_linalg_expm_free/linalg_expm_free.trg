[header]
schema_version = "1.9"
trg_id = "trg_linalg_expm_free_001"
rg_ref = "proto/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_expm_free/linalg_expm_free.rg"
site_id = "linalg_expm_free"
law_rank = 0
lang = "cpp"
source_digest = "sha256:5c44326425c96976a32ccb450bcbe799b796c2ab37c4111d3965e2b7adca30a1"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::linalg::exp_h"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_expm_free/linalg_expm_free.cpp"
caller_line = 66
callee_symbol = "cytnx::linalg::exp_h"
callee_site = "linalg_expm_free"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_expm_free/linalg_expm_free.cpp"
target_start_line = 58
target_end_line = 103

[[edges]]
edge_id = "e002"
caller_symbol = "cytnx::linalg::exp_h"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_expm_free/linalg_expm_free.cpp"
caller_line = 88
callee_symbol = "cytnx::linalg::eigh"
callee_site = "linalg_expm_free"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_expm_free/linalg_expm_free.cpp"
target_start_line = 80
target_end_line = 80

[[edges]]
edge_id = "e003"
caller_symbol = "cytnx::linalg::exp_h"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_expm_free/linalg_expm_free.cpp"
caller_line = 61
callee_symbol = "cytnx::linalg::matmul"
callee_site = "linalg_expm_free"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_expm_free/linalg_expm_free.cpp"
target_start_line = 93
target_end_line = 93
