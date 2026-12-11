[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_array_factory.hpp"
role = "ADAPTER"
site_id = "facade_array_factory"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "array"
action = "factory"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_factory_to_unitensor"
reason = "Generator array factories operates on UniTensor."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_array_factory/facade_array_factory.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_factory_to_access"
reason = "Sibling facade header on a registered PORT edge."

[[allowed_imports]]
target = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Presentation reaches modeling through the registered connector."

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "Read-only SSOT type reference."

[[allowed_imports]]
target = "<cmath>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::zeros"
inputs = ["shape", "dtype"]
outputs = ["UniTensor"]
intent = "Generator array factories."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::ones"
inputs = ["shape", "dtype"]
outputs = ["UniTensor"]
intent = "Fill a new container with ones."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::eye"
inputs = ["n", "dtype"]
outputs = ["UniTensor"]
intent = "Identity matrix factory."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::identity"
inputs = ["n", "dtype"]
outputs = ["UniTensor"]
intent = "Identity factory alias of eye."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::arange"
inputs = ["start", "end", "step", "dtype"]
outputs = ["UniTensor"]
intent = "Arithmetic sequence factory."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linspace"
inputs = ["start", "end", "count", "dtype"]
outputs = ["UniTensor"]
intent = "Evenly spaced sequence factory."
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
