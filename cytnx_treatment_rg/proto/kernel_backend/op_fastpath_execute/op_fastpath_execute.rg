[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "op_fastpath_execute.hpp"
role = "DOMAIN_CORE"
site_id = "op_fastpath_execute"
human_audit = "PENDING"

[identity.cka_binding]
domain = "op"
aggregate = "fastpath"
action = "execute"

[[allowed_imports]]
target = "impl/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_handler_api.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "OpKind dispatch table API"

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_kernel_ssot"
reason = "OpRequestSpec KernelScheduleSpec"

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_kernel_ssot"
reason = "ArenaLease"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_kernel_ssot"
reason = "ErrorCode"

[[interfaces]]
symbol = "kernel::execute"
inputs = []
outputs = ["Status"]
intent = "Thin OpKind table trampoline; handlers under _topo_handlers"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DENSE_TABLE_DISPATCH"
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
