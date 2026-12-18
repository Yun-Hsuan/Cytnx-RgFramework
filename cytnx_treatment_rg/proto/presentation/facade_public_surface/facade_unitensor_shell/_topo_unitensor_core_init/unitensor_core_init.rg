[identity]
schema_type = "RG"
state = "FRACTURE_VERIFY"
law_rank = 0
target_node = "unitensor_core_init.cpp"
role = "ADAPTER"
site_id = "unitensor_core_init"
human_audit = "PENDING"

[identity.cka_binding]
domain = "unitensor"
aggregate = "core"
action = "init"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_state.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Container state shared by shell methods."

[[allowed_imports]]
target = "<cstring>"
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
target = "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_memory"
reason = "Allocate owned ArenaLease bytes; never import impl/memory_layout."

[[interfaces]]
symbol = "cytnx::UniTensor::init"
inputs = []
outputs = ["value"]
intent = "Construct and initialize UniTensor state."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::permute_"
inputs = []
outputs = ["value"]
intent = "Convert a label initializer list, then call the label permute."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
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
