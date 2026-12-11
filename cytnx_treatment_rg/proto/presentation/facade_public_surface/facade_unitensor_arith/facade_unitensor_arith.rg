[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_unitensor_arith.hpp"
role = "ADAPTER"
site_id = "facade_unitensor_arith"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "arith"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_arith_to_unitensor"
reason = "Elementwise arithmetic operates on UniTensor."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_arith/facade_unitensor_arith.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_arith_to_layout"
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
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::linalg::add"
inputs = ["left", "right"]
outputs = ["UniTensor"]
intent = "Out-of-place elementwise add, including scalar overloads."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::sub"
inputs = ["left", "right"]
outputs = ["UniTensor"]
intent = "Out-of-place elementwise subtract, including scalar overloads."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::mul"
inputs = ["left", "right"]
outputs = ["UniTensor"]
intent = "Out-of-place elementwise multiply, including scalar overloads."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::div"
inputs = ["left", "right"]
outputs = ["UniTensor"]
intent = "Out-of-place elementwise divide, including scalar overloads."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::mod"
inputs = ["left", "right"]
outputs = ["UniTensor"]
intent = "Elementwise remainder."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::cpr"
inputs = ["left", "right"]
outputs = ["UniTensor"]
intent = "Elementwise equality."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::i_add"
inputs = ["left", "right"]
outputs = ["void"]
intent = "In-place add that keeps the left storage address on a contiguous same-dtype write."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::i_sub"
inputs = ["left", "right"]
outputs = ["void"]
intent = "In-place subtract that keeps the left storage address on a contiguous same-dtype write."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::i_mul"
inputs = ["left", "right"]
outputs = ["void"]
intent = "In-place multiply that keeps the left storage address on a contiguous same-dtype write."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::linalg::i_div"
inputs = ["left", "right"]
outputs = ["void"]
intent = "In-place divide that keeps the left storage address on a contiguous same-dtype write."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::add"
inputs = ["rhs"]
outputs = ["UniTensor"]
intent = "Out-of-place elementwise add with Tensor array meaning."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::add_"
inputs = ["rhs"]
outputs = ["UniTensor"]
intent = "Write the left storage in place and keep that buffer. Mixed dtype follows baseline promotion."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::sub_"
inputs = ["rhs"]
outputs = ["UniTensor"]
intent = "Write the left storage in place and keep that buffer."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::mul_"
inputs = ["rhs"]
outputs = ["UniTensor"]
intent = "Write the left storage in place and keep that buffer."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::div_"
inputs = ["rhs"]
outputs = ["UniTensor"]
intent = "Write the left storage in place and keep that buffer."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::append"
inputs = ["rhs"]
outputs = ["void"]
intent = "Materialize a non-contiguous container, then grow caller storage and keep aliases on the grown buffer."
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
