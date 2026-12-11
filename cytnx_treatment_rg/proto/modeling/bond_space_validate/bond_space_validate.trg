[header]
schema_version = "1.9"
trg_id = "trg_bond_space_validate_001"
rg_ref = "proto/modeling/bond_space_validate/bond_space_validate.rg"
site_id = "bond_space_validate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:d86c72172ae0875c78f0269920a3c72f0ba8e6528d1c0d93c9306d0dd80ad373"

[[edges]]
edge_id = "e001"
caller_symbol = "bond_space_validate::validate_bond_space"
caller_file = "impl/modeling/bond_space_validate/bond_space_validate.hpp"
caller_line = 7
callee_symbol = "bond_space_validate::validate_bond_space"
callee_site = "bond_space_validate"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/bond_space_validate/bond_space_validate.hpp"
target_start_line = 7
target_end_line = 14
