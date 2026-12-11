[header]
schema_version = "1.9"
trg_id = "trg_array_kron_operate_001"
rg_ref = "proto/modeling/array_kron_operate/array_kron_operate.rg"
site_id = "array_kron_operate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:6382b754caa097848d10c93ede92e8f7931e4b3691334b6766673d8668d029bb"

[[edges]]
edge_id = "e001"
caller_symbol = "array_kron_operate::kron_owned"
caller_file = "impl/modeling/array_kron_operate/array_kron_operate.cpp"
caller_line = 10
callee_symbol = "array_kron_operate::kron_owned"
callee_site = "array_kron_operate"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_kron_operate/array_kron_operate.cpp"
target_start_line = 10
target_end_line = 52
