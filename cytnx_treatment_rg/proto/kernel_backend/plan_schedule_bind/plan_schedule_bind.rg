[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "plan_schedule_bind.hpp"
role = "DOMAIN_CORE"
site_id = "plan_schedule_bind"
human_audit = "PENDING"

[identity.cka_binding]
domain = "plan"
aggregate = "schedule"
action = "bind"

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_kernel_ssot"
reason = "schedule"

[[interfaces]]
symbol = "plan_schedule_bind::bind"
inputs = []
outputs = ["Status"]
intent = "plan_schedule_bind"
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
