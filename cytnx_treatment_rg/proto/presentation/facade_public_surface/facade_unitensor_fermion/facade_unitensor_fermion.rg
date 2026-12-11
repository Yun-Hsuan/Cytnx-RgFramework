[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_unitensor_fermion.hpp"
role = "ADAPTER"
site_id = "facade_unitensor_fermion"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "fermion"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fermion_to_unitensor"
reason = "Fermion methods operate on UniTensor."

[[allowed_imports]]
target = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Fermion modeling calls go through the connector."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_fermion/facade_unitensor_fermion.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fermion_to_layout"
reason = "Sibling facade header on a registered PORT edge."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::UniTensor::signflip"
inputs = []
outputs = ["bool"]
intent = "One flag per fermion block."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::twist_"
inputs = ["index"]
outputs = ["UniTensor"]
intent = "Toggle signflip on blocks whose chosen bond has odd fermion parity."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::fermion_twists_"
inputs = []
outputs = ["UniTensor"]
intent = "Twist every eligible right-side bond."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::apply"
inputs = []
outputs = ["UniTensor"]
intent = "Copy and negate flipped blocks. Unflipped blocks stay shared."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::apply_"
inputs = []
outputs = ["UniTensor"]
intent = "Apply fermion signs in place."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::permute_nosignflip_"
inputs = ["axes"]
outputs = ["UniTensor"]
intent = "Permute axes and skip the fermion sign update."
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
