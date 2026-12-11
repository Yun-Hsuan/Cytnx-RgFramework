[header]
schema_version = "1.9"
trg_id = "trg_facade_unitensor_layout_001"
rg_ref = "proto/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.rg"
site_id = "facade_unitensor_layout"
law_rank = 0
lang = "cpp"
source_digest = "sha256:d4a97a1d39c043c7e33baa7544d18c767717821bd415896ae58dc8414f3418ac"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::UniTensor::permute"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.cpp"
caller_line = 93
callee_symbol = "cytnx::UniTensor::permute_"
callee_site = "facade_unitensor_layout"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.cpp"
target_start_line = 45
target_end_line = 87

[[edges]]
edge_id = "e002"
caller_symbol = "cytnx::UniTensor::contiguous"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.cpp"
caller_line = 121
callee_symbol = "cytnx::UniTensor::contiguous_"
callee_site = "facade_unitensor_layout"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.cpp"
target_start_line = 127
target_end_line = 156

[[edges]]
edge_id = "e003"
caller_symbol = "cytnx::UniTensor::reshape_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.cpp"
caller_line = 121
callee_symbol = "cytnx::UniTensor::contiguous_"
callee_site = "facade_unitensor_layout"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.cpp"
target_start_line = 127
target_end_line = 156

[[edges]]
edge_id = "e004"
caller_symbol = "cytnx::UniTensor::reshape"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.cpp"
caller_line = 154
callee_symbol = "cytnx::UniTensor::reshape_"
callee_site = "facade_unitensor_layout"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.cpp"
target_start_line = 158
target_end_line = 215

[[edges]]
edge_id = "e005"
caller_symbol = "cytnx::UniTensor::flatten_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.cpp"
caller_line = 121
callee_symbol = "cytnx::UniTensor::contiguous_"
callee_site = "facade_unitensor_layout"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.cpp"
target_start_line = 127
target_end_line = 156

[[edges]]
edge_id = "e006"
caller_symbol = "cytnx::UniTensor::contiguous_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.cpp"
caller_line = 143
callee_symbol = "cytnx::UniTensor::storage_index"
callee_site = "facade_unitensor_shell"
bond_id = "edge_layout_to_unitensor"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_state_read/unitensor_state_read.cpp"
target_start_line = 24
target_end_line = 38

[[edges]]
edge_id = "e007"
caller_symbol = "cytnx::UniTensor::permute_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.cpp"
caller_line = 47
callee_symbol = "cytnx::UniTensor::require_init"
callee_site = "facade_unitensor_shell"
bond_id = "edge_layout_to_unitensor"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init.cpp"
target_start_line = 206
target_end_line = 208
