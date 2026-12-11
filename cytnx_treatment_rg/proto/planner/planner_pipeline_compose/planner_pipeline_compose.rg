[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "planner_pipeline_compose.hpp"
role = "ADAPTER"
site_id = "planner_pipeline_compose"
human_audit = "PENDING"

[identity.cka_binding]
domain = "planner"
aggregate = "pipeline"
action = "compose"

[[allowed_imports]]
target = "impl/planner/plan_signature_cache/plan_signature_cache.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_pipe_to_cache"
reason = "cache"

[[allowed_imports]]
target = "impl/planner/layout_backend_negotiate/layout_backend_negotiate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_pipe_to_negotiate"
reason = "negotiate"

[[allowed_imports]]
target = "impl/planner/memory_arena_plan/memory_arena_plan.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_pipe_to_arena"
reason = "arena"

[[allowed_imports]]
target = "impl/planner/layout_plan_contract/layout_plan_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_pipe_to_layout_port"
reason = "layout port"

[[allowed_imports]]
target = "impl/planner/backend_plan_contract/backend_plan_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_pipe_to_backend_port"
reason = "backend port"

[[allowed_imports]]
target = "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_planner_memory"
reason = "to memory"

[[allowed_imports]]
target = "impl/connectors/conn_planner_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_planner_backend"
reason = "to kernel"

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_planner_ssot"
reason = "OpRequest"

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_planner_ssot"
reason = "PlanHandle ArenaLease keep_alive surface."

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_planner_ssot"
reason = "ErrorCode."

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_planner_ssot"
reason = "Dtype promote on cold path."

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_planner_ssot"
reason = "RankNLayout zero-extent check."

[[allowed_imports]]
target = "<memory>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "opaque keep_alive out-param."

[[interfaces]]
symbol = "planner::run_cold"
inputs = ["OpRequestSpec", "ColdPlanResult_out", "keep_alive_out"]
outputs = ["ErrorCode"]
intent = "Cold plan plus endpoint materialize into POD ssot::ColdPlanResult; opaque keep_alive via out-param (not SSOT field)."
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
