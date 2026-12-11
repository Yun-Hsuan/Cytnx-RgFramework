[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_unitensor_block.hpp"
role = "ADAPTER"
site_id = "facade_unitensor_block"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "block"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_block_to_unitensor"
reason = "Block access operates on UniTensor."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_block_to_bond"
reason = "Symmetry index queries return Bond values."

[[allowed_imports]]
target = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Block modeling calls go through the connector."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_block/facade_unitensor_block.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "<cstring>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::UniTensor::get_block"
inputs = ["index"]
outputs = ["UniTensor"]
intent = "Independent copy of one stored block."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get_block_"
inputs = ["index"]
outputs = ["UniTensor"]
intent = "Shared view of one stored block."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get_blocks"
inputs = []
outputs = ["UniTensor"]
intent = "Copies of every block. Dense faults."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get_blocks_"
inputs = []
outputs = ["UniTensor"]
intent = "Shared views of every block. Dense faults."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::put_block"
inputs = ["block", "index"]
outputs = ["void"]
intent = "Copy values into one stored block."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::put_block_"
inputs = ["block", "index"]
outputs = ["void"]
intent = "Share the incoming buffer with one stored block."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DELEGATE_ONLY"
time_complexity = "O(n)"
space_complexity = "O(n)"

[memory_and_effects]
memory_policy = "HEAP_ALLOWED"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "OWNED_STATE_MUTATION"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "THROW_TYPED_ERROR"
error_domain = "cytnx::error"
