[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "backend_dispatch_compose.hpp"
role = "ADAPTER"
site_id = "backend_dispatch_compose"
human_audit = "PENDING"

[identity.cka_binding]
domain = "backend"
aggregate = "dispatch"
action = "compose"

[[allowed_imports]]
target = "impl/kernel_backend/kernel_family_contract/kernel_family_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_dispatch_to_family"
reason = "family"

[[allowed_imports]]
target = "impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_dispatch_to_bind"
reason = "bind"

[[allowed_imports]]
target = "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_dispatch_to_fast"
reason = "fast"

[[allowed_imports]]
target = "impl/connectors/conn_packaging_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_packaging_backend"
reason = "vendor props"

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_kernel_ssot"
reason = "PlanHandle"

[[interfaces]]
symbol = "kernel::dispatch_execute"
inputs = ["OpRequestSpec", "ArenaLease"]
outputs = ["ErrorCode"]
intent = "Hot path dispatch: bind schedule then execute."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "kernel::dispatch_bind"
inputs = ["OpRequestSpec", "KernelScheduleSpec_out"]
outputs = ["ErrorCode"]
intent = "Cold bind KernelScheduleSpec."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DELEGATE_ONLY"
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
