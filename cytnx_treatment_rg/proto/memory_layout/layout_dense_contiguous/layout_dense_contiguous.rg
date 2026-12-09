[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "layout_dense_contiguous.hpp"
role = "ADAPTER"
site_id = "layout_dense_contiguous"
human_audit = "PENDING"

[identity.cka_binding]
domain = "layout"
aggregate = "dense"
action = "contiguous"

[[allowed_imports]]
target = "impl/memory_layout/layout_format_contract/layout_format_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_dense_to_format"
reason = "format"

[[interfaces]]
symbol = "layout_dense_contiguous::build"
inputs = []
outputs = ["Status"]
intent = "layout_dense_contiguous"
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
