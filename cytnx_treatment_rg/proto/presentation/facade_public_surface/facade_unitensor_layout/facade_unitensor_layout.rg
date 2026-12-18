[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_unitensor_layout.hpp"
role = "ADAPTER"
site_id = "facade_unitensor_layout"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "layout"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_layout_to_unitensor"
reason = "Geometry operates on the public UniTensor shell."

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "RankNLayout geometry."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_layout_to_bond"
reason = "Geometry methods read public Bond types."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"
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


[[allowed_imports]]
target = "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_memory"
reason = "Allocate owned ArenaLease bytes; never import impl/memory_layout."

[[interfaces]]
symbol = "cytnx::UniTensor::permute_"
inputs = ["axes"]
outputs = ["UniTensor"]
intent = "Write mapper and invmapper, share the original buffer."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::permute"
inputs = ["axes"]
outputs = ["UniTensor"]
intent = "Same view write on a shared-handle copy."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::contiguous"
inputs = []
outputs = ["UniTensor"]
intent = "Materialize a non-contiguous view, or share the buffer when already contiguous."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::contiguous_"
inputs = []
outputs = ["UniTensor"]
intent = "Materialize in place when the view is not contiguous."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::reshape_"
inputs = ["new_shape"]
outputs = ["UniTensor"]
intent = "Materialize when not contiguous, then rewrite shape."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::reshape"
inputs = ["new_shape"]
outputs = ["UniTensor"]
intent = "Reshape on a result that keeps the source buffer when already contiguous."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::flatten"
inputs = []
outputs = ["UniTensor"]
intent = "Clone, materialize, then reshape to rank 1."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::flatten_"
inputs = []
outputs = ["void"]
intent = "Materialize, then reshape to rank 1 in place."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::to_dense"
inputs = []
outputs = ["UniTensor"]
intent = "Return a non-diagonal copy."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::to_dense_"
inputs = []
outputs = ["UniTensor"]
intent = "Expand a diagonal container in place."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::combine_bond_"
inputs = ["indicators", "permute_back"]
outputs = ["UniTensor"]
intent = "Combine named bonds in place."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::combine_bond"
inputs = ["indicators", "permute_back"]
outputs = ["UniTensor"]
intent = "Return the combined copy."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::combine_bonds"
inputs = ["indicators", "permute_back"]
outputs = ["UniTensor"]
intent = "Deprecated alias of combine_bond_."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::truncate_"
inputs = ["index", "dim"]
outputs = ["UniTensor"]
intent = "Keep the leading dim slice. Dense reports the named gap."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::group_basis_"
inputs = []
outputs = ["UniTensor"]
intent = "Group repeated quantum numbers on Block. Dense stays unchanged."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::group_basis"
inputs = []
outputs = ["UniTensor"]
intent = "Return the grouped copy."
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
