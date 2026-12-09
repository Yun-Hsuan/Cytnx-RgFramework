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
target = "impl/connectors/conn_packaging_backend/protocol_schema_define/protocol_schema_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fwd_to_schema"
reason = "Use connector schema PORT."

[[allowed_imports]]
target = "impl/packaging/vendor_probe_contract/vendor_probe_contract.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_packaging_backend"
reason = "Mediator reaches @P_packaging vendor probe inside .cpp only."

[[interfaces]]
symbol = "conn_packaging_backend::adapt_forward_vendor"
inputs = []
outputs = ["const_char_ptr"]
intent = "Return BLAS vendor name string without publishing packaging Domain AST."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "PROTOCOL_ADAPT"
time_complexity = "O(1)"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "NONE"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "PURE"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "DOMAIN_BUSINESS_LOGIC"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "Status"
