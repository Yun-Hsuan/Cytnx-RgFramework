[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "arena_workspace_pool.hpp"
role = "DOMAIN_CORE"
site_id = "arena_workspace_pool"
human_audit = "PENDING"

[identity.cka_binding]
domain = "arena"
aggregate = "workspace"
action = "pool"

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_memory_ssot"
reason = "Layout"

[[interfaces]]
symbol = "arena_workspace_pool::acquire"
inputs = []
outputs = ["Status"]
intent = "arena_workspace_pool"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "BOUNDED_DYNAMIC"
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
