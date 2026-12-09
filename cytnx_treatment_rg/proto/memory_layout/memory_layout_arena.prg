[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "DOMAIN"
law_rank = 10
plane_id = "@P_memory_layout"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "NONE"

[identity.cka_binding]
domain = "memory"
aggregate = "layout"
action = "arena"

[layout]
proto_dir = "proto/memory_layout"
impl_dir = "impl/memory_layout"
test_dir = "test/memory_layout"

[[subplanes]]

[[sites]]
role = "ADAPTER"
impl_file = "memory_layout_compose.hpp"
interface_file = "NONE"
rg_file = "proto/memory_layout/memory_layout_compose/memory_layout_compose.rg"
trg_file = "proto/memory_layout/memory_layout_compose/memory_layout_compose.trg"
topo_subdir = "NONE"
intent = "compose memory"

[sites.cka_binding]
domain = "memory"
aggregate = "layout"
action = "compose"
[[sites]]
role = "PORT"
impl_file = "layout_format_contract.hpp"
interface_file = "NONE"
rg_file = "proto/memory_layout/layout_format_contract/layout_format_contract.rg"
trg_file = "proto/memory_layout/layout_format_contract/layout_format_contract.trg"
topo_subdir = "NONE"
intent = "layout format PORT"

[sites.cka_binding]
domain = "layout"
aggregate = "format"
action = "contract"
[[sites]]
role = "ADAPTER"
impl_file = "layout_dense_contiguous.hpp"
interface_file = "NONE"
rg_file = "proto/memory_layout/layout_dense_contiguous/layout_dense_contiguous.rg"
trg_file = "proto/memory_layout/layout_dense_contiguous/layout_dense_contiguous.trg"
topo_subdir = "NONE"
intent = "dense contiguous"

[sites.cka_binding]
domain = "layout"
aggregate = "dense"
action = "contiguous"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "arena_workspace_pool.hpp"
interface_file = "NONE"
rg_file = "proto/memory_layout/arena_workspace_pool/arena_workspace_pool.rg"
trg_file = "proto/memory_layout/arena_workspace_pool/arena_workspace_pool.trg"
topo_subdir = "NONE"
intent = "workspace pool"

[sites.cka_binding]
domain = "arena"
aggregate = "workspace"
action = "pool"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "arena_lease_issue.hpp"
interface_file = "NONE"
rg_file = "proto/memory_layout/arena_lease_issue/arena_lease_issue.rg"
trg_file = "proto/memory_layout/arena_lease_issue/arena_lease_issue.trg"
topo_subdir = "NONE"
intent = "issue ArenaLease"

[sites.cka_binding]
domain = "arena"
aggregate = "lease"
action = "issue"
[[sites]]
role = "ADAPTER"
impl_file = "memory_host_allocate.hpp"
interface_file = "NONE"
rg_file = "proto/memory_layout/memory_host_allocate/memory_host_allocate.rg"
trg_file = "proto/memory_layout/memory_host_allocate/memory_host_allocate.trg"
topo_subdir = "NONE"
intent = "host allocate"

[sites.cka_binding]
domain = "memory"
aggregate = "host"
action = "allocate"

[[intra_plane_edges]]
edge_id = "edge_compose_to_format"
edge_kind = "PORT"
from_cka = "memory.layout.compose"
to_cka = "layout.format.contract"
intent = "compose format"
[[intra_plane_edges]]
edge_id = "edge_compose_to_dense"
edge_kind = "PORT"
from_cka = "memory.layout.compose"
to_cka = "layout.dense.contiguous"
intent = "compose dense"
[[intra_plane_edges]]
edge_id = "edge_compose_to_pool"
edge_kind = "PORT"
from_cka = "memory.layout.compose"
to_cka = "arena.workspace.pool"
intent = "compose pool"
[[intra_plane_edges]]
edge_id = "edge_compose_to_lease"
edge_kind = "PORT"
from_cka = "memory.layout.compose"
to_cka = "arena.lease.issue"
intent = "compose lease"
[[intra_plane_edges]]
edge_id = "edge_compose_to_host"
edge_kind = "PORT"
from_cka = "memory.layout.compose"
to_cka = "memory.host.allocate"
intent = "compose host alloc"
[[intra_plane_edges]]
edge_id = "edge_lease_to_pool"
edge_kind = "PORT"
from_cka = "arena.lease.issue"
to_cka = "arena.workspace.pool"
intent = "lease from pool"
[[intra_plane_edges]]
edge_id = "edge_dense_to_format"
edge_kind = "PORT"
from_cka = "layout.dense.contiguous"
to_cka = "layout.format.contract"
intent = "dense obeys format"
[[intra_plane_edges]]
edge_id = "edge_host_to_format"
edge_kind = "PORT"
from_cka = "memory.host.allocate"
to_cka = "layout.format.contract"
intent = "alloc obeys format"
[[intra_plane_edges]]
edge_id = "edge_host_to_pool"
edge_kind = "PORT"
from_cka = "memory.host.allocate"
to_cka = "arena.workspace.pool"
intent = "host allocate uses workspace pool type"
[[intra_plane_edges]]
edge_id = "edge_host_to_lease"
edge_kind = "PORT"
from_cka = "memory.host.allocate"
to_cka = "arena.lease.issue"
intent = "host allocate calls issue_lease"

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

