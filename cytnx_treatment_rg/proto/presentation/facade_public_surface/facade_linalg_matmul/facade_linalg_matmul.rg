[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_linalg_matmul.hpp"
role = "ADAPTER"
site_id = "facade_linalg_matmul"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "linalg"
action = "matmul"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_matmul_to_unitensor"
reason = "matmul reads and returns UniTensor."

[[allowed_imports]]
target = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Forward buffer addresses to modeling through the connector."

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "RankNLayout geometry."

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "Dtype and promotion inputs."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_linalg_matmul/facade_linalg_matmul.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "Read-only SSOT type reference."

[[allowed_imports]]
target = "<complex>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<cstdint>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::linalg::matmul"
inputs = ["left", "right"]
outputs = ["UniTensor"]
intent = "Rank-2 matrix product on UniTensor with baseline check order."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
time_complexity = "O(n)"
space_complexity = "O(n)"

[memory_and_effects]
memory_policy = "HEAP_ALLOWED"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "THROW_TYPED_ERROR"
error_domain = "cytnx::error"
