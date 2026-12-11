[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "layout_backend_negotiate.hpp"
role = "DOMAIN_CORE"
site_id = "layout_backend_negotiate"
human_audit = "PENDING"

[identity.cka_binding]
domain = "layout"
aggregate = "backend"
action = "negotiate"

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_planner_ssot"
reason = "RankNLayout"

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_planner_ssot"
reason = "VendorKind OpRequestSpec"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_planner_ssot"
reason = "Dtype"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_planner_ssot"
reason = "ErrorCode"

[[allowed_imports]]
target = "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_planner_ssot"
reason = "TensorMeta"

[[interfaces]]
symbol = "layout_backend_negotiate::negotiate_from_meta"
inputs = []
outputs = ["NegotiateResult"]
intent = "EagerMicroPlan layout vendor OpTag table"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "layout_backend_negotiate::negotiate_dense_blas"
inputs = []
outputs = ["ErrorCode"]
intent = "Force row_major on OpRequestSpec"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "layout_backend_negotiate::negotiate_permute"
inputs = ["TensorMeta", "bool"]
outputs = ["NegotiateResult"]
intent = "Explicit OpTag::Permute table row. A miss returns ErrorCode."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_CONFIG"
time_complexity = "O(n)"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "NONE"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "ErrorCode"
