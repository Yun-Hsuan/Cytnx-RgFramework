[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "kernel_host_native.hpp"
role = "ADAPTER"
site_id = "kernel_host_native"
human_audit = "PENDING"

[identity.cka_binding]
domain = "kernel"
aggregate = "host"
action = "native"

[[allowed_imports]]
target = "impl/kernel_backend/kernel_family_contract/kernel_family_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_native_to_family"
reason = "family"

[[interfaces]]
symbol = "kernel_host_native::matmul_i64"
inputs = []
outputs = ["Status"]
intent = "kernel_host_native"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "kernel_host_native::permute_nd_f64"
inputs = ["double*", "double*", "uint64*", "uint64", "uint64*"]
outputs = ["ErrorCode"]
intent = "Host ND permute f64 (Movemem spirit; no HPTT)"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "NATIVE_INTEGER_MATMUL"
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
