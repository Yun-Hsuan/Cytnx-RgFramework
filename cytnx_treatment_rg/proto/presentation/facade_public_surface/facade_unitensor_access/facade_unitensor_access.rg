[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_unitensor_access.hpp"
role = "ADAPTER"
site_id = "facade_unitensor_access"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "access"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_access_to_unitensor"
reason = "Element access operates on UniTensor."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "<cstring>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::UniTensor::item"
inputs = []
outputs = ["double"]
intent = "Read the single element."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::fill"
inputs = ["value"]
outputs = ["void"]
intent = "Write one value across the buffer."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get"
inputs = ["accessors"]
outputs = ["UniTensor"]
intent = "Copy a slice. The result does not share memory."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set"
inputs = ["accessors", "value"]
outputs = ["void"]
intent = "Write a slice. Written bytes are not shared with the source."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::at"
inputs = ["locator"]
outputs = ["value"]
intent = "Read by locator. The label overload reorders by label first."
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
