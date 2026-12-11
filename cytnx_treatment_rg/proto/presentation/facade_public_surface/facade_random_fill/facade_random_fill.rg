[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_random_fill.hpp"
role = "ADAPTER"
site_id = "facade_random_fill"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "random"
action = "fill"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_random_to_unitensor"
reason = "Random fill doors operates on UniTensor."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_random_fill/facade_random_fill.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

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

[[interfaces]]
symbol = "cytnx::random::normal"
inputs = ["shape", "mean", "stddev", "seed", "dtype"]
outputs = ["UniTensor"]
intent = "Random fill doors."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::random::normal_"
inputs = ["value", "mean", "stddev", "seed"]
outputs = ["void"]
intent = "In-place normal fill."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::random::uniform"
inputs = ["shape", "low", "high", "seed", "dtype"]
outputs = ["UniTensor"]
intent = "Uniform fill factory."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::random::uniform_"
inputs = ["value", "low", "high", "seed"]
outputs = ["void"]
intent = "In-place uniform fill."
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
