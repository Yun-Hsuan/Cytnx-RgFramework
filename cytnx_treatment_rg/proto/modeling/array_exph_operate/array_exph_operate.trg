[header]
schema_version = "1.9"
trg_id = "trg_array_exph_operate_001"
rg_ref = "proto/modeling/array_exph_operate/array_exph_operate.rg"
site_id = "array_exph_operate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:fdab9c602ee2ce7cda026c4573f8059ef26ae98d0a85ce4020ac089c1d3a4024"

[[edges]]
edge_id = "e001"
caller_symbol = "array_exph_operate::exph_owned"
caller_file = "impl/modeling/array_exph_operate/array_exph_operate.cpp"
caller_line = 25
callee_symbol = "eigh_owned"
callee_site = "array_eigh_operate"
bond_id = "edge_exph_to_eigh"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_eigh_operate/array_eigh_operate.hpp"
target_start_line = 15
target_end_line = 15
