[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "DOMAIN"
law_rank = 10
plane_id = "@P_planner"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "NONE"

[identity.cka_binding]
domain = "planner"
aggregate = "control"
action = "path"

[layout]
proto_dir = "proto/planner"
impl_dir = "impl/planner"
test_dir = "test/planner"

[[subplanes]]

[[sites]]
role = "ADAPTER"
impl_file = "planner_pipeline_compose.hpp"
interface_file = "NONE"
rg_file = "proto/planner/planner_pipeline_compose/planner_pipeline_compose.rg"
trg_file = "proto/planner/planner_pipeline_compose/planner_pipeline_compose.trg"
topo_subdir = "NONE"
intent = "compose planner"

[sites.cka_binding]
domain = "planner"
aggregate = "pipeline"
action = "compose"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "plan_signature_cache.hpp"
interface_file = "NONE"
rg_file = "proto/planner/plan_signature_cache/plan_signature_cache.rg"
trg_file = "proto/planner/plan_signature_cache/plan_signature_cache.trg"
topo_subdir = "NONE"
intent = "eager micro plan cache"

[sites.cka_binding]
domain = "plan"
aggregate = "signature"
action = "cache"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "layout_backend_negotiate.hpp"
interface_file = "NONE"
rg_file = "proto/planner/layout_backend_negotiate/layout_backend_negotiate.rg"
trg_file = "proto/planner/layout_backend_negotiate/layout_backend_negotiate.trg"
topo_subdir = "NONE"
intent = "Dense+BLAS wire"

[sites.cka_binding]
domain = "layout"
aggregate = "backend"
action = "negotiate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "memory_arena_plan.hpp"
interface_file = "NONE"
rg_file = "proto/planner/memory_arena_plan/memory_arena_plan.rg"
trg_file = "proto/planner/memory_arena_plan/memory_arena_plan.trg"
topo_subdir = "NONE"
intent = "arena plan"

[sites.cka_binding]
domain = "memory"
aggregate = "arena"
action = "plan"
[[sites]]
role = "PORT"
impl_file = "layout_plan_contract.hpp"
interface_file = "NONE"
rg_file = "proto/planner/layout_plan_contract/layout_plan_contract.rg"
trg_file = "proto/planner/layout_plan_contract/layout_plan_contract.trg"
topo_subdir = "NONE"
intent = "layout plan PORT"

[sites.cka_binding]
domain = "layout"
aggregate = "plan"
action = "contract"
[[sites]]
role = "PORT"
impl_file = "backend_plan_contract.hpp"
interface_file = "NONE"
rg_file = "proto/planner/backend_plan_contract/backend_plan_contract.rg"
trg_file = "proto/planner/backend_plan_contract/backend_plan_contract.trg"
topo_subdir = "NONE"
intent = "backend plan PORT"

[sites.cka_binding]
domain = "backend"
aggregate = "plan"
action = "contract"

[[intra_plane_edges]]
edge_id = "edge_pipe_to_cache"
edge_kind = "PORT"
from_cka = "planner.pipeline.compose"
to_cka = "plan.signature.cache"
intent = "pipeline uses cache"
[[intra_plane_edges]]
edge_id = "edge_pipe_to_negotiate"
edge_kind = "PORT"
from_cka = "planner.pipeline.compose"
to_cka = "layout.backend.negotiate"
intent = "pipeline negotiates"
[[intra_plane_edges]]
edge_id = "edge_pipe_to_arena"
edge_kind = "PORT"
from_cka = "planner.pipeline.compose"
to_cka = "memory.arena.plan"
intent = "pipeline arena plan"
[[intra_plane_edges]]
edge_id = "edge_pipe_to_layout_port"
edge_kind = "PORT"
from_cka = "planner.pipeline.compose"
to_cka = "layout.plan.contract"
intent = "pipeline layout port"
[[intra_plane_edges]]
edge_id = "edge_pipe_to_backend_port"
edge_kind = "PORT"
from_cka = "planner.pipeline.compose"
to_cka = "backend.plan.contract"
intent = "pipeline backend port"
[[intra_plane_edges]]
edge_id = "edge_cache_to_negotiate"
edge_kind = "PORT"
from_cka = "plan.signature.cache"
to_cka = "layout.backend.negotiate"
intent = "cache wraps negotiate_from_meta"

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

