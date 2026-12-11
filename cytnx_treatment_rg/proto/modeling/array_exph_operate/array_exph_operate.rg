[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "array_exph_operate.hpp"
role = "DOMAIN_CORE"
site_id = "array_exph_operate"
human_audit = "PENDING"

[identity.cka_binding]
domain = "array"
aggregate = "exph"
action = "operate"

[[allowed_imports]]
target = "impl/modeling/array_eigh_operate/array_eigh_operate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_exph_to_eigh"
reason = "Hermitian eigendecompose via Band2 eigh"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "ErrorCode"

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "DenseBufferView"

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "OpRequestSpec"

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "RankNLayout"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "Dtype"

[[interfaces]]
symbol = "array_exph_operate::exph_owned"
inputs = ["OpRequestSpec", "double"]
outputs = ["ExpHOwnedResult"]
intent = "Hermitian ExpH via Band2 eigh PORT"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
time_complexity = "O(n3)"
space_complexity = "O(n2)"

[memory_and_effects]
memory_policy = "BOUNDED_DYNAMIC"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "ErrorCode"
