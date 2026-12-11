[header]
schema_version = "1.9"
trg_id = "trg_facade_unitensor_factory_001"
rg_ref = "proto/presentation/facade_public_surface/facade_unitensor_factory/facade_unitensor_factory.rg"
site_id = "facade_unitensor_factory"
law_rank = 0
lang = "cpp"
source_digest = "sha256:d4a97a1d39c043c7e33baa7544d18c767717821bd415896ae58dc8414f3418ac"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::UniTensor::zeros"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_factory/facade_unitensor_factory.cpp"
caller_line = 20
callee_symbol = "cytnx::UniTensor::init"
callee_site = "facade_unitensor_shell"
bond_id = "edge_ufactory_to_unitensor"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init.cpp"
target_start_line = 240
target_end_line = 265
