[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "DOMAIN"
law_rank = 10
plane_id = "@P_modeling"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "NONE"

[identity.cka_binding]
domain = "modeling"
aggregate = "domain"
action = "shell"

[layout]
proto_dir = "proto/modeling"
impl_dir = "impl/modeling"
test_dir = "test/modeling"

[[subplanes]]

[[sites]]
role = "ADAPTER"
impl_file = "modeling_graph_compose.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/modeling_graph_compose/modeling_graph_compose.rg"
trg_file = "proto/modeling/modeling_graph_compose/modeling_graph_compose.trg"
topo_subdir = "NONE"
intent = "compose modeling graph"

[sites.cka_binding]
domain = "modeling"
aggregate = "graph"
action = "compose"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "dtype_promote_resolve.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/dtype_promote_resolve/dtype_promote_resolve.rg"
trg_file = "proto/modeling/dtype_promote_resolve/dtype_promote_resolve.trg"
topo_subdir = "NONE"
intent = "dtype promotion"

[sites.cka_binding]
domain = "dtype"
aggregate = "promote"
action = "resolve"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_matrix_multiply.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_matrix_multiply/array_matrix_multiply.rg"
trg_file = "proto/modeling/array_matrix_multiply/array_matrix_multiply.trg"
topo_subdir = "NONE"
intent = "unlabeled Matmul entry"

[sites.cka_binding]
domain = "array"
aggregate = "matrix"
action = "multiply"
[[sites]]
role = "PORT"
impl_file = "planner_submit_contract.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/planner_submit_contract/planner_submit_contract.rg"
trg_file = "proto/modeling/planner_submit_contract/planner_submit_contract.trg"
topo_subdir = "NONE"
intent = "cold submit PORT"

[sites.cka_binding]
domain = "planner"
aggregate = "submit"
action = "contract"
[[sites]]
role = "PORT"
impl_file = "backend_launch_contract.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/backend_launch_contract/backend_launch_contract.rg"
trg_file = "proto/modeling/backend_launch_contract/backend_launch_contract.trg"
topo_subdir = "NONE"
intent = "hot launch PORT"

[sites.cka_binding]
domain = "backend"
aggregate = "launch"
action = "contract"

[[intra_plane_edges]]
edge_id = "edge_compose_to_matmul"
edge_kind = "PORT"
from_cka = "modeling.graph.compose"
to_cka = "array.matrix.multiply"
intent = "compose wires matmul"
[[intra_plane_edges]]
edge_id = "edge_matmul_to_dtype"
edge_kind = "PORT"
from_cka = "array.matrix.multiply"
to_cka = "dtype.promote.resolve"
intent = "matmul uses dtype promote"
[[intra_plane_edges]]
edge_id = "edge_matmul_to_planner_port"
edge_kind = "PORT"
from_cka = "array.matrix.multiply"
to_cka = "planner.submit.contract"
intent = "matmul cold submit"
[[intra_plane_edges]]
edge_id = "edge_matmul_to_launch_port"
edge_kind = "PORT"
from_cka = "array.matrix.multiply"
to_cka = "backend.launch.contract"
intent = "matmul hot launch"

[contract_syntax_profile]
core_non_derogation = true

[contract_syntax_profile.prg_profile]
node_kind = "PLANE_PRG"
architectural_pattern = "ports_and_adapters"
allowed_roles = ["DOMAIN_CORE", "PORT", "ADAPTER"]

[contract_syntax_profile.rg_profile.predicates]
hoare_mode = "OPTIONAL"
algorithm_bounds = "REQUIRED"
banned_ast_policy = "REQUIRED"

[contract_syntax_profile.rg_profile.rg_vocabulary.extensions]
strategy_tokens = ["DECLARATIVE_CONFIG", "DELEGATE_ONLY", "EAGER_ONE_OP", "DENSE_BLAS_MATMUL", "NATIVE_INTEGER_MATMUL"]
banned_ast_categories = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]
memory_policy_tokens = []
ownership_model_tokens = []
failure_mode_subset = []

[contract_syntax_profile.rg_profile.rg_vocabulary.host_ast_map]

[contract_syntax_profile.trg_profile.trg_vocabulary.extensions]
mechanism_tokens = ["lifecycle_hook", "direct_call"]
bond_id_tokens = []
callee_site_tokens = []

[contract_syntax_profile.trg_profile.trg_vocabulary.column_map]

[naming_law]
impl_leaf_pattern = "<stem>.hpp"
export_spelling = "snake_case"
host_manifests = []

[ast_binding]
port_dto_check = "STRICT"
host_rules = ["NO_DIRECT_DOMAIN_DOMAIN_IMPORT"]

[capability_whitelist]
allowed_ambient_io = []

[domain_invariants]
rules = [
  "Slice-2 strangler only; no presentation/persistence.",
  "Illegal Domain-Domain AST import must fail closed.",
  "Build and test only under Pixi packaging env."
]

[test_projection]
draft_test_rw = true
acceptance_gate = "OPTIONAL"
notes = ["Unit mirrors under test/<plane>/<site>/."]

[draft_fill_notes]
notes = ["Matmul unlabeled CPU only; DRAFT state."]

