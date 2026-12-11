[header]
schema_version = "1.9"
trg_id = "trg_fastpath_table_registry_001"
rg_ref = "proto/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_table_registry.rg"
site_id = "fastpath_table_registry"
law_rank = 0
lang = "cpp"
source_digest = "sha256:d6cba4375e6c76f1e3da31a599c07c82290a74c15a2cf4bd60b80b82349f0046"

[[edges]]
edge_id = "e001"
caller_symbol = "kernel::dispatch_fastpath"
caller_file = "impl/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_table_registry.cpp"
caller_line = 30
callee_symbol = "k_fastpath_table"
callee_site = "fastpath_table_registry"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_table_registry.cpp"
target_start_line = 9
target_end_line = 9
