[header]
schema_version = "1.9"
trg_id = "trg_build_graph_compose_001"
rg_ref = "proto/packaging/build_graph_compose/build_graph_compose.rg"
site_id = "build_graph_compose"
law_rank = 0
lang = "cmake"
source_digest = "sha256:33866aae3ddfe83efa306718af9a5732a0d00ba64bee50d8e000fa2378e7c153"

[[edges]]
edge_id = "e001"
caller_symbol = "build_graph_compose::root_package"
caller_file = "impl/packaging/build_graph_compose/CMakeLists.txt"
caller_line = 2
callee_symbol = "build_graph_compose::root_package"
callee_site = "build_graph_compose"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/packaging/build_graph_compose/CMakeLists.txt"
target_start_line = 3
target_end_line = 3
