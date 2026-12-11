[header]
schema_version = "1.9"
trg_id = "trg_layout_dense_contiguous_001"
rg_ref = "proto/memory_layout/layout_dense_contiguous/layout_dense_contiguous.rg"
site_id = "layout_dense_contiguous"
law_rank = 0
lang = "cpp"
source_digest = "sha256:6bf85569b3644aad715de812b6b17ae8b02252e030bebcdadc6d852c3d63b19c"

[[edges]]
edge_id = "e001"
caller_symbol = "layout_dense_contiguous::dtype_nbytes"
caller_file = "impl/memory_layout/layout_dense_contiguous/layout_dense_contiguous.hpp"
caller_line = 5
callee_symbol = "ssot::dtype_nbytes"
callee_site = "schema_layout_define"
bond_id = "bind_memory_ssot"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
target_start_line = 32
target_end_line = 47
