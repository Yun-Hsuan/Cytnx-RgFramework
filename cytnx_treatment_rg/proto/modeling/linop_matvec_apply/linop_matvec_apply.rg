[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "linop_matvec_apply.hpp"
role = "DOMAIN_CORE"
site_id = "linop_matvec_apply"
human_audit = "PENDING"

[identity.cka_binding]
domain = "linop"
aggregate = "matvec"
action = "apply"

[[allowed_imports]]
target = "impl/modeling/array_gemm_operate/array_gemm_operate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_linop_to_gemm"
reason = "Optional gemm_owned path B cols==1"

[[allowed_imports]]
target = "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_linop_to_matmul"
reason = "Default matmul_owned path B cols==1"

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
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "OpRequestSpec"

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "RankNLayout"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "Dtype"

[[interfaces]]
symbol = "linop_matvec_apply::matvec_dense_f64"
inputs = ["RankNLayout", "void*", "uint64", "void*", "uint64"]
outputs = ["LinOpMatvecResult"]
intent = "Dense f64 y = A @ x with x as n x 1 column"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
time_complexity = "O(n2)"
space_complexity = "O(n)"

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
