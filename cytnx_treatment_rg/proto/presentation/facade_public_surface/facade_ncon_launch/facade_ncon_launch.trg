[header]
schema_version = "1.9"
trg_id = "trg_facade_ncon_launch_001"
rg_ref = "proto/presentation/facade_public_surface/facade_ncon_launch/facade_ncon_launch.rg"
site_id = "facade_ncon_launch"
law_rank = 0
lang = "cpp"
source_digest = "sha256:414d9037b42ee676bb5b7761e2bd15bba04d66ad2ff97c8fef64949668ccd20e"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::ncon"
caller_file = "impl/presentation/facade_public_surface/facade_ncon_launch/facade_ncon_launch.hpp"
caller_line = 10
callee_symbol = "cytnx::ncon"
callee_site = "facade_ncon_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_ncon_launch/facade_ncon_launch.hpp"
target_start_line = 10
target_end_line = 10
