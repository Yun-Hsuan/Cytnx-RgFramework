[header]
schema_version = "1.9"
trg_id = "trg_physics_operator_build_001"
rg_ref = "proto/modeling/physics_operator_build/physics_operator_build.rg"
site_id = "physics_operator_build"
law_rank = 0
lang = "cpp"
source_digest = "sha256:1a77012bec30758efa5413a10e2f94ef669d009965ecc16956bce50fb2aaef44"

[[edges]]
edge_id = "e001"
caller_symbol = "physics_operator_build::build_pauli"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 39
callee_symbol = "init_identity"
callee_site = "unitensor_identity_state"
bond_id = "edge_physics_to_identity"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
target_start_line = 20
target_end_line = 67

[[edges]]
edge_id = "e002"
caller_symbol = "physics_operator_build::build_hadamard"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 86
callee_symbol = "init_identity"
callee_site = "unitensor_identity_state"
bond_id = "edge_physics_to_identity"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
target_start_line = 20
target_end_line = 67

[[edges]]
edge_id = "e003"
caller_symbol = "physics_operator_build::build_sz_shalf"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 111
callee_symbol = "init_identity"
callee_site = "unitensor_identity_state"
bond_id = "edge_physics_to_identity"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
target_start_line = 20
target_end_line = 67

[[edges]]
edge_id = "e004"
caller_symbol = "physics_operator_build::build_sp_shalf"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 132
callee_symbol = "init_identity"
callee_site = "unitensor_identity_state"
bond_id = "edge_physics_to_identity"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
target_start_line = 20
target_end_line = 67

[[edges]]
edge_id = "e005"
caller_symbol = "physics_operator_build::build_sn_shalf"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 151
callee_symbol = "init_identity"
callee_site = "unitensor_identity_state"
bond_id = "edge_physics_to_identity"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
target_start_line = 20
target_end_line = 67

[[edges]]
edge_id = "e006"
caller_symbol = "physics_operator_build::build_swap"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 179
callee_symbol = "init_identity"
callee_site = "unitensor_identity_state"
bond_id = "edge_physics_to_identity"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
target_start_line = 20
target_end_line = 67

[[edges]]
edge_id = "e007"
caller_symbol = "physics_operator_build::build_toffoli"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 206
callee_symbol = "init_identity"
callee_site = "unitensor_identity_state"
bond_id = "edge_physics_to_identity"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
target_start_line = 20
target_end_line = 67

[[edges]]
edge_id = "e008"
caller_symbol = "physics_operator_build::build_cntl_2q"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 238
callee_symbol = "init_identity"
callee_site = "unitensor_identity_state"
bond_id = "edge_physics_to_identity"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
target_start_line = 20
target_end_line = 67

[[edges]]
edge_id = "e009"
caller_symbol = "physics_operator_build::build_sz_shalf_qn"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 285
callee_symbol = "validate_bond_space"
callee_site = "bond_space_validate"
bond_id = "edge_physics_to_bond"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/bond_space_validate/bond_space_validate.hpp"
target_start_line = 7
target_end_line = 14

[[edges]]
edge_id = "e010"
caller_symbol = "physics_operator_build::build_sz_shalf_qn"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 290
callee_symbol = "scan_symmetry"
callee_site = "symmetry_rule_validate"
bond_id = "edge_physics_to_symmetry"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/symmetry_rule_validate/symmetry_rule_validate.hpp"
target_start_line = 14
target_end_line = 42

[[edges]]
edge_id = "e011"
caller_symbol = "physics_operator_build::build_sz_shalf_qn"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 296
callee_symbol = "init_identity"
callee_site = "unitensor_identity_state"
bond_id = "edge_physics_to_identity"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
target_start_line = 20
target_end_line = 67

[[edges]]
edge_id = "e012"
caller_symbol = "physics_operator_build::build_sp_shalf_qn"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 337
callee_symbol = "validate_bond_space"
callee_site = "bond_space_validate"
bond_id = "edge_physics_to_bond"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/bond_space_validate/bond_space_validate.hpp"
target_start_line = 7
target_end_line = 14

[[edges]]
edge_id = "e013"
caller_symbol = "physics_operator_build::build_sp_shalf_qn"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 342
callee_symbol = "scan_symmetry"
callee_site = "symmetry_rule_validate"
bond_id = "edge_physics_to_symmetry"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/symmetry_rule_validate/symmetry_rule_validate.hpp"
target_start_line = 14
target_end_line = 42

[[edges]]
edge_id = "e014"
caller_symbol = "physics_operator_build::build_sp_shalf_qn"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 348
callee_symbol = "init_identity"
callee_site = "unitensor_identity_state"
bond_id = "edge_physics_to_identity"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
target_start_line = 20
target_end_line = 67

[[edges]]
edge_id = "e015"
caller_symbol = "physics_operator_build::build_sn_shalf_qn"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 391
callee_symbol = "validate_bond_space"
callee_site = "bond_space_validate"
bond_id = "edge_physics_to_bond"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/bond_space_validate/bond_space_validate.hpp"
target_start_line = 7
target_end_line = 14

[[edges]]
edge_id = "e016"
caller_symbol = "physics_operator_build::build_sn_shalf_qn"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 396
callee_symbol = "scan_symmetry"
callee_site = "symmetry_rule_validate"
bond_id = "edge_physics_to_symmetry"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/symmetry_rule_validate/symmetry_rule_validate.hpp"
target_start_line = 14
target_end_line = 42

[[edges]]
edge_id = "e017"
caller_symbol = "physics_operator_build::build_sn_shalf_qn"
caller_file = "impl/modeling/physics_operator_build/physics_operator_build.hpp"
caller_line = 402
callee_symbol = "init_identity"
callee_site = "unitensor_identity_state"
bond_id = "edge_physics_to_identity"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
target_start_line = 20
target_end_line = 67
