[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "DOMAIN"
law_rank = 10
plane_id = "@P_kernel_backend"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "NONE"

[identity.cka_binding]
domain = "kernel"
aggregate = "backend"
action = "dispatch"

[layout]
proto_dir = "proto/kernel_backend"
impl_dir = "impl/kernel_backend"
test_dir = "test/kernel_backend"

[[subplanes]]
cka = "vendor.openblas.region"
prg_path = "proto/kernel_backend/vendor_openblas/vendor_openblas.prg"
intent = "OpenBLAS vendor subplane; no cross-vendor edges"
[[subplanes]]
cka = "vendor.host_native.region"
prg_path = "proto/kernel_backend/vendor_host_native/vendor_host_native.prg"
intent = "Host-native vendor subplane; no cross-vendor edges"
[[subplanes]]
cka = "vendor.mkl.region"
prg_path = "proto/kernel_backend/vendor_mkl/vendor_mkl.prg"
intent = "MKL vendor subplane skeleton; no OpenBLAS includes"
[[subplanes]]
cka = "vendor.cublas.region"
prg_path = "proto/kernel_backend/vendor_cublas/vendor_cublas.prg"
intent = "cuBLAS vendor subplane skeleton; no OpenBLAS includes"

[[sites]]
role = "ADAPTER"
impl_file = "backend_dispatch_compose.hpp"
interface_file = "NONE"
rg_file = "proto/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.rg"
trg_file = "proto/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.trg"
topo_subdir = "NONE"
intent = "compose dispatch"

[sites.cka_binding]
domain = "backend"
aggregate = "dispatch"
action = "compose"
[[sites]]
role = "PORT"
impl_file = "kernel_family_contract.hpp"
interface_file = "NONE"
rg_file = "proto/kernel_backend/kernel_family_contract/kernel_family_contract.rg"
trg_file = "proto/kernel_backend/kernel_family_contract/kernel_family_contract.trg"
topo_subdir = "NONE"
intent = "kernel family PORT"

[sites.cka_binding]
domain = "kernel"
aggregate = "family"
action = "contract"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "plan_schedule_bind.hpp"
interface_file = "NONE"
rg_file = "proto/kernel_backend/plan_schedule_bind/plan_schedule_bind.rg"
trg_file = "proto/kernel_backend/plan_schedule_bind/plan_schedule_bind.trg"
topo_subdir = "NONE"
intent = "bind schedule"

[sites.cka_binding]
domain = "plan"
aggregate = "schedule"
action = "bind"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "op_fastpath_execute.hpp"
interface_file = "NONE"
rg_file = "proto/kernel_backend/op_fastpath_execute/op_fastpath_execute.rg"
trg_file = "proto/kernel_backend/op_fastpath_execute/op_fastpath_execute.trg"
topo_subdir = "NONE"
intent = "hot Matmul execute"

[sites.cka_binding]
domain = "op"
aggregate = "fastpath"
action = "execute"
[[intra_plane_edges]]
edge_id = "edge_dispatch_to_family"
edge_kind = "PORT"
from_cka = "backend.dispatch.compose"
to_cka = "kernel.family.contract"
intent = "dispatch family"
[[intra_plane_edges]]
edge_id = "edge_dispatch_to_bind"
edge_kind = "PORT"
from_cka = "backend.dispatch.compose"
to_cka = "plan.schedule.bind"
intent = "dispatch bind"
[[intra_plane_edges]]
edge_id = "edge_dispatch_to_fast"
edge_kind = "PORT"
from_cka = "backend.dispatch.compose"
to_cka = "op.fastpath.execute"
intent = "dispatch fastpath"
[[intra_plane_edges]]
edge_id = "edge_fast_to_family"
edge_kind = "PORT"
from_cka = "op.fastpath.execute"
to_cka = "kernel.family.contract"
intent = "fastpath reads VendorKind family map"
[[intra_plane_edges]]
edge_id = "edge_fast_to_blas"
edge_kind = "PORT"
from_cka = "op.fastpath.execute"
to_cka = "kernel.dense.blas"
intent = "fastpath BLAS"
[[intra_plane_edges]]
edge_id = "edge_fast_to_lapack"
edge_kind = "PORT"
from_cka = "op.fastpath.execute"
to_cka = "kernel.dense.lapack"
intent = "fastpath LAPACK"
[[intra_plane_edges]]
edge_id = "edge_lapack_to_family"
edge_kind = "PORT"
from_cka = "kernel.dense.lapack"
to_cka = "kernel.family.contract"
intent = "lapack family"
[[intra_plane_edges]]
edge_id = "edge_fast_to_native"
edge_kind = "PORT"
from_cka = "op.fastpath.execute"
to_cka = "kernel.host.native"
intent = "fastpath native"
[[intra_plane_edges]]
edge_id = "edge_blas_to_family"
edge_kind = "PORT"
from_cka = "kernel.dense.blas"
to_cka = "kernel.family.contract"
intent = "blas family"
[[intra_plane_edges]]
edge_id = "edge_native_to_family"
edge_kind = "PORT"
from_cka = "kernel.host.native"
to_cka = "kernel.family.contract"
intent = "native family"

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
  "Build and test only under Pixi packaging env.",
  "Control layer at plane root; vendors live in [[subplanes]].",
  "No vendor-to-vendor PORT edges or AST includes."
]

[test_projection]
draft_test_rw = true
acceptance_gate = "OPTIONAL"
notes = ["Unit mirrors under test/<plane>/<site>/."]

[draft_fill_notes]
notes = [
  "Matmul unlabeled CPU only; DRAFT state.",
  "vendor_openblas and vendor_host_native own moved Matmul adapter sites."
]

