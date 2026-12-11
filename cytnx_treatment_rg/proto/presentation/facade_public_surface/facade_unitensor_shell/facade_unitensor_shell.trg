[header]
schema_version = "1.9"
trg_id = "trg_facade_unitensor_shell_001"
rg_ref = "proto/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.rg"
site_id = "facade_unitensor_shell"
law_rank = 0
lang = "cpp"
source_digest = "sha256:a89915ac1af1af3b9a954ed73df9c31ddad18f378051393bcd931055629ff7f4"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::UniTensor::clone"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init.cpp"
caller_line = 613
callee_symbol = "cytnx::UniTensor::require_init"
callee_site = "facade_unitensor_shell"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init.cpp"
target_start_line = 206
target_end_line = 208

[[edges]]
edge_id = "e002"
caller_symbol = "cytnx::UniTensor::shape"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init.cpp"
caller_line = 405
callee_symbol = "cytnx::UniTensor::require_init"
callee_site = "facade_unitensor_shell"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init.cpp"
target_start_line = 206
target_end_line = 208

[[edges]]
edge_id = "e003"
caller_symbol = "cytnx::UniTensor::same_data"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init.cpp"
caller_line = 647
callee_symbol = "cytnx::UniTensor::require_init"
callee_site = "facade_unitensor_shell"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init.cpp"
target_start_line = 206
target_end_line = 208

[[edges]]
edge_id = "e004"
caller_symbol = "cytnx::UniTensor::init"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init.cpp"
caller_line = 252
callee_symbol = "identity_layout"
callee_site = "facade_unitensor_shell"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init.cpp"
target_start_line = 21
target_end_line = 31
