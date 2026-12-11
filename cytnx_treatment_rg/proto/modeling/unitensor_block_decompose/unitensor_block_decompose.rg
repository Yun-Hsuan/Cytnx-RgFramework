[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "unitensor_block_decompose.hpp"
role = "DOMAIN_CORE"
site_id = "unitensor_block_decompose"
human_audit = "PENDING"

[identity.cka_binding]
domain = "unitensor"
aggregate = "block"
action = "decompose"

[[allowed_imports]]
target = "impl/modeling/array_svd_operate/array_svd_operate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ut_decomp_to_svd"
reason = "Thin wrap svd_owned"

[[allowed_imports]]
target = "impl/modeling/array_eigh_operate/array_eigh_operate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ut_decomp_to_eigh"
reason = "Thin wrap eigh_owned"

[[allowed_imports]]
target = "impl/modeling/array_sv_truncate/array_sv_truncate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_ut_decomp_to_sv_trunc"
reason = "Band3 Svd_truncate compose Band1 keep-chi"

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
reason = "OpRequestSpec RankNLayout"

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

[[interfaces]]
symbol = "unitensor_block_decompose::svd_owned_ut"
inputs = ["TensorMeta", "void*", "uint64", "bool"]
outputs = ["DecomposeSvdResult"]
intent = "Dense f64 UT SVD via array_svd_operate"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_block_decompose::svd_truncate_owned_ut"
inputs = ["TensorMeta", "void*", "uint64", "uint64", "bool"]
outputs = ["DecomposeSvdResult"]
intent = "Band3 compose SVD then Band1 keep-chi pack"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_block_decompose::eigh_owned_ut"
inputs = ["TensorMeta", "void*", "uint64", "bool"]
outputs = ["DecomposeEighResult"]
intent = "Dense f64 UT Eigh via array_eigh_operate"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
time_complexity = "O(n3)"
space_complexity = "O(n2)"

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
