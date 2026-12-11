[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "protocol_adapt_forward.hpp"
role = "ADAPTER"
site_id = "protocol_adapt_forward"
human_audit = "PENDING"

[identity.cka_binding]
domain = "protocol"
aggregate = "adapt"
action = "forward"

[[allowed_imports]]
target = "impl/connectors/conn_modeling_backend/protocol_schema_define/protocol_schema_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fwd_to_schema"
reason = "Use connector schema PORT."

[[allowed_imports]]
target = "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_modeling_backend"
reason = "Mediator reaches @P_kernel_backend dispatch_execute inside .cpp only."

[[allowed_imports]]
target = "impl/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_modeling_backend"
reason = "Mediator reaches dense-host stev_f64 inside .cpp only."

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_modeling_backend_ssot"
reason = "OpRequestSpec DTO shapes."

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_modeling_backend_ssot"
reason = "ArenaLease handle type."

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_modeling_backend_ssot"
reason = "ErrorCode status channel."

[[interfaces]]
symbol = "conn_modeling_backend::adapt_forward_hot"
inputs = ["OpRequestSpec", "ArenaLease", "KernelScheduleSpec"]
outputs = ["ErrorCode"]
intent = "Hot adapt: forward cold schedule VendorKind to kernel dispatch_execute."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_modeling_backend::stev_tridiag_f64"
inputs = ["diag", "sub", "k", "z", "want_vec"]
outputs = ["ErrorCode"]
intent = "Forward a tridiagonal eigenproblem to kernel stev_f64."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "PROTOCOL_ADAPT"
time_complexity = "O(n)"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "BOUNDED_DYNAMIC"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "DOMAIN_BUSINESS_LOGIC"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "Status"
