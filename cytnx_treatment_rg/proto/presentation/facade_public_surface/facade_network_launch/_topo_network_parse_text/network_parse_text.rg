[identity]
schema_type = "RG"
state = "FRACTURE_VERIFY"
law_rank = 0
target_node = "network_parse_text.cpp"
role = "ADAPTER"
site_id = "network_parse_text"
human_audit = "PENDING"

[identity.cka_binding]
domain = "network"
aggregate = "parse"
action = "text"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_network_to_unitensor"
reason = "Parse leaf reads UniTensor labels and names."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_network_to_bond"
reason = "Parse leaf throws public error."

[[allowed_imports]]
target = "<cstdint>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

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
target = "<algorithm>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<map>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::Network::from_string"
inputs = ["contents", "network_type"]
outputs = ["void"]
intent = "Parse network description lines."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::from_file"
inputs = ["fname", "network_type"]
outputs = ["void"]
intent = "Read network text and parse it."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Network::contract_plan"
inputs = ["tensors", "tout", "alias", "contract_order"]
outputs = ["void"]
intent = "Plan a Regular Network from tensors."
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
