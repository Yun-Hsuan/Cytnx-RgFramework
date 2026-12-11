[header]
schema_version = "1.9"
trg_id = "trg_array_fill_operate_001"
rg_ref = "proto/modeling/array_fill_operate/array_fill_operate.rg"
site_id = "array_fill_operate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:ead5c0148ae68544f3d81ebaeef36c4d55d08585c592fa70d9a3a0e8b0fa069e"

[[edges]]
edge_id = "e001"
caller_symbol = "array_fill_operate::eye"
caller_file = "impl/modeling/array_fill_operate/array_fill_operate.cpp"
caller_line = 30
callee_symbol = "array_fill_operate::eye"
callee_site = "array_fill_operate"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_fill_operate/array_fill_operate.cpp"
target_start_line = 29
target_end_line = 39

[[edges]]
edge_id = "e002"
caller_symbol = "array_fill_operate::ones"
caller_file = "impl/modeling/array_fill_operate/array_fill_operate.cpp"
caller_line = 42
callee_symbol = "array_fill_operate::ones"
callee_site = "array_fill_operate"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_fill_operate/array_fill_operate.cpp"
target_start_line = 41
target_end_line = 47

[[edges]]
edge_id = "e003"
caller_symbol = "array_fill_operate::normal"
caller_file = "impl/modeling/array_fill_operate/array_fill_operate.cpp"
caller_line = 50
callee_symbol = "array_fill_operate::normal"
callee_site = "array_fill_operate"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_fill_operate/array_fill_operate.cpp"
target_start_line = 49
target_end_line = 65

[[edges]]
edge_id = "e004"
caller_symbol = "array_fill_operate::uniform_"
caller_file = "impl/modeling/array_fill_operate/array_fill_operate.cpp"
caller_line = 68
callee_symbol = "array_fill_operate::uniform_"
callee_site = "array_fill_operate"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_fill_operate/array_fill_operate.cpp"
target_start_line = 68
target_end_line = 78
