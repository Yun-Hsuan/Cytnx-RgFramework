[header]
schema_version = "1.9"
trg_id = "trg_network_parse_text_001"
rg_ref = "proto/presentation/facade_public_surface/facade_network_launch/_topo_network_parse_text/network_parse_text.rg"
site_id = "network_parse_text"
law_rank = 0
lang = "cpp"
source_digest = "sha256:e5f8d81ea9865bd75eacf60445f7ced7ff59f3e8e2396336cc3609215ed8db49"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::Network::from_string"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_parse_text/network_parse_text.cpp"
caller_line = 184
callee_symbol = "cytnx::Network::from_string"
callee_site = "network_parse_text"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_parse_text/network_parse_text.cpp"
target_start_line = 1
target_end_line = 1

[[edges]]
edge_id = "e002"
caller_symbol = "cytnx::Network::from_file"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_order_search/network_order_search.cpp"
caller_line = 343
callee_symbol = "cytnx::Network::from_file"
callee_site = "network_parse_text"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_parse_text/network_parse_text.cpp"
target_start_line = 1
target_end_line = 1

[[edges]]
edge_id = "e003"
caller_symbol = "cytnx::Network::contract_plan"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_parse_text/network_parse_text.cpp"
caller_line = 226
callee_symbol = "cytnx::Network::contract_plan"
callee_site = "network_parse_text"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_parse_text/network_parse_text.cpp"
target_start_line = 1
target_end_line = 1

[[edges]]
edge_id = "e004"
caller_symbol = "cytnx::Network::construct"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_parse_text/network_parse_text.cpp"
caller_line = 265
callee_symbol = "cytnx::Network::construct"
callee_site = "network_parse_text"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_parse_text/network_parse_text.cpp"
target_start_line = 1
target_end_line = 1
