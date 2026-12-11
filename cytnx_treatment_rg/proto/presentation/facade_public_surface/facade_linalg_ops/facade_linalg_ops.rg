[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_linalg_ops.hpp"
role = "ADAPTER"
site_id = "facade_linalg_ops"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "linalg"
action = "ops"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ops_to_unitensor"
reason = "Free linalg doors on UniTensor operates on UniTensor."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_arith/facade_unitensor_arith.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ops_to_arith"
reason = "Free linalg surface includes the published arithmetic doors."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_linalg_matmul/facade_linalg_matmul.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ops_to_matmul"
reason = "Free linalg doors call the published matmul door."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_linop_apply/facade_linop_apply.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ops_to_linop"
reason = "Krylov doors call LinOp matvec."

[[allowed_imports]]
target = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Forward buffer addresses to modeling through the connector."

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "RankNLayout geometry."

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "Dtype and promotion inputs."

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "Connector status channel."

[[allowed_imports]]
target = "<cstdint>"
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
target = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ops_to_access"
reason = "Sibling facade header on a registered PORT edge."

[[allowed_imports]]
target = "<cmath>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<complex>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::linalg::gemm"
inputs = ["alpha", "left", "right"]
outputs = ["UniTensor"]
intent = "Out-of-place scaled matrix product. GEMM operand order follows baseline a * x * y."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::gemm_"
inputs = ["a", "x", "y", "b", "c"]
outputs = ["void"]
intent = "In-place C = a * x * y + b * C. Write existing C storage when dtype and contiguity already match."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::gemm_batch"
inputs = ["alpha_array", "a_tensors", "b_tensors", "beta_array", "c_tensors", "group_size"]
outputs = ["void"]
intent = "Apply gemm_ to each group member."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::det"
inputs = ["value"]
outputs = ["UniTensor"]
intent = "Square matrix determinant as a CPU scalar."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::kron"
inputs = ["left", "right", "lhs_pad_left", "rhs_pad_left"]
outputs = ["UniTensor"]
intent = "Kronecker product with baseline rank padding."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::dot"
inputs = ["left", "right"]
outputs = ["UniTensor"]
intent = "Rank dispatch: vectordot, matmul, or matvec."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::inv_m"
inputs = ["value"]
outputs = ["UniTensor"]
intent = "Out-of-place matrix inverse. Source storage stays unchanged."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::inv_m_"
inputs = ["value"]
outputs = ["void"]
intent = "In-place matrix inverse that writes existing storage."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::matmul_dg"
inputs = ["left", "diagonal"]
outputs = ["UniTensor"]
intent = "Scale columns or rows by a diagonal vector."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::svd"
inputs = ["Tin", "is_UvT"]
outputs = ["vector"]
intent = "SVD with baseline factor order S, U, vT. Factor layout stays named for human review."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::eigh"
inputs = ["Tin", "is_V", "row_v"]
outputs = ["vector"]
intent = "Hermitian eigen-decomposition. Triangle convention stays named for human review."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::exp_h"
inputs = ["in", "a", "b"]
outputs = ["UniTensor"]
intent = "Hermitian matrix exponential. Off-diagonal sign stays named for human review."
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
