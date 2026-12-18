[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "protocol_adapt_forward.hpp"
role = "ADAPTER"
site_id = "protocol_adapt_forward"
human_audit = "PENDING"

[identity.cka_binding]
domain = "protocol"
aggregate = "adapt"
action = "forward"

[[allowed_imports]]
target = "impl/connectors/conn_presentation_memory/protocol_schema_define/protocol_schema_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fwd_to_schema"
reason = "Use connector schema PORT."

[[allowed_imports]]
target = "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_memory"
reason = "Mediator reaches @P_memory_layout WorkspacePool inside .cpp only."

[[allowed_imports]]
target = "impl/memory_layout/memory_layout_compose/memory_layout_compose.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_memory"
reason = "Mediator calls memory materialize/materialize_zero inside .cpp only."

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_presentation_memory_ssot"
reason = "MemoryArenaPlan DTO shape."

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_presentation_memory_ssot"
reason = "ArenaLease opaque handle type."

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_presentation_memory_ssot"
reason = "ErrorCode status channel."

[[allowed_imports]]
target = "<memory>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "shared_ptr keep_alive opaque surface."

[[allowed_imports]]
target = "<cstdint>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "nbytes sizes for allocate_bytes."

[[interfaces]]
symbol = "conn_presentation_memory::create_workspace"
inputs = []
outputs = ["shared_ptr_void"]
intent = "Allocate memory-plane WorkspacePool behind opaque keep_alive."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_memory::adapt_forward_materialize"
inputs = ["MemoryArenaPlan", "keep_alive", "ArenaLease_out"]
outputs = ["ErrorCode"]
intent = "Materialize ArenaLease bytes via keep_alive workspace."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_memory::adapt_forward_materialize_zero"
inputs = ["MemoryArenaPlan", "keep_alive", "ArenaLease_out"]
outputs = ["ErrorCode"]
intent = "Materialize zero-filled ArenaLease via keep_alive workspace."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_memory::allocate_bytes"
inputs = ["nbytes", "zero_fill"]
outputs = ["AllocResult"]
intent = "Create workspace and materialize owned ArenaLease for presentation."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "PROTOCOL_ADAPT"
time_complexity = "O(n)"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "BOUNDED_DYNAMIC"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "DOMAIN_BUSINESS_LOGIC"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "Status"
