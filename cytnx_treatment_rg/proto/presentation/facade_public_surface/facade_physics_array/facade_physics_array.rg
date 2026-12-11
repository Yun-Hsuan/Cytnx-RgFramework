[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_physics_array.hpp"
role = "ADAPTER"
site_id = "facade_physics_array"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "physics"
action = "array"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_physics_to_unitensor"
reason = "Physics array returns operates on UniTensor."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_physics_array/facade_physics_array.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "<complex>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::physics::pauli_x"
inputs = []
outputs = ["UniTensor"]
intent = "Physics array returns."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::physics::pauli_y"
inputs = []
outputs = ["UniTensor"]
intent = "Pauli Y matrix."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::physics::pauli_z"
inputs = []
outputs = ["UniTensor"]
intent = "Pauli Z matrix."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::physics::spin"
inputs = ["s", "component"]
outputs = ["UniTensor"]
intent = "Spin operator for the requested component."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DELEGATE_ONLY"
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
