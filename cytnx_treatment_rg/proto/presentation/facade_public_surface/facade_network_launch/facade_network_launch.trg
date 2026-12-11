[header]
schema_version = "1.9"
trg_id = "trg_facade_network_launch_001"
rg_ref = "proto/presentation/facade_public_surface/facade_network_launch/facade_network_launch.rg"
site_id = "facade_network_launch"
law_rank = 0
lang = "cpp"
source_digest = "sha256:624d27901727fdfd36bd9acc7bbb7cfe0c550047578e58cc4c65a1c481c65734"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::Network"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 16
callee_symbol = "cytnx::Network"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 16
target_end_line = 16

[[edges]]
edge_id = "e002"
caller_symbol = "cytnx::Network::operator="
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 20
callee_symbol = "cytnx::Network::operator="
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 20
target_end_line = 20

[[edges]]
edge_id = "e003"
caller_symbol = "cytnx::Network::from_file"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 23
callee_symbol = "cytnx::Network::from_file"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 23
target_end_line = 23

[[edges]]
edge_id = "e004"
caller_symbol = "cytnx::Network::from_string"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 24
callee_symbol = "cytnx::Network::from_string"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 24
target_end_line = 24

[[edges]]
edge_id = "e005"
caller_symbol = "cytnx::Network::contract"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 26
callee_symbol = "cytnx::Network::contract"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 26
target_end_line = 26

[[edges]]
edge_id = "e006"
caller_symbol = "cytnx::Network::contract_plan"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 29
callee_symbol = "cytnx::Network::contract_plan"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 29
target_end_line = 29

[[edges]]
edge_id = "e007"
caller_symbol = "cytnx::Network::rm_uni_tensor"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 33
callee_symbol = "cytnx::Network::rm_uni_tensor"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 33
target_end_line = 33

[[edges]]
edge_id = "e008"
caller_symbol = "cytnx::Network::rm_uni_tensors"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 35
callee_symbol = "cytnx::Network::rm_uni_tensors"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 35
target_end_line = 35

[[edges]]
edge_id = "e009"
caller_symbol = "cytnx::Network::put_uni_tensor"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 37
callee_symbol = "cytnx::Network::put_uni_tensor"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 37
target_end_line = 37

[[edges]]
edge_id = "e010"
caller_symbol = "cytnx::Network::permute"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 41
callee_symbol = "cytnx::Network::permute"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 41
target_end_line = 41

[[edges]]
edge_id = "e011"
caller_symbol = "cytnx::Network::put_uni_tensors"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 42
callee_symbol = "cytnx::Network::put_uni_tensors"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 42
target_end_line = 42

[[edges]]
edge_id = "e012"
caller_symbol = "cytnx::Network::get_optimal_order"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 45
callee_symbol = "cytnx::Network::get_optimal_order"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 45
target_end_line = 45

[[edges]]
edge_id = "e013"
caller_symbol = "cytnx::Network::get_order"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 46
callee_symbol = "cytnx::Network::get_order"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 46
target_end_line = 46

[[edges]]
edge_id = "e014"
caller_symbol = "cytnx::Network::set_order"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 47
callee_symbol = "cytnx::Network::set_order"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 47
target_end_line = 47

[[edges]]
edge_id = "e015"
caller_symbol = "cytnx::Network::launch"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 48
callee_symbol = "cytnx::Network::launch"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 48
target_end_line = 48

[[edges]]
edge_id = "e016"
caller_symbol = "cytnx::Network::construct"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 50
callee_symbol = "cytnx::Network::construct"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 50
target_end_line = 50

[[edges]]
edge_id = "e017"
caller_symbol = "cytnx::Network::clear"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 55
callee_symbol = "cytnx::Network::clear"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 55
target_end_line = 55

[[edges]]
edge_id = "e018"
caller_symbol = "cytnx::Network::clone"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 56
callee_symbol = "cytnx::Network::clone"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 56
target_end_line = 56

[[edges]]
edge_id = "e019"
caller_symbol = "cytnx::Network::print_net"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 57
callee_symbol = "cytnx::Network::print_net"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 57
target_end_line = 57

[[edges]]
edge_id = "e020"
caller_symbol = "cytnx::Network::save_file"
caller_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
caller_line = 58
callee_symbol = "cytnx::Network::save_file"
callee_site = "facade_network_launch"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
target_start_line = 58
target_end_line = 58
