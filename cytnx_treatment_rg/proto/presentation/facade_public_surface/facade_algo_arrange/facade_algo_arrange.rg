[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_algo_arrange.hpp"
role = "ADAPTER"
site_id = "facade_algo_arrange"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "algo"
action = "arrange"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_arrange_to_unitensor"
reason = "Algo arrange doors operates on UniTensor."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_algo_arrange/facade_algo_arrange.hpp"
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

[[allowed_imports]]
target = "<cstring>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::algo::sort"
inputs = ["value"]
outputs = ["UniTensor"]
intent = "Algo arrange doors."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::algo::concatenate"
inputs = ["left", "right"]
outputs = ["UniTensor"]
intent = "Concatenate two UniTensor values along the first axis."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::algo::vstack"
inputs = ["left", "right"]
outputs = ["UniTensor"]
intent = "Stack two UniTensor values vertically."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::algo::hstack"
inputs = ["left", "right"]
outputs = ["UniTensor"]
intent = "Stack two UniTensor values horizontally."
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
