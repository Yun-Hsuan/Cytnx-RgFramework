[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "bond_space_validate.hpp"
role = "DOMAIN_CORE"
site_id = "bond_space_validate"
human_audit = "PENDING"

[identity.cka_binding]
domain = "bond"
aggregate = "space"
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
reason = "BondSpec"

[[interfaces]]
symbol = "bond_space_validate::validate_bond_space"
inputs = []
outputs = ["ErrorCode"]
intent = "Validate bond dims and count"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "bond_space_validate::any_bond_has_qnums"
inputs = []
outputs = ["bool"]
intent = "Detect qnum presence"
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
