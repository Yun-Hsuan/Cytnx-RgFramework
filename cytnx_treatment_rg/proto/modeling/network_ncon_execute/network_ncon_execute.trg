[header]
schema_version = "1.9"
trg_id = "trg_network_ncon_execute_001"
rg_ref = "proto/modeling/network_ncon_execute/network_ncon_execute.rg"
site_id = "network_ncon_execute"
law_rank = 0
lang = "cpp"
source_digest = "sha256:b65b8ea314a13161162788795cd66b81ac8651fe10a35850ef48015fc9d394c7"

[[edges]]
edge_id = "e001"
caller_symbol = "network_ncon_execute::ncon_dense_f64"
caller_file = "impl/modeling/network_ncon_execute/network_ncon_execute.cpp"
caller_line = 127
callee_symbol = "unitensor_pair_contract::contract_pair_owned"
callee_site = "unitensor_pair_contract"
bond_id = "edge_ncon_to_contract"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/unitensor_pair_contract/unitensor_pair_contract.cpp"
target_start_line = 139
target_end_line = 321
