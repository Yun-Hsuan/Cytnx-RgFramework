[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "cublas_gemm_adapt.hpp"
role = "ADAPTER"
site_id = "cublas_gemm_adapt"
human_audit = "PENDING"

[identity.cka_binding]
domain = "kernel"
aggregate = "cublas"
action = "gemm"

[[allowed_imports]]

[[interfaces]]
symbol = "kernel::cublas_gemm_adapt_unavailable"
inputs = []
outputs = ["Status"]
intent = "Unavailable stub until packaging enable"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_CONFIG"
time_complexity = "O(1)"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "NONE"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "PURE"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "Status"
