[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "arena_lease_issue.hpp"
role = "DOMAIN_CORE"
site_id = "arena_lease_issue"
human_audit = "PENDING"

[identity.cka_binding]
domain = "arena"
aggregate = "lease"
action = "issue"

[[allowed_imports]]
target = "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_lease_to_pool"
reason = "pool"

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_memory_ssot"
reason = "lease handle"

[[interfaces]]
symbol = "arena_lease_issue::issue"
inputs = []
outputs = ["Status"]
intent = "arena_lease_issue"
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
