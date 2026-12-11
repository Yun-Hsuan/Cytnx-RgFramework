[header]
schema_version = "1.9"
trg_id = "trg_unitensor_block_decompose_001"
rg_ref = "proto/modeling/unitensor_block_decompose/unitensor_block_decompose.rg"
site_id = "unitensor_block_decompose"
law_rank = 0
lang = "cpp"
source_digest = "sha256:286fb0c753be84107878cdc5830b5564b0f966de27b2951ff5c5a5e87f60f0cd"

[[edges]]
edge_id = "e001"
caller_symbol = "unitensor_block_decompose::svd_owned_ut"
caller_file = "impl/modeling/unitensor_block_decompose/unitensor_block_decompose.cpp"
caller_line = 94
callee_symbol = "array_svd_operate::svd_owned"
callee_site = "array_svd_operate"
bond_id = "edge_ut_decomp_to_svd"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_svd_operate/array_svd_operate.hpp"
target_start_line = 16
target_end_line = 17

[[edges]]
edge_id = "e002"
caller_symbol = "unitensor_block_decompose::eigh_owned_ut"
caller_file = "impl/modeling/unitensor_block_decompose/unitensor_block_decompose.cpp"
caller_line = 187
callee_symbol = "array_eigh_operate::eigh_owned"
callee_site = "array_eigh_operate"
bond_id = "edge_ut_decomp_to_eigh"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_eigh_operate/array_eigh_operate.hpp"
target_start_line = 15
target_end_line = 15

[[edges]]
edge_id = "e003"
caller_symbol = "unitensor_block_decompose::svd_truncate_owned_ut"
caller_file = "impl/modeling/unitensor_block_decompose/unitensor_block_decompose.cpp"
caller_line = 119
callee_symbol = "sv_keep_chi"
callee_site = "array_sv_truncate"
bond_id = "edge_ut_decomp_to_sv_trunc"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_sv_truncate/array_sv_truncate.hpp"
target_start_line = 27
target_end_line = 40
