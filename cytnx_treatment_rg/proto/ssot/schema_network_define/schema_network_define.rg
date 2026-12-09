[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "schema_network_define.hpp"
role = "PORT"
site_id = "schema_network_define"
human_audit = "PENDING"

[identity.cka_binding]
domain = "schema"
aggregate = "network"
action = "define"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_network_to_dtype"
reason = "OpRequestSpec dtype fields."

[[allowed_imports]]
target = "impl/ssot/schema_device_define/schema_device_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_network_to_device"
reason = "OpRequestSpec device field."

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_network_to_layout"
reason = "OpRequestSpec layout fields."

[[interfaces]]
symbol = "cytnx::ssot::OpRequestSpec"
inputs = []
outputs = ["OpRequestSpec"]
intent = "Cold OpRequestSpec DTO"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::ssot::VendorKind"
inputs = []
outputs = ["VendorKind"]
intent = "Vendor subplane selector enum"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::ssot::OpKind"
inputs = []
outputs = ["OpKind"]
intent = "Kernel op kind Matmul Gemm Det"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::ssot::KernelScheduleSpec"
inputs = []
outputs = ["KernelScheduleSpec"]
intent = "Kernel schedule DTO including VendorKind"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::ssot::MemoryArenaPlan"
inputs = []
outputs = ["MemoryArenaPlan"]
intent = "Memory arena plan DTO"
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
