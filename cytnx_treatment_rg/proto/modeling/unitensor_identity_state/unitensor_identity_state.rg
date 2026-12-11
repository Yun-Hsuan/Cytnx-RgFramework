[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "unitensor_identity_state.hpp"
role = "DOMAIN_CORE"
site_id = "unitensor_identity_state"
human_audit = "PENDING"

[identity.cka_binding]
domain = "unitensor"
aggregate = "identity"
action = "state"

[[allowed_imports]]
target = "impl/modeling/symmetry_rule_validate/symmetry_rule_validate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_identity_to_symmetry"
reason = "Symmetry scan"

[[allowed_imports]]
target = "impl/modeling/bond_space_validate/bond_space_validate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_identity_to_bond"
reason = "Bond space validate"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "ErrorCode"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "Dtype"

[[allowed_imports]]
target = "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_tensor_ssot"
reason = "TensorMeta BondSpec"

[[interfaces]]
symbol = "unitensor_identity_state::init_identity"
inputs = []
outputs = ["UtInitResult"]
intent = "Select UtKind and validate Init rules"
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
