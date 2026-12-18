[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "protocol_adapt_reverse.hpp"
role = "ADAPTER"
site_id = "protocol_adapt_reverse"
human_audit = "PENDING"

[identity.cka_binding]
domain = "protocol"
aggregate = "adapt"
action = "reverse"

[[allowed_imports]]
target = "impl/connectors/conn_presentation_memory/protocol_schema_define/protocol_schema_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_rev_to_schema"
reason = "Use connector schema PORT."

[[interfaces]]
symbol = "conn_presentation_memory::reverse_noop"
inputs = []
outputs = []
intent = "Reverse path is noop; revoke is keep_alive drop."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "PROTOCOL_ADAPT"
time_complexity = "O(1)"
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
