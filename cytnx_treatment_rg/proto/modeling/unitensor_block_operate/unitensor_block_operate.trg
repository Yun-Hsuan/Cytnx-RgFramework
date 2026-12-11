[header]
schema_version = "1.9"
trg_id = "trg_unitensor_block_operate_001"
rg_ref = "proto/modeling/unitensor_block_operate/unitensor_block_operate.rg"
site_id = "unitensor_block_operate"
law_rank = 0
lang = "cpp"
source_digest = "sha256:cc0c3e93bd9956b0095eeea902a4177d593ee680043b97da57d72c741eeb4d5d"

[[edges]]
edge_id = "e001"
caller_symbol = "unitensor_block_operate::init_diag_u1_owned"
caller_file = "impl/modeling/unitensor_block_operate/unitensor_block_operate.cpp"
caller_line = 88
callee_symbol = "modeling::init_identity"
callee_site = "unitensor_identity_state"
bond_id = "edge_block_ut_to_identity"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
target_start_line = 20
target_end_line = 64
