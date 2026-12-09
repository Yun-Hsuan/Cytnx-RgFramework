[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "schema_handle_define.hpp"
role = "PORT"
site_id = "schema_handle_define"
human_audit = "PENDING"

[identity.cka_binding]
domain = "schema"
aggregate = "handle"
action = "define"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_handle_to_dtype"
reason = "DenseBufferView dtype field."

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_handle_to_layout"
reason = "DenseBufferView layout field."

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_handle_to_network"
reason = "ColdPlanResult embeds network DTOs."

[[interfaces]]
symbol = "cytnx::ssot::PlanHandle"
inputs = []
outputs = ["PlanHandle"]
intent = "Opaque plan handle"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::ssot::ArenaLease"
inputs = []
outputs = ["ArenaLease"]
intent = "Opaque arena lease handle"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::ssot::DenseBufferView"
inputs = []
outputs = ["DenseBufferView"]
intent = "Owned Matmul result view surface"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::ssot::ColdPlanResult"
inputs = []
outputs = ["ColdPlanResult"]
intent = "Inert POD cold-path DTO: plan fields, ArenaLease, promote-ready OpRequestSpec (no keep_alive)."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_DATA_ONLY"
time_complexity = "NOT_APPLICABLE"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "NONE"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "PURE"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "STATIC_MUTABLE_STORAGE", "BEHAVIORAL_FUNCTION_BODY", "SINGLETON_REGISTRY", "AMBIENT_IO_CALL"]

[failure_mode]
mode = "NOEXCEPT_TOTAL"
error_domain = "NONE"
