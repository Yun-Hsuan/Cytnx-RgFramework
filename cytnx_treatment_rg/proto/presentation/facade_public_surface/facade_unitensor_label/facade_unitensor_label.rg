[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_unitensor_label.hpp"
role = "ADAPTER"
site_id = "facade_unitensor_label"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "label"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_label_to_unitensor"
reason = "Labeled UniTensor construction operates on UniTensor."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_label_to_bond"
reason = "Label methods read public Bond types."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_label/facade_unitensor_label.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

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

[[interfaces]]
symbol = "cytnx::UniTensor::labels"
inputs = []
outputs = ["labels"]
intent = "Stored labels."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::relabel_"
inputs = ["labels"]
outputs = ["UniTensor"]
intent = "Replace labels in place and keep the original buffer."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::relabel"
inputs = ["labels"]
outputs = ["UniTensor"]
intent = "Return a copy with new labels that shares the source buffer."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set_rowrank_"
inputs = ["rowrank"]
outputs = ["UniTensor"]
intent = "Mutate rowrank and keep the original buffer."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set_rowrank"
inputs = ["rowrank"]
outputs = ["UniTensor"]
intent = "Return a new container with the updated row rank."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::tag_"
inputs = []
outputs = ["UniTensor"]
intent = "Mark ket then bra without copying stored bytes."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::init_by_bonds"
inputs = ["bond_dims", "dtype"]
outputs = ["void"]
intent = "Dimension-only labeled constructor."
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
