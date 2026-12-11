[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_unitensor_store.hpp"
role = "ADAPTER"
site_id = "facade_unitensor_store"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "store"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_store_to_unitensor"
reason = "IO and GPU pointer gaps operates on UniTensor."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_store/facade_unitensor_store.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "<iostream>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::UniTensor::save"
inputs = ["path"]
outputs = ["void"]
intent = "Named gap until persistence exists."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::load"
inputs = ["path"]
outputs = ["UniTensor"]
intent = "Named gap until persistence exists."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::print_diagram"
inputs = []
outputs = ["void"]
intent = "Write the diagram text without changing stored values."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::print_blocks"
inputs = []
outputs = ["void"]
intent = "Write block text without changing stored values."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::print_block"
inputs = ["index"]
outputs = ["void"]
intent = "Write one block of text without changing stored values."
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
