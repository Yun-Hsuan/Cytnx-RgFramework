[header]
schema_version = "1.9"
trg_id = "trg_op_fastpath_execute_001"
rg_ref = "proto/kernel_backend/op_fastpath_execute/op_fastpath_execute.rg"
site_id = "op_fastpath_execute"
law_rank = 0
lang = "cpp"
source_digest = "sha256:e8c288f5c8934dcdd72f5454ac4bcede172f596685adcb2aec637444139e81c8"

[[edges]]
edge_id = "e001"
caller_symbol = "kernel::execute"
caller_file = "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.cpp"
caller_line = 10
callee_symbol = "dispatch_fastpath"
callee_site = "fastpath_table_registry"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_handler_api.hpp"
target_start_line = 61
target_end_line = 61
