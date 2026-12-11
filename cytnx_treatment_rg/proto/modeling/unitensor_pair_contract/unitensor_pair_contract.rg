[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "unitensor_pair_contract.hpp"
role = "DOMAIN_CORE"
site_id = "unitensor_pair_contract"
human_audit = "PENDING"

[identity.cka_binding]
domain = "unitensor"
aggregate = "pair"
action = "contract"

[[allowed_imports]]
target = "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_modeling_planner"
reason = "Cold path via connector"

[[allowed_imports]]
target = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_modeling_backend"
reason = "Hot path via connector"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "ErrorCode"

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "DenseBufferView"

[[allowed_imports]]
target = "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_tensor_ssot"
reason = "TensorMeta"

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "OpRequestSpec OpKind"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "Dtype"

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "RankNLayout"

[[allowed_imports]]
target = "impl/modeling/unitensor_dense_operate/unitensor_dense_operate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_contract_to_todense"
reason = "Expand is_diag via to_dense_from_diag_owned"

[[interfaces]]
symbol = "unitensor_pair_contract::contract_pair_owned"
inputs = ["TensorMeta", "void*", "uint64", "TensorMeta", "void*", "uint64"]
outputs = ["ContractOwnedResult"]
intent = "Dense pairwise label contract via OpKind::Contract control plane"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_pair_contract::contract_chain_owned"
inputs = ["TensorMeta*", "void* const*", "uint64*", "uint64"]
outputs = ["ContractOwnedResult"]
intent = "Left-fold Dense f64 contract chain; no ncon order"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
time_complexity = "O(mkn)"
space_complexity = "O(mkn)"

[memory_and_effects]
memory_policy = "BOUNDED_DYNAMIC"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "ErrorCode"
