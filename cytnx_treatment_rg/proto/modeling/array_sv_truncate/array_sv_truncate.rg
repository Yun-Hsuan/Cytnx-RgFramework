[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "array_sv_truncate.hpp"
role = "DOMAIN_CORE"
site_id = "array_sv_truncate"
human_audit = "PENDING"

[identity.cka_binding]
domain = "array"
aggregate = "sv"
action = "truncate"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "ErrorCode"

[[interfaces]]
symbol = "array_sv_truncate::sv_truncate"
inputs = []
outputs = ["Status"]
intent = "Zero singular values below tol"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "array_sv_truncate::sv_keep_chi"
inputs = ["double*", "size_t", "uint64"]
outputs = ["ErrorCode"]
intent = "Band1 keep leading chi singular values; zero tail"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
time_complexity = "O(n)"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "NONE"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "Status"
