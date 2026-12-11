[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_unitensor_convert.hpp"
role = "ADAPTER"
site_id = "facade_unitensor_convert"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "convert"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_convert_to_unitensor"
reason = "Dtype and device conversion operates on UniTensor."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_convert/facade_unitensor_convert.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_convert_to_layout"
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
symbol = "cytnx::UniTensor::astype"
inputs = ["dtype"]
outputs = ["UniTensor"]
intent = "Same dtype returns self. Otherwise copy metadata and convert bytes."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::to"
inputs = ["device"]
outputs = ["UniTensor"]
intent = "Same device returns self."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::real"
inputs = []
outputs = ["UniTensor"]
intent = "Real part of a complex container."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::imag"
inputs = []
outputs = ["UniTensor"]
intent = "Imaginary part of a complex container."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::convert_from_"
inputs = ["src", "tol", "force"]
outputs = ["UniTensor"]
intent = "Write source values into destination storage. A contiguous source is read without an extra clone."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::convert_from"
inputs = ["src", "tol", "force"]
outputs = ["UniTensor"]
intent = "Deprecated alias of convert_from_."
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
