[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "dtype_promote_resolve.hpp"
role = "DOMAIN_CORE"
site_id = "dtype_promote_resolve"
human_audit = "PENDING"

[identity.cka_binding]
domain = "dtype"
aggregate = "promote"
action = "resolve"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "Dtype enum."

[[interfaces]]
symbol = "dtype_promote_resolve::promote"
inputs = []
outputs = ["Status"]
intent = "Promote operand dtypes for Matmul."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_CONFIG"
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
