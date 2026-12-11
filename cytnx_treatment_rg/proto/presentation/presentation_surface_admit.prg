[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "DOMAIN"
law_rank = 10
plane_id = "@P_presentation"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "NONE"

[identity.cka_binding]
domain = "presentation"
aggregate = "surface"
action = "admit"

[layout]
proto_dir = "proto/presentation"
impl_dir = "impl/presentation"
test_dir = "test/presentation"

[[subplanes]]
cka = "facade.public_surface.region"
prg_path = "proto/presentation/facade_public_surface/facade_public_surface_region.prg"
intent = "facade_public_surface subplane under @P_presentation"

[[sites]]

[[intra_plane_edges]]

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
strategy_tokens = ["DECLARATIVE_CONFIG", "DELEGATE_ONLY", "EAGER_ONE_OP"]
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
  "Public type names stay PascalCase, including UniTensor Bond Storage Network LinOp Symmetry Accessor Scalar.",
  "Public functions methods and variables use snake_case, including init matmul permute_ is_contiguous get_block.",
  "Namespaces stay lowercase, including cytnx linalg algo.",
  "Geometry stays RankNLayout plus the buffer it describes.",
  "No public class Tensor in this campaign.",
  "Facade does not include impl/modeling or impl/kernel_backend.",
  "Facade does not name a vendor."
]

[test_projection]
draft_test_rw = true
acceptance_gate = "OPTIONAL"
notes = ["Unit mirrors under test/presentation."]

[draft_fill_notes]
notes = ["DRAFT presentation facade. binding_py is not registered yet."]
