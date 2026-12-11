[header]
schema_version = "1.9"
trg_id = "trg_network_order_search_001"
rg_ref = "proto/presentation/facade_public_surface/facade_network_launch/_topo_network_order_search/network_order_search.rg"
site_id = "network_order_search"
law_rank = 0
lang = "cpp"
source_digest = "sha256:806fc70c4811689583cb86dee46f6bf2b44349f5ccf9214991abf45385ee730f"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::Network::get_optimal_order"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_order_search/network_order_search.cpp"
caller_line = 453
callee_symbol = "cytnx::Network::get_optimal_order"
callee_site = "network_order_search"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_order_search/network_order_search.cpp"
target_start_line = 1
target_end_line = 1
