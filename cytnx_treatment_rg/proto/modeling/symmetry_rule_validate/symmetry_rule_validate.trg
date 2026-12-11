[header]
schema_version = "1.9"
trg_id = "trg_symmetry_rule_validate_001"
rg_ref = "proto/modeling/symmetry_rule_validate/symmetry_rule_validate.rg"
site_id = "symmetry_rule_validate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:d497cac15e7917eb92af5f8a20da0127d52655f053e56023a03ad21c2f8c8858"

[[edges]]
edge_id = "e001"
caller_symbol = "symmetry_rule_validate::scan_symmetry"
caller_file = "impl/modeling/symmetry_rule_validate/symmetry_rule_validate.hpp"
caller_line = 14
callee_symbol = "symmetry_rule_validate::scan_symmetry"
callee_site = "symmetry_rule_validate"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/symmetry_rule_validate/symmetry_rule_validate.hpp"
target_start_line = 14
target_end_line = 42
