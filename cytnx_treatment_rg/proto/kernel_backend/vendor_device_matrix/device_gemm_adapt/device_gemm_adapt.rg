[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "device_gemm_adapt.hpp"
role = "ADAPTER"
site_id = "device_gemm_adapt"
human_audit = "PENDING"

[identity.cka_binding]
domain = "device"
aggregate = "gemm"
action = "adapt"

[[allowed_imports]]

[[interfaces]]
symbol = "kernel::device_gemm_adapt_unavailable"
inputs = []
outputs = ["Status"]
intent = "Named gap: device matrix skeleton stays unlinked behind the vendor seam. OpenBLAS remains the active realization."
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
