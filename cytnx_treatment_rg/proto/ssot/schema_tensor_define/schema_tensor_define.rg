[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "schema_tensor_define.hpp"
role = "PORT"
site_id = "schema_tensor_define"
human_audit = "PENDING"

[identity.cka_binding]
domain = "schema"
aggregate = "tensor"
action = "define"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_tensor_to_dtype"
reason = "TensorMeta.dtype"

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_tensor_to_layout"
reason = "Bond array length is k_rank_n_cap"

[[interfaces]]
symbol = "cytnx::ssot::TensorMeta"
inputs = []
outputs = ["TensorMeta"]
intent = "Physical tensor meta POD"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::ssot::BondSpec"
inputs = []
outputs = ["BondSpec"]
intent = "Bond descriptor POD"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_DATA_ONLY"
time_complexity = "NOT_APPLICABLE"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "NONE"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "PURE"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "STATIC_MUTABLE_STORAGE", "BEHAVIORAL_FUNCTION_BODY", "SINGLETON_REGISTRY", "AMBIENT_IO_CALL"]

[failure_mode]
mode = "NOEXCEPT_TOTAL"
error_domain = "NONE"
