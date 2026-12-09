[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "op_fastpath_execute.hpp"
role = "DOMAIN_CORE"
site_id = "op_fastpath_execute"
human_audit = "PENDING"

[identity.cka_binding]
domain = "op"
aggregate = "fastpath"
action = "execute"

[[allowed_imports]]
target = "impl/kernel_backend/kernel_family_contract/kernel_family_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fast_to_family"
reason = "VendorKind to KernelFamily map"

[[allowed_imports]]
target = "impl/kernel_backend/vendor_openblas/kernel_dense_blas/kernel_dense_blas.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fast_to_blas"
reason = "blas"

[[allowed_imports]]
target = "impl/kernel_backend/vendor_openblas/kernel_dense_lapack/kernel_dense_lapack.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fast_to_lapack"
reason = "lapack"

[[allowed_imports]]
target = "impl/kernel_backend/vendor_host_native/kernel_host_native/kernel_host_native.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fast_to_native"
reason = "native"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_kernel_ssot"
reason = "Dtype"

[[interfaces]]
symbol = "kernel::execute"
inputs = []
outputs = ["Status"]
intent = "op_fastpath_execute"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DENSE_BLAS_MATMUL"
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
