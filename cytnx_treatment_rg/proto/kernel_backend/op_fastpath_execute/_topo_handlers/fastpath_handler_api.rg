[identity]
schema_type = "RG"
state = "FRACTURE_VERIFY"
law_rank = 0
target_node = "fastpath_handler_api.hpp"
role = "DOMAIN_CORE"
site_id = "fastpath_handler_api"
human_audit = "PENDING"

[identity.cka_binding]
domain = "fastpath"
aggregate = "handler"
action = "api"

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_kernel_ssot"
reason = "schedule types"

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
symbol = "kernel::dispatch_fastpath"
inputs = []
outputs = ["ErrorCode"]
intent = "Declared trampoline entry for hub"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "kernel::k_fastpath_table"
inputs = []
outputs = ["FastpathHandler[]"]
intent = "Table symbol decl"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECL_ONLY"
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
