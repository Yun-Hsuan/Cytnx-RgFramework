[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "memory_layout_compose.hpp"
role = "ADAPTER"
site_id = "memory_layout_compose"
human_audit = "PENDING"

[identity.cka_binding]
domain = "memory"
aggregate = "layout"
action = "compose"

[[allowed_imports]]
target = "impl/memory_layout/layout_format_contract/layout_format_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_compose_to_format"
reason = "format"

[[allowed_imports]]
target = "impl/memory_layout/layout_dense_contiguous/layout_dense_contiguous.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_compose_to_dense"
reason = "dense"

[[allowed_imports]]
target = "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_compose_to_pool"
reason = "pool"

[[allowed_imports]]
target = "impl/memory_layout/arena_lease_issue/arena_lease_issue.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_compose_to_lease"
reason = "lease"

[[allowed_imports]]
target = "impl/memory_layout/memory_host_allocate/memory_host_allocate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_compose_to_host"
reason = "host"

[[allowed_imports]]
target = "impl/connectors/conn_memory_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_memory_backend"
reason = "lease to kernel"

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_memory_ssot"
reason = "Layout"

[[interfaces]]
symbol = "memory::materialize"
inputs = ["MemoryArenaPlan", "WorkspacePool", "ArenaLease_out"]
outputs = ["ErrorCode"]
intent = "Materialize ArenaLease bytes from plan."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "memory::materialize_zero"
inputs = ["MemoryArenaPlan", "WorkspacePool", "ArenaLease_out"]
outputs = ["ErrorCode"]
intent = "Materialize then zero-fill ArenaLease."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DELEGATE_ONLY"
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
