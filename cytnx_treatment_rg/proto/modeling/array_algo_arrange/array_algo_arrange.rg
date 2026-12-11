[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "array_algo_arrange.hpp"
role = "DOMAIN_CORE"
site_id = "array_algo_arrange"
human_audit = "PENDING"

[identity.cka_binding]
domain = "array"
aggregate = "algo"
action = "arrange"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "ErrorCode"

[[interfaces]]
symbol = "array_algo_arrange::sort_last_f64"
inputs = ["double*", "uint64", "uint64*"]
outputs = ["HostBuf"]
intent = "Sort each slice along the last axis"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "array_algo_arrange::concatenate_1d_f64"
inputs = ["double*", "uint64", "uint64", "double*", "uint64", "uint64"]
outputs = ["HostBuf"]
intent = "Concatenate two Float64 rank-1 buffers"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "array_algo_arrange::vstack_f64"
inputs = ["double*", "uint64", "uint64", "double*", "uint64", "uint64"]
outputs = ["HostBuf"]
intent = "Stack two rank-2 Float64 buffers on axis 0"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "array_algo_arrange::hstack_f64"
inputs = ["double*", "uint64", "uint64", "double*", "uint64", "uint64"]
outputs = ["HostBuf"]
intent = "Stack two rank-2 Float64 buffers on axis 1"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "array_algo_arrange::vsplit_f64"
inputs = ["double*", "uint64", "uint64", "uint64*", "uint64"]
outputs = ["SplitBuf"]
intent = "Split a rank-2 Float64 buffer on axis 0"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "array_algo_arrange::hsplit_f64"
inputs = ["double*", "uint64", "uint64", "uint64*", "uint64"]
outputs = ["SplitBuf"]
intent = "Split a rank-2 Float64 buffer on axis 1"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
time_complexity = "O(n log n)"
space_complexity = "O(n)"

[memory_and_effects]
memory_policy = "NONE"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "ErrorCode"
