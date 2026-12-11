[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "network_ncon_execute.hpp"
role = "DOMAIN_CORE"
site_id = "network_ncon_execute"
human_audit = "PENDING"

[identity.cka_binding]
domain = "network"
aggregate = "ncon"
action = "execute"

[[allowed_imports]]
target = "impl/modeling/unitensor_pair_contract/unitensor_pair_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ncon_to_contract"
reason = "pairwise contraction"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "ErrorCode"

[[allowed_imports]]
target = "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "TensorMeta"

[[interfaces]]
symbol = "network_ncon_execute::ncon_dense_f64"
inputs = ["NconIn*", "uint64", "int*", "uint64", "bool", "bool"]
outputs = ["NconOut"]
intent = "Contract positive labels in the given or sorted order"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
time_complexity = "O(n)"
space_complexity = "O(n)"

[memory_and_effects]
memory_policy = "NONE"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "ErrorCode"
