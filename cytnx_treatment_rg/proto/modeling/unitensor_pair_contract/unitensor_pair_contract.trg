[header]
schema_version = "1.9"
trg_id = "trg_unitensor_pair_contract_001"
rg_ref = "proto/modeling/unitensor_pair_contract/unitensor_pair_contract.rg"
site_id = "unitensor_pair_contract"
law_rank = 0
lang = "cpp"
source_digest = "sha256:6038c98195b185dfb78462fe70e5937a8efce714b2eedef2304f81a3b2b5e75a"

[[edges]]
edge_id = "e001"
caller_symbol = "unitensor_pair_contract::contract_pair_owned"
caller_file = "impl/modeling/unitensor_pair_contract/unitensor_pair_contract.cpp"
caller_line = 112
callee_symbol = "conn_modeling_planner::adapt_forward_cold"
callee_site = "protocol_adapt_forward"
bond_id = "conn_modeling_planner"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 8
target_end_line = 10

[[edges]]
edge_id = "e002"
caller_symbol = "unitensor_pair_contract::contract_pair_owned"
caller_file = "impl/modeling/unitensor_pair_contract/unitensor_pair_contract.cpp"
caller_line = 129
callee_symbol = "conn_modeling_backend::adapt_forward_hot"
callee_site = "protocol_adapt_forward"
bond_id = "conn_modeling_backend"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 7
target_end_line = 9

[[edges]]
edge_id = "e003"
caller_symbol = "unitensor_pair_contract::contract_pair_owned"
caller_file = "impl/modeling/unitensor_pair_contract/unitensor_pair_contract.cpp"
caller_line = 159
callee_symbol = "to_dense_from_diag_owned"
callee_site = "unitensor_dense_operate"
bond_id = "edge_contract_to_todense"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_dense_operate/unitensor_dense_operate.hpp"
target_start_line = 76
target_end_line = 76

[[edges]]
edge_id = "e004"
caller_symbol = "unitensor_pair_contract::contract_pair_owned"
caller_file = "impl/modeling/unitensor_pair_contract/unitensor_pair_contract.cpp"
caller_line = 170
callee_symbol = "to_dense_from_diag_owned"
callee_site = "unitensor_dense_operate"
bond_id = "edge_contract_to_todense"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_dense_operate/unitensor_dense_operate.hpp"
target_start_line = 76
target_end_line = 76
