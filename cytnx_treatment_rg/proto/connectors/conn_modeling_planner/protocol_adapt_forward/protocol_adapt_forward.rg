[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "protocol_adapt_forward.hpp"
role = "ADAPTER"
site_id = "protocol_adapt_forward"
human_audit = "PENDING"

[identity.cka_binding]
domain = "protocol"
aggregate = "adapt"
action = "forward"

[[allowed_imports]]
target = "impl/connectors/conn_modeling_planner/protocol_schema_define/protocol_schema_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fwd_to_schema"
reason = "Use connector schema PORT."

[[allowed_imports]]
target = "impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_modeling_planner"
reason = "Mediator reaches @P_planner run_cold inside .cpp only."

[[allowed_imports]]
target = "<cstdint>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "nbytes for allocate_owned and acquire_scratch."

[[allowed_imports]]
target = "<cstring>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "zero-fill owned ArenaLease bytes."

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_modeling_planner_ssot"
reason = "OpRequestSpec DTO shapes."

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_modeling_planner_ssot"
reason = "ssot::ColdPlanResult POD surface."

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_modeling_planner_ssot"
reason = "ErrorCode status channel."

[[allowed_imports]]
target = "<memory>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "opaque keep_alive out-param (not an SSOT field)."

[[interfaces]]
symbol = "conn_modeling_planner::adapt_forward_cold"
inputs = ["OpRequestSpec", "ColdPlanResult_out", "keep_alive_out"]
outputs = ["ErrorCode"]
intent = "Cold adapt to planner; fill POD ColdPlanResult plus opaque keep_alive out-param."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_modeling_planner::acquire_scratch"
inputs = ["keep_alive", "nbytes"]
outputs = ["void_ptr"]
intent = "Scratch bytes from cold keep_alive workspace for owned factor tails."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_modeling_planner::allocate_owned"
inputs = ["nbytes", "zero_fill", "ArenaLease_out", "keep_alive_out"]
outputs = ["ErrorCode"]
intent = "Allocate owned ArenaLease for modeling DenseBufferView results."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "PROTOCOL_ADAPT"
time_complexity = "O(n)"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "BOUNDED_DYNAMIC"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "DOMAIN_BUSINESS_LOGIC"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "Status"
