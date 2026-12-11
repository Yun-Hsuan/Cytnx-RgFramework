[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_unitensor_wrap.hpp"
role = "ADAPTER"
site_id = "facade_unitensor_wrap"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "wrap"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_wrap_to_unitensor"
reason = "Member linalg wrappers operates on UniTensor."

[[allowed_imports]]
target = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "In-place inverse for order larger than 2 writes the supplied buffer through the connector."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_wrap_to_ops"
reason = "Member svd and eigh call the free factorization doors."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_wrap_to_access"
reason = "Sibling facade header on a registered PORT edge."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_convert/facade_unitensor_convert.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_wrap_to_convert"
reason = "Sibling facade header on a registered PORT edge."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_wrap_to_layout"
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

[[allowed_imports]]
target = "<cstring>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<memory>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::UniTensor::svd"
inputs = []
outputs = ["vector"]
intent = "Forward to linalg::svd. Factor layout stays named for human review."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::eigh"
inputs = []
outputs = ["vector"]
intent = "Forward to linalg::eigh. Triangle convention stays named for human review."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::norm"
inputs = []
outputs = ["Scalar"]
intent = "Return the 2-norm as Scalar."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::inv"
inputs = ["clip"]
outputs = ["UniTensor"]
intent = "Clone, then apply the elementwise reciprocal on the clone."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::inv_"
inputs = ["clip"]
outputs = ["UniTensor"]
intent = "Write the reciprocal into the existing storage."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::conj"
inputs = []
outputs = ["UniTensor"]
intent = "Clone, then conjugate the clone."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::conj_"
inputs = []
outputs = ["UniTensor"]
intent = "Write the existing storage. Real dtypes keep the same buffer."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::pow"
inputs = ["exponent"]
outputs = ["UniTensor"]
intent = "Clone, then raise the clone."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::pow_"
inputs = ["exponent"]
outputs = ["UniTensor"]
intent = "Write the existing storage."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::trace"
inputs = []
outputs = ["UniTensor"]
intent = "Trace to a scalar for rank 2."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::transpose"
inputs = []
outputs = ["UniTensor"]
intent = "Clone, then reverse axes on the clone."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::transpose_"
inputs = []
outputs = ["UniTensor"]
intent = "Reverse axes through permute_ and keep the shared buffer."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::dagger"
inputs = []
outputs = ["UniTensor"]
intent = "Conjugate the clone, then transpose it."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::dagger_"
inputs = []
outputs = ["UniTensor"]
intent = "Conjugate in place, then transpose."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::normalize"
inputs = []
outputs = ["UniTensor"]
intent = "Return the normalized copy."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::normalize_"
inputs = []
outputs = ["UniTensor"]
intent = "Divide the stored block by the container norm."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::inv_m"
inputs = []
outputs = ["UniTensor"]
intent = "Out-of-place matrix inverse. The source storage stays unchanged."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::inv_m_"
inputs = []
outputs = ["UniTensor"]
intent = "Invert contiguous storage in place and keep that buffer. Order larger than 2 writes the existing storage."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::abs_"
inputs = []
outputs = ["UniTensor"]
intent = "Real values write existing storage. Complex abs allocates the real dtype."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::exp_"
inputs = []
outputs = ["UniTensor"]
intent = "Write exponential values into existing storage. Integer and Bool promote to Float64."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::trace_"
inputs = ["a", "b"]
outputs = ["UniTensor"]
intent = "Write the traced block onto the caller."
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
