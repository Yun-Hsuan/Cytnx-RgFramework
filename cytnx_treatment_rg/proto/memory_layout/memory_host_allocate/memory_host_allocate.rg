[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "memory_host_allocate.hpp"
role = "ADAPTER"
site_id = "memory_host_allocate"
human_audit = "PENDING"

[identity.cka_binding]
domain = "memory"
aggregate = "host"
action = "allocate"

[[allowed_imports]]
target = "impl/memory_layout/layout_format_contract/layout_format_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_host_to_format"
reason = "format"

[[interfaces]]
symbol = "memory_host_allocate::allocate"
inputs = []
outputs = ["Status"]
intent = "memory_host_allocate"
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
