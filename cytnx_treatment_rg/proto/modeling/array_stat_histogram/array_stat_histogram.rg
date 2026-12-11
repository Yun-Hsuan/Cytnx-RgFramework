[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "array_stat_histogram.hpp"
role = "DOMAIN_CORE"
site_id = "array_stat_histogram"
human_audit = "PENDING"

[identity.cka_binding]
domain = "array"
aggregate = "stat"
action = "histogram"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "ErrorCode"

[[interfaces]]
symbol = "array_stat_histogram::histogram_1d_f64"
inputs = ["double*", "uint64", "uint64", "double", "double"]
outputs = ["HistBuf"]
intent = "1d histogram counts and edges"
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
