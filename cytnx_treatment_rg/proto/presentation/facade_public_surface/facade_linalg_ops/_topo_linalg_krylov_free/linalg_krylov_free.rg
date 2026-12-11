[identity]
schema_type = "RG"
state = "FRACTURE_VERIFY"
law_rank = 0
target_node = "linalg_krylov_free.cpp"
role = "ADAPTER"
site_id = "linalg_krylov_free"
human_audit = "PENDING"

[identity.cka_binding]
domain = "linalg"
aggregate = "krylov"
action = "free"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_linop_apply/facade_linop_apply.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ops_to_linop"
reason = "Krylov family leaf calls LinOp matvec."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "<algorithm>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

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

[[allowed_imports]]
target = "<cstdint>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<numeric>"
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
symbol = "cytnx::linalg::arnoldi"
inputs = ["Hop", "Tin"]
outputs = ["vector"]
intent = "Krylov family leaf that consumes LinOp matvec."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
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
