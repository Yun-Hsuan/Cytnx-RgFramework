[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "kernel_dense_blas.hpp"
role = "ADAPTER"
site_id = "kernel_dense_blas"
human_audit = "PENDING"

[identity.cka_binding]
domain = "kernel"
aggregate = "dense"
action = "blas"

[[allowed_imports]]
target = "impl/kernel_backend/kernel_family_contract/kernel_family_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_blas_to_family"
reason = "family"

[[interfaces]]
symbol = "kernel_dense_blas::gemm_f64"
inputs = []
outputs = ["Status"]
intent = "OpenBLAS dgemm"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "kernel_dense_blas::gemm_f32"
inputs = []
outputs = ["Status"]
intent = "OpenBLAS sgemm"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "kernel_dense_blas::gemm_c64"
inputs = []
outputs = ["Status"]
intent = "OpenBLAS cgemm"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "kernel_dense_blas::gemm_c128"
inputs = []
outputs = ["Status"]
intent = "OpenBLAS zgemm"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "kernel_dense_blas::gemv_f64"
inputs = []
outputs = ["Status"]
intent = "Fortran dgemv T on the row-major buffer"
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
