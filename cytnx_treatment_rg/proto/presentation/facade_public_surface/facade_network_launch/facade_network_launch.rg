[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_network_launch.hpp"
role = "ADAPTER"
site_id = "facade_network_launch"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "network"
action = "launch"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_network_to_unitensor"
reason = "Network reads UniTensor public methods and contracts pairs with UniTensor::contract."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_network_to_bond"
reason = "Network throws public error."

[[allowed_imports]]
target = "<string>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Network names and labels."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Network tensor slots."

[[allowed_imports]]
target = "<memory>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Shared Network state."

[[allowed_imports]]
target = "<cstdint>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<map>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_order_search/network_order_search.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_parse_text/network_parse_text.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "<fstream>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<iostream>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<stack>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::Network"
inputs = ["fname", "network_type"]
outputs = ["Network"]
intent = "Public labeled tensor-network skeleton."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::operator="
inputs = ["rhs"]
outputs = ["Network"]
intent = "Share the source Network state."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::from_file"
inputs = ["fname", "network_type"]
outputs = ["void"]
intent = "Read at most 1024 lines of network text and parse them."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::from_string"
inputs = ["contents", "network_type"]
outputs = ["void"]
intent = "Parse network description lines."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::contract"
inputs = ["tensors", "tout", "alias", "contract_order"]
outputs = ["Network"]
intent = "Build a Regular Network from tensors, aliases, output labels, and optional order."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::contract_plan"
inputs = ["tensors", "tout", "alias", "contract_order"]
outputs = ["void"]
intent = "Plan a Regular Network from tensors and store the inputs."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::rm_uni_tensor"
inputs = ["name"]
outputs = ["void"]
intent = "Clear one stored tensor slot."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::rm_uni_tensors"
inputs = ["names"]
outputs = ["void"]
intent = "Clear several stored tensor slots."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::put_uni_tensor"
inputs = ["name", "tensor", "label_order"]
outputs = ["void"]
intent = "Store a tensor. A non-empty label order permutes a copy first."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::permute"
inputs = ["name", "label_order"]
outputs = ["void"]
intent = "Permute a stored tensor by the given label order."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::put_uni_tensors"
inputs = ["names", "tensors"]
outputs = ["void"]
intent = "Store several named tensors."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::get_optimal_order"
inputs = ["network_type"]
outputs = ["string"]
intent = "Search an order over placed tensor shapes."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::get_order"
inputs = []
outputs = ["string"]
intent = "Return the stored order line, or the missing-order message."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::set_order"
inputs = ["optimal", "contract_order"]
outputs = ["void"]
intent = "Store the optimal order or the given order."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::launch"
inputs = ["network_type"]
outputs = ["UniTensor"]
intent = "Relabel stored tensors, contract pairs with UniTensor::contract, and permute to TOUT."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::construct"
inputs = ["alias", "labels", "outlabel", "outrk", "order", "optim", "network_type"]
outputs = ["void"]
intent = "Build a Regular Network from aliases and labels."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::clear"
inputs = []
outputs = ["void"]
intent = "Clear stored network state."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::clone"
inputs = []
outputs = ["Network"]
intent = "Copy the network description."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::print_net"
inputs = []
outputs = ["void"]
intent = "Print the network description."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::save_file"
inputs = ["fname"]
outputs = ["void"]
intent = "Write the network text description."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_CONFIG"
time_complexity = "O(n)"
space_complexity = "O(n)"

[memory_and_effects]
memory_policy = "HEAP_ALLOWED"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "OWNED_STATE_MUTATION"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "THROW_TYPED_ERROR"
error_domain = "cytnx::error"
