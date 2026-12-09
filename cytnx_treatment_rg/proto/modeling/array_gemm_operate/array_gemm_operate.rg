[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "array_gemm_operate.hpp"
role = "DOMAIN_CORE"
site_id = "array_gemm_operate"
human_audit = "PENDING"

[identity.cka_binding]
domain = "array"
aggregate = "gemm"
action = "operate"

[[allowed_imports]]
target = "impl/modeling/dtype_promote_resolve/dtype_promote_resolve.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_gemm_to_dtype"
reason = "Promote dtypes."

[[allowed_imports]]
target = "impl/modeling/planner_submit_contract/planner_submit_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_gemm_to_planner_port"
reason = "Cold submit PORT."

[[allowed_imports]]
target = "impl/modeling/backend_launch_contract/backend_launch_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_gemm_to_launch_port"
reason = "Hot launch PORT."

[[allowed_imports]]
target = "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_modeling_planner"
reason = "Cold path via connector."

[[allowed_imports]]
target = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_modeling_backend"
reason = "Hot path via connector."

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "OpRequestSpec KernelScheduleSpec."

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "DenseBufferView."

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "Dtype."

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "ErrorCode."

[[interfaces]]
symbol = "array_gemm_operate::gemm_owned"
inputs = []
outputs = ["GemmOwnedResult"]
intent = "Owned Gemm with real alpha/beta; OpenBLAS VendorKind."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
time_complexity = "O(n)"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "BOUNDED_DYNAMIC"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "Status"
