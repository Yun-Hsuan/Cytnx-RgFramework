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

[[allowed_imports]]
target = "impl/modeling/array_gemm_operate/array_gemm_operate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_compose_to_gemm"
reason = "Compose to gemm core."

[[allowed_imports]]
target = "impl/modeling/array_det_operate/array_det_operate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_compose_to_det"
reason = "Compose to det core."

[[allowed_imports]]
target = "impl/modeling/array_pair_compose/array_pair_compose.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_compose_to_pair"
reason = "Compose to pair compose."

[[allowed_imports]]
target = "impl/modeling/array_sv_truncate/array_sv_truncate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_compose_to_sv_trunc"
reason = "Compose to sv truncate."

[[interfaces]]
symbol = "modeling_graph_compose::wire_matmul"
inputs = []
outputs = ["Status"]
intent = "Wire modeling Matmul graph."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "modeling_graph_compose::wire_gemm"
inputs = []
outputs = ["Status"]
intent = "Wire modeling Gemm graph."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "modeling_graph_compose::wire_det"
inputs = []
outputs = ["Status"]
intent = "Wire modeling Det graph."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "modeling_graph_compose::wire_pair"
inputs = []
outputs = ["Status"]
intent = "Wire modeling pair compose."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "modeling_graph_compose::wire_sv_truncate"
inputs = []
outputs = ["Status"]
intent = "Wire modeling SV truncate."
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
