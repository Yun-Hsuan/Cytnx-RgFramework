[identity]
schema_type = "RG"
state = "FRACTURE_VERIFY"
law_rank = 0
target_node = "network_order_search.cpp"
role = "ADAPTER"
site_id = "network_order_search"
human_audit = "PENDING"

[identity.cka_binding]
domain = "network"
aggregate = "order"
action = "search"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_network_to_unitensor"
reason = "Order search reads placed tensor labels and shapes."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_network_to_bond"
reason = "Order search throws public error."

[[allowed_imports]]
target = "<string>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_order_search/network_order_search.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "<algorithm>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<map>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<utility>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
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
symbol = "cytnx::Network::get_optimal_order"
inputs = ["network_type"]
outputs = ["string"]
intent = "Search an order over placed tensor shapes."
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
