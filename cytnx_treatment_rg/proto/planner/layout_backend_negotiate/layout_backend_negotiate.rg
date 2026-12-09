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
reason = "Layout"

[[interfaces]]
symbol = "layout_backend_negotiate::negotiate"
inputs = []
outputs = ["Status"]
intent = "layout_backend_negotiate"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_CONFIG"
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
