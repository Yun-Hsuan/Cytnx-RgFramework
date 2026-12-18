[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "protocol_schema_define.hpp"
role = "PORT"
site_id = "protocol_schema_define"
human_audit = "PENDING"

[identity.cka_binding]
domain = "protocol"
aggregate = "schema"
action = "define"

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

[[interfaces]]
symbol = "protocol_schema_define::apply"
inputs = []
outputs = ["Status"]
intent = "wire schema"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_CONFIG"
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
