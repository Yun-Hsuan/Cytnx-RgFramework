[identity]
schema_type = "RG"
state = "FRACTURE_VERIFY"
law_rank = 0
target_node = "fastpath_table_registry.cpp"
role = "DOMAIN_CORE"
site_id = "fastpath_table_registry"
human_audit = "PENDING"

[identity.cka_binding]
domain = "fastpath"
aggregate = "table"
action = "registry"

[[allowed_imports]]
target = "impl/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_handler_api.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "handler decls"

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_kernel_ssot"
reason = "OpKind"

[[interfaces]]
symbol = "kernel::k_fastpath_table"
inputs = []
outputs = ["FastpathHandler[]"]
intent = "Dense OpKind dispatch table"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "kernel::dispatch_fastpath"
inputs = []
outputs = ["ErrorCode"]
intent = "Table lookup with OOR/null Internal reject"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DENSE_TABLE"
time_complexity = "O(1)"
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
