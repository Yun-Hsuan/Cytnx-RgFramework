[header]
schema_version = "1.9"
trg_id = "trg_unitensor_state_write_001"
rg_ref = "proto/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_state_write/unitensor_state_write.rg"
site_id = "unitensor_state_write"
law_rank = 0
lang = "cpp"
source_digest = "sha256:995f5c43574531319e082119d8369365b733fa085c642e24400ad606caa7a8c4"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::UniTensor::state_clone"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_state_write/unitensor_state_write.cpp"
caller_line = 16
callee_symbol = "cytnx::Bond::Bond"
callee_site = "facade_bond_space"
bond_id = "edge_shell_to_bond"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 12
target_end_line = 12

[[edges]]
edge_id = "e002"
caller_symbol = "cytnx::UniTensor::state_clone"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_state_write/unitensor_state_write.cpp"
caller_line = 175
callee_symbol = "attach_defaults"
callee_site = "facade_unitensor_shell"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_state_write/unitensor_state_write.cpp"
target_start_line = 11
target_end_line = 24

[[edges]]
edge_id = "e003"
caller_symbol = "cytnx::UniTensor::state_clone"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_state_write/unitensor_state_write.cpp"
caller_line = 179
callee_symbol = "cytnx::UniTensor::sync_meta"
callee_site = "facade_unitensor_shell"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init.cpp"
target_start_line = 217
target_end_line = 238
