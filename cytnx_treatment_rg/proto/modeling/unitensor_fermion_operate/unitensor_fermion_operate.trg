[header]
schema_version = "1.9"
trg_id = "trg_unitensor_fermion_operate_001"
rg_ref = "proto/modeling/unitensor_fermion_operate/unitensor_fermion_operate.rg"
site_id = "unitensor_fermion_operate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:882420c7c8dbc51e119e00104c4fa241184cf47cefca8d11ab1604919e978783"

[[edges]]
edge_id = "e001"
caller_symbol = "unitensor_fermion_operate::init_fparity_rank3_owned"
caller_file = "impl/modeling/unitensor_fermion_operate/unitensor_fermion_operate.cpp"
caller_line = 58
callee_symbol = "modeling::init_identity"
callee_site = "unitensor_identity_state"
bond_id = "edge_fermion_ut_to_identity"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
target_start_line = 20
target_end_line = 68
