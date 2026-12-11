[header]
schema_version = "1.9"
trg_id = "trg_facade_linalg_ops_001"
rg_ref = "proto/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.rg"
site_id = "facade_linalg_ops"
law_rank = 0
lang = "cpp"
source_digest = "sha256:a178a0f462b84250ee9b2b3ff5eac421bd86eb7aa60aa3c7a192595265659018"

[[edges]]
edge_id = "e002"
caller_symbol = "cytnx::linalg::svd"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 63
callee_symbol = "cytnx::linalg::svd"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 63
target_end_line = 63

[[edges]]
edge_id = "e003"
caller_symbol = "cytnx::linalg::eigh"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 73
callee_symbol = "cytnx::linalg::eigh"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 73
target_end_line = 73

[[edges]]
edge_id = "e004"
caller_symbol = "cytnx::linalg::gemm"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 13
callee_symbol = "cytnx::linalg::gemm"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 13
target_end_line = 13

[[edges]]
edge_id = "e005"
caller_symbol = "cytnx::linalg::gemm_"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 15
callee_symbol = "cytnx::linalg::gemm_"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 15
target_end_line = 15

[[edges]]
edge_id = "e006"
caller_symbol = "cytnx::linalg::gemm_batch"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 16
callee_symbol = "cytnx::linalg::gemm_batch"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 16
target_end_line = 18

[[edges]]
edge_id = "e007"
caller_symbol = "cytnx::linalg::det"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 20
callee_symbol = "cytnx::linalg::det"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 20
target_end_line = 20

[[edges]]
edge_id = "e008"
caller_symbol = "cytnx::linalg::kron"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 21
callee_symbol = "cytnx::linalg::kron"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 21
target_end_line = 22

[[edges]]
edge_id = "e009"
caller_symbol = "cytnx::linalg::dot"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 23
callee_symbol = "cytnx::linalg::dot"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 23
target_end_line = 23

[[edges]]
edge_id = "e010"
caller_symbol = "cytnx::linalg::inv_m"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 24
callee_symbol = "cytnx::linalg::inv_m"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 24
target_end_line = 24

[[edges]]
edge_id = "e011"
caller_symbol = "cytnx::linalg::inv_m_"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 25
callee_symbol = "cytnx::linalg::inv_m_"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 25
target_end_line = 25

[[edges]]
edge_id = "e012"
caller_symbol = "cytnx::linalg::matmul_dg"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 26
callee_symbol = "cytnx::linalg::matmul_dg"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 26
target_end_line = 26

[[edges]]
edge_id = "e013"
caller_symbol = "cytnx::linalg::svd"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 63
callee_symbol = "cytnx::linalg::svd"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 63
target_end_line = 63

[[edges]]
edge_id = "e014"
caller_symbol = "cytnx::linalg::eigh"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 73
callee_symbol = "cytnx::linalg::eigh"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 73
target_end_line = 73

[[edges]]
edge_id = "e015"
caller_symbol = "cytnx::linalg::exp_h"
caller_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
caller_line = 79
callee_symbol = "cytnx::linalg::exp_h"
callee_site = "facade_linalg_ops"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
target_start_line = 79
target_end_line = 79
