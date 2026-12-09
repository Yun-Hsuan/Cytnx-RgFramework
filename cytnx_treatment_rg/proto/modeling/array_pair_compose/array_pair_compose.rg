[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "array_pair_compose.hpp"
role = "DOMAIN_CORE"
site_id = "array_pair_compose"
human_audit = "PENDING"

[identity.cka_binding]
domain = "array"
aggregate = "pair"
action = "compose"

[[allowed_imports]]
target = "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_pair_to_matmul"
reason = "Reuse Matmul compose path."

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "OpRequestSpec"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "ErrorCode"

[[interfaces]]
symbol = "array_pair_compose::pair_compose"
inputs = []
outputs = ["MatmulOwnedResult"]
intent = "Compose via Matmul"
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
