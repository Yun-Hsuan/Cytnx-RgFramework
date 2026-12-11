[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "SSOT"
law_rank = 10
plane_id = "@P_ssot"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "NONE"

[identity.cka_binding]
domain = "ssot"
aggregate = "schema"
action = "catalog"

[layout]
proto_dir = "proto/ssot"
impl_dir = "impl/ssot"
test_dir = "test/ssot"

[[subplanes]]

[[sites]]
role = "PORT"
impl_file = "schema_build_define.hpp"
interface_file = "NONE"
rg_file = "proto/ssot/schema_build_define/schema_build_define.rg"
trg_file = "proto/ssot/schema_build_define/schema_build_define.trg"
topo_subdir = "NONE"
intent = "BuildManifest catalog"

[sites.cka_binding]
domain = "schema"
aggregate = "build"
action = "define"

[[sites]]
role = "PORT"
impl_file = "schema_dtype_define.hpp"
interface_file = "NONE"
rg_file = "proto/ssot/schema_dtype_define/schema_dtype_define.rg"
trg_file = "proto/ssot/schema_dtype_define/schema_dtype_define.trg"
topo_subdir = "NONE"
intent = "Dtype enum"

[sites.cka_binding]
domain = "schema"
aggregate = "dtype"
action = "define"

[[sites]]
role = "PORT"
impl_file = "schema_device_define.hpp"
interface_file = "NONE"
rg_file = "proto/ssot/schema_device_define/schema_device_define.rg"
trg_file = "proto/ssot/schema_device_define/schema_device_define.trg"
topo_subdir = "NONE"
intent = "Device enum"

[sites.cka_binding]
domain = "schema"
aggregate = "device"
action = "define"

[[sites]]
role = "PORT"
impl_file = "schema_error_define.hpp"
interface_file = "NONE"
rg_file = "proto/ssot/schema_error_define/schema_error_define.rg"
trg_file = "proto/ssot/schema_error_define/schema_error_define.trg"
topo_subdir = "NONE"
intent = "Error codes"

[sites.cka_binding]
domain = "schema"
aggregate = "error"
action = "define"

[[sites]]
role = "PORT"
impl_file = "schema_handle_define.hpp"
interface_file = "NONE"
rg_file = "proto/ssot/schema_handle_define/schema_handle_define.rg"
trg_file = "proto/ssot/schema_handle_define/schema_handle_define.trg"
topo_subdir = "NONE"
intent = "Opaque plan handle"

[sites.cka_binding]
domain = "schema"
aggregate = "handle"
action = "define"

[[sites]]
role = "PORT"
impl_file = "schema_layout_define.hpp"
interface_file = "NONE"
rg_file = "proto/ssot/schema_layout_define/schema_layout_define.rg"
trg_file = "proto/ssot/schema_layout_define/schema_layout_define.trg"
topo_subdir = "NONE"
intent = "Dense layout descriptor"

[sites.cka_binding]
domain = "schema"
aggregate = "layout"
action = "define"

[[sites]]
role = "PORT"
impl_file = "schema_network_define.hpp"
interface_file = "NONE"
rg_file = "proto/ssot/schema_network_define/schema_network_define.rg"
trg_file = "proto/ssot/schema_network_define/schema_network_define.trg"
topo_subdir = "NONE"
intent = "Cold OpRequestSpec DTO"

[sites.cka_binding]
domain = "schema"
aggregate = "network"
action = "define"

[[sites]]
role = "PORT"
impl_file = "schema_tensor_define.hpp"
interface_file = "NONE"
rg_file = "proto/ssot/schema_tensor_define/schema_tensor_define.rg"
trg_file = "proto/ssot/schema_tensor_define/schema_tensor_define.trg"
topo_subdir = "NONE"
intent = "BondSpec SymmetryKind TensorMeta POD"

[sites.cka_binding]
domain = "schema"
aggregate = "tensor"
action = "define"

[[intra_plane_edges]]
edge_id = "edge_handle_to_dtype"
edge_kind = "PORT"
from_cka = "schema.handle.define"
to_cka = "schema.dtype.define"
intent = "ColdPlanResult DenseBufferView use Dtype"

[[intra_plane_edges]]
edge_id = "edge_handle_to_layout"
edge_kind = "PORT"
from_cka = "schema.handle.define"
to_cka = "schema.layout.define"
intent = "DenseBufferView use RankNLayout"

[[intra_plane_edges]]
edge_id = "edge_handle_to_network"
edge_kind = "PORT"
from_cka = "schema.handle.define"
to_cka = "schema.network.define"
intent = "ColdPlanResult embeds network DTOs"

[[intra_plane_edges]]
edge_id = "edge_network_to_dtype"
edge_kind = "PORT"
from_cka = "schema.network.define"
to_cka = "schema.dtype.define"
intent = "OpRequestSpec uses Dtype"

[[intra_plane_edges]]
edge_id = "edge_network_to_device"
edge_kind = "PORT"
from_cka = "schema.network.define"
to_cka = "schema.device.define"
intent = "OpRequestSpec uses Device"

[[intra_plane_edges]]
edge_id = "edge_network_to_layout"
edge_kind = "PORT"
from_cka = "schema.network.define"
to_cka = "schema.layout.define"
intent = "OpRequestSpec uses RankNLayout"

[[intra_plane_edges]]
edge_id = "edge_layout_to_dtype"
edge_kind = "PORT"
from_cka = "schema.layout.define"
to_cka = "schema.dtype.define"
intent = "dtype_nbytes width"

[[intra_plane_edges]]
edge_id = "edge_layout_to_error"
edge_kind = "PORT"
from_cka = "schema.layout.define"
to_cka = "schema.error.define"
intent = "fold and byte count status"

[[intra_plane_edges]]
edge_id = "edge_tensor_to_layout"
edge_kind = "PORT"
from_cka = "schema.tensor.define"
to_cka = "schema.layout.define"
intent = "TensorMeta bond array uses k_rank_n_cap"

[[intra_plane_edges]]
edge_id = "edge_tensor_to_dtype"
edge_kind = "PORT"
from_cka = "schema.tensor.define"
to_cka = "schema.dtype.define"
intent = "TensorMeta uses Dtype"

[contract_syntax_profile]
core_non_derogation = true

[contract_syntax_profile.prg_profile]
node_kind = "PLANE_PRG"
architectural_pattern = "ports_and_adapters"
allowed_roles = ["PORT"]

[contract_syntax_profile.rg_profile.predicates]
hoare_mode = "OPTIONAL"
algorithm_bounds = "REQUIRED"
banned_ast_policy = "REQUIRED"

[contract_syntax_profile.rg_profile.rg_vocabulary.extensions]
strategy_tokens = ["DECLARATIVE_DATA_ONLY"]
banned_ast_categories = ["SHARED_MUTABLE_GLOBAL", "STATIC_MUTABLE_STORAGE", "BEHAVIORAL_FUNCTION_BODY", "SINGLETON_REGISTRY", "AMBIENT_IO_CALL"]
memory_policy_tokens = []
ownership_model_tokens = []
failure_mode_subset = ["NOEXCEPT_TOTAL"]

[contract_syntax_profile.rg_profile.rg_vocabulary.host_ast_map]

[contract_syntax_profile.trg_profile.trg_vocabulary.extensions]
mechanism_tokens = []
bond_id_tokens = []
callee_site_tokens = []

[contract_syntax_profile.trg_profile.trg_vocabulary.column_map]

[naming_law]
impl_leaf_pattern = "<stem>.hpp"
export_spelling = "snake_case"
host_manifests = []

[ast_binding]
port_dto_check = "STRICT"
host_rules = ["SSOT_INERT_TYPES_ONLY"]

[capability_whitelist]
allowed_ambient_io = []

[domain_invariants]
rules = ["SSOT inert types only; zero runtime state."]

[test_projection]
draft_test_rw = true
acceptance_gate = "OPTIONAL"
notes = ["DUMMY OK for pure-type sites."]

[draft_fill_notes]
notes = ["Do not import Domain/Connector into SSOT."]

