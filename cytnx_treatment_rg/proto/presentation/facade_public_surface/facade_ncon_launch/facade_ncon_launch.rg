[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_ncon_launch.hpp"
role = "ADAPTER"
site_id = "facade_ncon_launch"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "ncon"
action = "launch"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ncon_to_network"
reason = "ncon constructs a Network and calls Launch."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ncon_to_unitensor"
reason = "ncon reads UniTensor inputs and relabels the result."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ncon_to_bond"
reason = "ncon throws public error."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Tensor list and connect list."

[[allowed_imports]]
target = "<string>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Aliases, labels, and order string."

[[allowed_imports]]
target = "<cstdint>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_ncon_launch/facade_ncon_launch.hpp"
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
target = "<stack>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::ncon"
inputs = ["tensor_list", "connect_list", "check_network", "optimize", "cont_order", "out_labels"]
outputs = ["UniTensor"]
intent = "Build aliases and labels, construct a Network, put inputs, optionally set optimal order, Launch, and relabel."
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
