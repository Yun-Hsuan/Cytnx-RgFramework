[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "array_diag_operate.hpp"
role = "DOMAIN_CORE"
site_id = "array_diag_operate"
human_audit = "PENDING"

[identity.cka_binding]
domain = "array"
aggregate = "diag"
action = "operate"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "ErrorCode"

[[interfaces]]
symbol = "array_diag_operate::normalize_diag"
inputs = ["double*", "size_t"]
outputs = ["ErrorCode"]
intent = "L2 normalize real diagonal vector"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "array_diag_operate::diag_inv"
inputs = ["double*", "size_t", "double"]
outputs = ["ErrorCode"]
intent = "Elementwise reciprocal of diagonal with eps reject"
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
error_domain = "ErrorCode"
