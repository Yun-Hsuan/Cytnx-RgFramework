[header]
schema_version = "1.9"
trg_id = "trg_unitensor_identity_state_001"
rg_ref = "proto/modeling/unitensor_identity_state/unitensor_identity_state.rg"
site_id = "unitensor_identity_state"
law_rank = 0
lang = "cpp"
source_digest = "sha256:a1487dd49cb9bf5d38ea885e49f2f94d2e1d488f23ab72952fde12f751981b30"

[[edges]]
edge_id = "e001"
caller_symbol = "unitensor_identity_state::init_identity"
caller_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
caller_line = 33
callee_symbol = "validate_bond_space"
callee_site = "bond_space_validate"
bond_id = "edge_identity_to_bond"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/bond_space_validate/bond_space_validate.hpp"
target_start_line = 7
target_end_line = 14

[[edges]]
edge_id = "e002"
caller_symbol = "unitensor_identity_state::init_identity"
caller_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
caller_line = 38
callee_symbol = "scan_symmetry"
callee_site = "symmetry_rule_validate"
bond_id = "edge_identity_to_symmetry"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/symmetry_rule_validate/symmetry_rule_validate.hpp"
target_start_line = 14
target_end_line = 42

[[edges]]
edge_id = "e003"
caller_symbol = "unitensor_identity_state::init_identity"
caller_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
caller_line = 53
callee_symbol = "any_bond_has_qnums"
callee_site = "bond_space_validate"
bond_id = "edge_identity_to_bond"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/bond_space_validate/bond_space_validate.hpp"
target_start_line = 16
target_end_line = 22
