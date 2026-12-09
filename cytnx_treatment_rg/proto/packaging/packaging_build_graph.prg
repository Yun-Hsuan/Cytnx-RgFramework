[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "DOMAIN"
law_rank = 10
plane_id = "@P_packaging"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "NONE"

[identity.cka_binding]
domain = "packaging"
aggregate = "build"
action = "graph"

[layout]
proto_dir = "proto/packaging"
impl_dir = "impl/packaging"
test_dir = "test/packaging"

[[subplanes]]

[[sites]]
role = "ADAPTER"
impl_file = "pixi.toml"
interface_file = "NONE"
rg_file = "proto/packaging/env_recipe_define/env_recipe_define.rg"
trg_file = "proto/packaging/env_recipe_define/env_recipe_define.trg"
topo_subdir = "NONE"
intent = "slim Pixi env"

[sites.cka_binding]
domain = "env"
aggregate = "recipe"
action = "define"

[[sites]]
role = "DOMAIN_CORE"
impl_file = "version.cmake"
interface_file = "NONE"
rg_file = "proto/packaging/version_manifest_sync/version_manifest_sync.rg"
trg_file = "proto/packaging/version_manifest_sync/version_manifest_sync.trg"
topo_subdir = "NONE"
intent = "version authority"

[sites.cka_binding]
domain = "version"
aggregate = "manifest"
action = "sync"

[[sites]]
role = "DOMAIN_CORE"
impl_file = "CMakePresets.json"
interface_file = "NONE"
rg_file = "proto/packaging/build_preset_define/build_preset_define.rg"
trg_file = "proto/packaging/build_preset_define/build_preset_define.trg"
topo_subdir = "NONE"
intent = "openblas-cpu presets"

[sites.cka_binding]
domain = "build"
aggregate = "preset"
action = "define"

[[sites]]
role = "ADAPTER"
impl_file = "CMakeLists.txt"
interface_file = "NONE"
rg_file = "proto/packaging/build_graph_compose/build_graph_compose.rg"
trg_file = "proto/packaging/build_graph_compose/build_graph_compose.trg"
topo_subdir = "NONE"
intent = "compose packaging graph"

[sites.cka_binding]
domain = "build"
aggregate = "graph"
action = "compose"

[[sites]]
role = "PORT"
impl_file = "vendor_probe_contract.hpp"
interface_file = "NONE"
rg_file = "proto/packaging/vendor_probe_contract/vendor_probe_contract.rg"
trg_file = "proto/packaging/vendor_probe_contract/vendor_probe_contract.trg"
topo_subdir = "NONE"
intent = "vendor probe PORT"

[sites.cka_binding]
domain = "vendor"
aggregate = "probe"
action = "contract"

[[sites]]
role = "ADAPTER"
impl_file = "vendor_blas_resolve.cmake"
interface_file = "NONE"
rg_file = "proto/packaging/vendor_blas_resolve/vendor_blas_resolve.rg"
trg_file = "proto/packaging/vendor_blas_resolve/vendor_blas_resolve.trg"
topo_subdir = "NONE"
intent = "OpenBLAS resolve via Pixi"

[sites.cka_binding]
domain = "vendor"
aggregate = "blas"
action = "resolve"

[[intra_plane_edges]]
edge_id = "edge_compose_to_preset"
edge_kind = "PORT"
from_cka = "build.graph.compose"
to_cka = "build.preset.define"
intent = "compose reads presets"

[[intra_plane_edges]]
edge_id = "edge_compose_to_version"
edge_kind = "PORT"
from_cka = "build.graph.compose"
to_cka = "version.manifest.sync"
intent = "compose reads version"

[[intra_plane_edges]]
edge_id = "edge_compose_to_env"
edge_kind = "PORT"
from_cka = "build.graph.compose"
to_cka = "env.recipe.define"
intent = "compose discovers env"

[[intra_plane_edges]]
edge_id = "edge_env_to_preset"
edge_kind = "PORT"
from_cka = "env.recipe.define"
to_cka = "build.preset.define"
intent = "env aligns presets"

[[intra_plane_edges]]
edge_id = "edge_compose_to_vendor_probe"
edge_kind = "PORT"
from_cka = "build.graph.compose"
to_cka = "vendor.probe.contract"
intent = "compose uses vendor PORT"

[[intra_plane_edges]]
edge_id = "edge_blas_to_probe"
edge_kind = "PORT"
from_cka = "vendor.blas.resolve"
to_cka = "vendor.probe.contract"
intent = "BLAS adapter fills probe"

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
impl_leaf_pattern = "<stem>.<ext>"
export_spelling = "snake_case"
host_manifests = []

[ast_binding]
port_dto_check = "STRICT"
host_rules = ["NO_DIRECT_DOMAIN_DOMAIN_IMPORT"]

[capability_whitelist]
allowed_ambient_io = ["FILESYSTEM", "PROCESS_ENV"]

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

