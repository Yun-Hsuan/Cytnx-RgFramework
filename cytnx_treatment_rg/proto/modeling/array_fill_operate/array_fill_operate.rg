[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "array_fill_operate.hpp"
role = "DOMAIN_CORE"
site_id = "array_fill_operate"
human_audit = "PENDING"

[identity.cka_binding]
domain = "array"
aggregate = "fill"
action = "operate"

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

[[interfaces]]
symbol = "array_fill_operate::eye"
inputs = ["Dtype", "void*", "uint64"]
outputs = ["ErrorCode"]
intent = "Fill n x n row-major identity"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "array_fill_operate::ones"
inputs = ["Dtype", "void*", "uint64"]
outputs = ["ErrorCode"]
intent = "Fill length-n all-ones"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "array_fill_operate::normal"
inputs = ["Dtype", "void*", "uint64", "double", "double", "uint64"]
outputs = ["ErrorCode"]
intent = "Fill length-n Gaussian; seed-stable Box-Muller"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "array_fill_operate::uniform_"
inputs = ["Dtype", "void*", "uint64", "double", "double", "uint"]
outputs = ["ErrorCode"]
intent = "Fill length-n with mt19937 uniform_real_distribution"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
time_complexity = "O(n2)"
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
