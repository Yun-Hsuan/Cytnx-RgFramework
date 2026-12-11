[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_unitensor_factory.hpp"
role = "ADAPTER"
site_id = "facade_unitensor_factory"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "factory"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ufactory_to_unitensor"
reason = "Static factories construct UniTensor."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ufactory_to_bond"
reason = "Factories attach labels on the public container."

[[allowed_imports]]
target = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Factory fills go through the connector."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_factory/facade_unitensor_factory.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ufactory_to_access"
reason = "Sibling facade header on a registered PORT edge."

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "Read-only SSOT type reference."

[[interfaces]]
symbol = "cytnx::UniTensor::zeros"
inputs = ["shape", "labels", "dtype"]
outputs = ["UniTensor"]
intent = "Zero container of the given shape and labels."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::ones"
inputs = ["shape", "labels", "dtype"]
outputs = ["UniTensor"]
intent = "Ones container of the given shape and labels."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::identity"
inputs = ["dim", "is_diag", "dtype"]
outputs = ["UniTensor"]
intent = "Two-bond identity of dimension dim."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::eye"
inputs = ["dim", "is_diag", "dtype"]
outputs = ["UniTensor"]
intent = "Alias of identity."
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
