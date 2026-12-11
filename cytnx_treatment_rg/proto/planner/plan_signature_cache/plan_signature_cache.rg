[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "plan_signature_cache.hpp"
role = "DOMAIN_CORE"
site_id = "plan_signature_cache"
human_audit = "PENDING"

[identity.cka_binding]
domain = "plan"
aggregate = "signature"
action = "cache"

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_planner_ssot"
reason = "PlanHandle"

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_planner_ssot"
reason = "OpRequestSpec"

[[allowed_imports]]
target = "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_planner_ssot"
reason = "TensorMeta key"

[[allowed_imports]]
target = "impl/planner/layout_backend_negotiate/layout_backend_negotiate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_cache_to_negotiate"
reason = "Cached negotiate_from_meta"

[[interfaces]]
symbol = "plan_signature_cache::get_or_build"
inputs = []
outputs = ["PlanHandle"]
intent = "Slice-2 PlanHandle stub"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "plan_signature_cache::get_or_negotiate"
inputs = []
outputs = ["NegotiateResult"]
intent = "Cache negotiate_from_meta by TensorMeta signature"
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
