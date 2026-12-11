[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "symmetry_rule_validate.hpp"
role = "DOMAIN_CORE"
site_id = "symmetry_rule_validate"
human_audit = "PENDING"

[identity.cka_binding]
domain = "symmetry"
aggregate = "rule"
action = "validate"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "ErrorCode"

[[allowed_imports]]
target = "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_tensor_ssot"
reason = "BondSpec SymmetryKind"

[[interfaces]]
symbol = "symmetry_rule_validate::scan_symmetry"
inputs = []
outputs = ["SymmetryScan"]
intent = "Detect sym mix and fermionic flags"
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
