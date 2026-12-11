[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_linop_apply.hpp"
role = "ADAPTER"
site_id = "facade_linop_apply"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "linop"
action = "apply"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_linop_to_unitensor"
reason = "LinOp array callbacks operates on UniTensor."

[[allowed_imports]]
target = "<algorithm>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<cstdint>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<functional>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<map>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<string>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<utility>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_linop_apply/facade_linop_apply.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[interfaces]]
symbol = "cytnx::LinOp"
inputs = []
outputs = ["LinOp"]
intent = "Linear operator with mv and mv_elem types. Existing callback constructor stays."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::LinOp::set_func"
inputs = ["callback", "dtype", "device"]
outputs = ["void"]
intent = "Store a UniTensor callback for type mv. Reject type mv_elem."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::LinOp::set_elem"
inputs = ["i", "j", "elem", "check_exists"]
outputs = ["void"]
intent = "Store one sparse row element for type mv_elem."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::LinOp::operator()"
inputs = ["i", "j"]
outputs = ["double"]
intent = "Return a mutable scalar reference into the stored element, creating a missing entry as 0."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::LinOp::set_device"
inputs = ["device"]
outputs = ["void"]
intent = "Set the operator device after the baseline device check."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::LinOp::set_dtype"
inputs = ["dtype"]
outputs = ["void"]
intent = "Set the operator dtype."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::LinOp::device"
inputs = []
outputs = ["int"]
intent = "Return the operator device id."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::LinOp::dtype"
inputs = []
outputs = ["Dtype"]
intent = "Return the operator dtype."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::LinOp::nx"
inputs = []
outputs = ["uint64"]
intent = "Return the operator dimension."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::LinOp::matvec"
inputs = ["Tin"]
outputs = ["UniTensor"]
intent = "Apply mv_elem accumulation or dispatch the mv override."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::LinOp::apply"
inputs = ["value"]
outputs = ["UniTensor"]
intent = "Forward to matvec so the existing callback fixture stays source-compatible."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::LinOp::dimension"
inputs = []
outputs = ["uint64"]
intent = "Return the same value as nx."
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
