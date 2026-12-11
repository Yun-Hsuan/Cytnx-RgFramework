[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_gncon_launch.hpp"
role = "ADAPTER"
site_id = "facade_gncon_launch"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "gncon"
action = "launch"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_gncon_to_unitensor"
reason = "Gncon reads UniTensor public methods and contracts pairs with UniTensor::contract."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_gncon_to_bond"
reason = "Gncon throws public error."

[[allowed_imports]]
target = "<string>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Gncon names and task text."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Gncon tensor slots."

[[allowed_imports]]
target = "<memory>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Shared Gncon state."

[[allowed_imports]]
target = "<cstdint>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<map>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<utility>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_gncon_launch/facade_gncon_launch.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "<algorithm>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<fstream>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<iostream>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<stack>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::Gncon"
inputs = ["fname", "gncon_type"]
outputs = ["Gncon"]
intent = "Public pairwise-task contraction planner."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Gncon::operator="
inputs = ["rhs"]
outputs = ["Gncon"]
intent = "Share the source Gncon state."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Gncon::from_file"
inputs = ["fname", "gncon_type"]
outputs = ["void"]
intent = "Read at most 1024 lines of Gncon text and parse them."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Gncon::from_string"
inputs = ["contents", "gncon_type"]
outputs = ["void"]
intent = "Parse pairwise task lines."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Gncon::contract"
inputs = ["tensors", "tout", "alias", "contract_order"]
outputs = ["Gncon"]
intent = "Build a Regular Gncon and keep the commented baseline plan as a no-op."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Gncon::contract_plan"
inputs = ["tensors", "tout", "alias", "contract_order"]
outputs = ["void"]
intent = "Keep the commented baseline no-op and prepare tensor slots."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Gncon::put_uni_tensor"
inputs = ["name", "tensor"]
outputs = ["void"]
intent = "Store a tensor and rewrite labels from the task table."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Gncon::put_uni_tensors"
inputs = ["names", "tensors"]
outputs = ["void"]
intent = "Store several named tensors."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Gncon::get_optimal_order"
inputs = ["gncon_type"]
outputs = ["string"]
intent = "Search an order over placed tensor shapes."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Gncon::launch"
inputs = ["optimal", "contract_order", "gncon_type"]
outputs = ["UniTensor"]
intent = "Contract pairs with UniTensor::contract and permute to TOUT when those labels exist."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Gncon::clear"
inputs = []
outputs = ["void"]
intent = "Clear stored Gncon state."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Gncon::clone"
inputs = []
outputs = ["Gncon"]
intent = "Copy the Gncon description."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Gncon::print_net"
inputs = []
outputs = ["void"]
intent = "Print the Gncon description."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Gncon::save_file"
inputs = ["fname"]
outputs = ["void"]
intent = "Write the Gncon text description."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_CONFIG"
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
