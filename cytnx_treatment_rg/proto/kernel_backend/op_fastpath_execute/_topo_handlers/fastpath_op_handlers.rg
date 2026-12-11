[identity]
schema_type = "RG"
state = "FRACTURE_VERIFY"
law_rank = 0
target_node = "fastpath_op_handlers.cpp"
role = "DOMAIN_CORE"
site_id = "fastpath_op_handlers"
human_audit = "PENDING"

[identity.cka_binding]
domain = "fastpath"
aggregate = "op"
action = "handlers"

[[allowed_imports]]
target = "impl/kernel_backend/kernel_family_contract/kernel_family_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fast_to_family"
reason = "family map"

[[allowed_imports]]
target = "impl/kernel_backend/vendor_dense_host/kernel_dense_blas/kernel_dense_blas.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fast_to_blas"
reason = "blas"

[[allowed_imports]]
target = "impl/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fast_to_lapack"
reason = "lapack"

[[allowed_imports]]
target = "impl/kernel_backend/vendor_host_native/kernel_host_native/kernel_host_native.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fast_to_native"
reason = "native"

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_kernel_ssot"
reason = "schedule"

[[interfaces]]
symbol = "kernel::handle_matmul"
inputs = []
outputs = ["ErrorCode"]
intent = "OpKind handler handle_matmul"
requires = []
ensures = []
invariant = []
[[interfaces]]
symbol = "kernel::handle_gemm"
inputs = []
outputs = ["ErrorCode"]
intent = "OpKind handler handle_gemm"
requires = []
ensures = []
invariant = []
[[interfaces]]
symbol = "kernel::handle_det"
inputs = []
outputs = ["ErrorCode"]
intent = "OpKind handler handle_det"
requires = []
ensures = []
invariant = []
[[interfaces]]
symbol = "kernel::handle_invm"
inputs = []
outputs = ["ErrorCode"]
intent = "OpKind handler handle_invm"
requires = []
ensures = []
invariant = []
[[interfaces]]
symbol = "kernel::handle_qr"
inputs = []
outputs = ["ErrorCode"]
intent = "OpKind handler handle_qr"
requires = []
ensures = []
invariant = []
[[interfaces]]
symbol = "kernel::handle_gesvd"
inputs = []
outputs = ["ErrorCode"]
intent = "OpKind handler handle_gesvd"
requires = []
ensures = []
invariant = []
[[interfaces]]
symbol = "kernel::handle_svd"
inputs = []
outputs = ["ErrorCode"]
intent = "OpKind handler handle_svd"
requires = []
ensures = []
invariant = []
[[interfaces]]
symbol = "kernel::handle_eigh"
inputs = []
outputs = ["ErrorCode"]
intent = "OpKind handler handle_eigh"
requires = []
ensures = []
invariant = []
[[interfaces]]
symbol = "kernel::handle_eig"
inputs = []
outputs = ["ErrorCode"]
intent = "OpKind handler handle_eig"
requires = []
ensures = []
invariant = []
[[interfaces]]
symbol = "kernel::handle_lstsq"
inputs = []
outputs = ["ErrorCode"]
intent = "OpKind handler handle_lstsq"
requires = []
ensures = []
invariant = []
[[interfaces]]
symbol = "kernel::handle_permute"
inputs = []
outputs = ["ErrorCode"]
intent = "OpKind handler handle_permute"
requires = []
ensures = []
invariant = []
[[interfaces]]
symbol = "kernel::handle_contract"
inputs = []
outputs = ["ErrorCode"]
intent = "OpKind handler handle_contract"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "TABLE_HANDLER"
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
error_domain = "ErrorCode"
