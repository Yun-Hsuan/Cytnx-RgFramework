[header]
schema_version = "1.9"
trg_id = "trg_facade_bond_space_001"
rg_ref = "proto/presentation/facade_public_surface/facade_bond_space/facade_bond_space.rg"
site_id = "facade_bond_space"
law_rank = 0
lang = "cpp"
source_digest = "sha256:773e34aefc4dc8c7c5ee199118e3a654d76bb630588715ba418c74c604472910"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::Bond::clone"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 145
callee_symbol = "cytnx::Bond::clone"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 145
target_end_line = 145

[[edges]]
edge_id = "e002"
caller_symbol = "cytnx::Bond::retype"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 133
callee_symbol = "cytnx::Bond::clone"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 145
target_end_line = 145

[[edges]]
edge_id = "e003"
caller_symbol = "cytnx::Bond::retype"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 134
callee_symbol = "cytnx::Bond::set_type"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 116
target_end_line = 123

[[edges]]
edge_id = "e004"
caller_symbol = "cytnx::Bond::redirect"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 139
callee_symbol = "cytnx::Bond::clone"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 145
target_end_line = 145

[[edges]]
edge_id = "e005"
caller_symbol = "cytnx::Bond::combine_bond"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 226
callee_symbol = "cytnx::Bond::clone"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 145
target_end_line = 145

[[edges]]
edge_id = "e006"
caller_symbol = "cytnx::Bond::combine_bond"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 227
callee_symbol = "cytnx::Bond::combine_bond_"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 147
target_end_line = 223

[[edges]]
edge_id = "e007"
caller_symbol = "cytnx::Bond::combine_bond"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 233
callee_symbol = "cytnx::Bond::combine_bond_"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 147
target_end_line = 223

[[edges]]
edge_id = "e008"
caller_symbol = "cytnx::Bond::combine_bonds"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 238
callee_symbol = "cytnx::Bond::combine_bond"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 231
target_end_line = 235

[[edges]]
edge_id = "e009"
caller_symbol = "cytnx::Bond::operator*"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 413
callee_symbol = "cytnx::Bond::combine_bond"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 225
target_end_line = 229

[[edges]]
edge_id = "e010"
caller_symbol = "cytnx::Bond::operator!="
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 411
callee_symbol = "cytnx::Bond::operator=="
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "operator_overload"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 398
target_end_line = 409

[[edges]]
edge_id = "e011"
caller_symbol = "cytnx::Bond::group_duplicates"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 325
callee_symbol = "cytnx::Bond::clone"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 145
target_end_line = 145

[[edges]]
edge_id = "e012"
caller_symbol = "cytnx::Bond"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 15
callee_symbol = "cytnx::Bond::init"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 52
target_end_line = 55

[[edges]]
edge_id = "e013"
caller_symbol = "cytnx::Bond"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 26
callee_symbol = "cytnx::Bond::init"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 57
target_end_line = 84

[[edges]]
edge_id = "e014"
caller_symbol = "cytnx::Symmetry"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
caller_line = 48
callee_symbol = "cytnx::Symmetry::init"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
target_start_line = 50
target_end_line = 67

[[edges]]
edge_id = "e015"
caller_symbol = "cytnx::Symmetry::combine_rule"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
caller_line = 120
callee_symbol = "cytnx::Symmetry::combine_rule_"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
target_start_line = 124
target_end_line = 146

[[edges]]
edge_id = "e016"
caller_symbol = "cytnx::Symmetry::combine_rule"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
caller_line = 150
callee_symbol = "cytnx::Symmetry::combine_rule_"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
target_start_line = 154
target_end_line = 171

[[edges]]
edge_id = "e017"
caller_symbol = "cytnx::Symmetry::reverse_rule"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
caller_line = 189
callee_symbol = "cytnx::Symmetry::reverse_rule_"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
target_start_line = 173
target_end_line = 185

[[edges]]
edge_id = "e018"
caller_symbol = "cytnx::Symmetry::combine_rule_"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
caller_line = 169
callee_symbol = "cytnx::Symmetry::reverse_rule_"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
target_start_line = 173
target_end_line = 185

[[edges]]
edge_id = "e019"
caller_symbol = "cytnx::Symmetry::operator!="
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
caller_line = 254
callee_symbol = "cytnx::Symmetry::operator=="
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "operator_overload"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
target_start_line = 252
target_end_line = 252

[[edges]]
edge_id = "e020"
caller_symbol = "cytnx::Bond::combine_bond_"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 148
callee_symbol = "cytnx::Bond::clone"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 145
target_end_line = 145

[[edges]]
edge_id = "e021"
caller_symbol = "cytnx::Bond::combine_bond_"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 170
callee_symbol = "cytnx::Symmetry::combine_rule_"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
target_start_line = 154
target_end_line = 171

[[edges]]
edge_id = "e022"
caller_symbol = "cytnx::Bond::get_fermion_parity"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 319
callee_symbol = "cytnx::Symmetry::get_fermion_parity"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
target_start_line = 193
target_end_line = 203

[[edges]]
edge_id = "e023"
caller_symbol = "cytnx::Bond::calc_reverse_qnums"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 380
callee_symbol = "cytnx::Symmetry::reverse_rule_"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
target_start_line = 173
target_end_line = 185

[[edges]]
edge_id = "e024"
caller_symbol = "cytnx::Symmetry::zn"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
caller_line = 71
callee_symbol = "cytnx::Symmetry"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "lifecycle_hook"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
target_start_line = 39
target_end_line = 46

[[edges]]
edge_id = "e025"
caller_symbol = "cytnx::Bond::save"
caller_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
caller_line = 390
callee_symbol = "cytnx::Bond::save"
callee_site = "facade_bond_space"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
target_start_line = 386
target_end_line = 388
