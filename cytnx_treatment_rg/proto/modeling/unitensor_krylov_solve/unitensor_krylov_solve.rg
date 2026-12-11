[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "unitensor_krylov_solve.hpp"
role = "DOMAIN_CORE"
site_id = "unitensor_krylov_solve"
human_audit = "PENDING"

[identity.cka_binding]
domain = "unitensor"
aggregate = "krylov"
action = "solve"

[[allowed_imports]]
target = "impl/modeling/linop_matvec_apply/linop_matvec_apply.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_krylov_to_linop"
reason = "Hop matvec via linop_matvec_apply"

[[allowed_imports]]
target = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_modeling_backend"
reason = "dstev ground step through the existing backend connector"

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
symbol = "unitensor_krylov_solve::lanczos_gnd_f64"
inputs = ["KrylovHop", "double*", "uint64", "double", "uint64", "bool"]
outputs = ["LanczosGndResult"]
intent = "Hermitian Lanczos ground-state E0 (+psi if is_v) dense f64"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_krylov_solve::lanczos_exp_f64"
inputs = ["KrylovHop", "double*", "uint64", "double", "double", "uint64"]
outputs = ["KrylovVecResult"]
intent = "Lanczos_Exp_Ut_internal real f64; y = Vk * exp(Hp*tau) * Vk^T * tin"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_krylov_solve::arnoldi_exchange_f64"
inputs = ["KrylovHop", "double*", "uint64", "double*"]
outputs = ["ErrorCode"]
intent = "Dense Arnoldi matvec copy: v_in into the hop, result bytes into v_out"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
time_complexity = "O(maxiter * n2)"
space_complexity = "O(maxiter * n)"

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
