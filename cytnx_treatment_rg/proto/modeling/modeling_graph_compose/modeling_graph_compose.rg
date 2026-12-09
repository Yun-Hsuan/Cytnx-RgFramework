[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "modeling_graph_compose.hpp"
role = "ADAPTER"
site_id = "modeling_graph_compose"
human_audit = "PENDING"

[identity.cka_binding]
domain = "modeling"
aggregate = "graph"
action = "compose"

[[allowed_imports]]
target = "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_compose_to_matmul"
reason = "Compose to matmul core."

[[interfaces]]
symbol = "modeling_graph_compose::wire"
inputs = []
outputs = ["Status"]
intent = "Wire modeling Matmul graph."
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
