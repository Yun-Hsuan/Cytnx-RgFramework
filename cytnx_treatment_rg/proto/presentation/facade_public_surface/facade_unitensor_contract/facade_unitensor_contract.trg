[header]
schema_version = "1.9"
trg_id = "trg_facade_unitensor_contract_001"
rg_ref = "proto/presentation/facade_public_surface/facade_unitensor_contract/facade_unitensor_contract.rg"
site_id = "facade_unitensor_contract"
law_rank = 0
lang = "cpp"
source_digest = "sha256:d4a97a1d39c043c7e33baa7544d18c767717821bd415896ae58dc8414f3418ac"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::UniTensor::contract"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_contract/facade_unitensor_contract.cpp"
caller_line = 114
callee_symbol = "conn_presentation_modeling::adapt_forward_contract_pair"
callee_site = "protocol_adapt_forward"
bond_id = "conn_presentation_modeling"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.cpp"
target_start_line = 152
target_end_line = 165
