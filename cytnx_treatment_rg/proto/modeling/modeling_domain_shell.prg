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
role = "DOMAIN_CORE"
impl_file = "array_gemm_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_gemm_operate/array_gemm_operate.rg"
trg_file = "proto/modeling/array_gemm_operate/array_gemm_operate.trg"
topo_subdir = "NONE"
intent = "unlabeled Gemm entry with alpha beta"

[sites.cka_binding]
domain = "array"
aggregate = "gemm"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_det_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_det_operate/array_det_operate.rg"
trg_file = "proto/modeling/array_det_operate/array_det_operate.trg"
topo_subdir = "NONE"
intent = "unlabeled Det via OpenBLAS LAPACKE"

[sites.cka_binding]
domain = "array"
aggregate = "det"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_invm_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_invm_operate/array_invm_operate.rg"
trg_file = "proto/modeling/array_invm_operate/array_invm_operate.trg"
topo_subdir = "NONE"
intent = "unlabeled InvM via OpenBLAS LAPACKE"

[sites.cka_binding]
domain = "array"
aggregate = "invm"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_qr_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_qr_operate/array_qr_operate.rg"
trg_file = "proto/modeling/array_qr_operate/array_qr_operate.trg"
topo_subdir = "NONE"
intent = "QR via OpenBLAS"

[sites.cka_binding]
domain = "array"
aggregate = "qr"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_gesvd_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_gesvd_operate/array_gesvd_operate.rg"
trg_file = "proto/modeling/array_gesvd_operate/array_gesvd_operate.trg"
topo_subdir = "NONE"
intent = "Gesvd via OpenBLAS"

[sites.cka_binding]
domain = "array"
aggregate = "gesvd"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_svd_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_svd_operate/array_svd_operate.rg"
trg_file = "proto/modeling/array_svd_operate/array_svd_operate.trg"
topo_subdir = "NONE"
intent = "Svd via OpenBLAS gesdd"

[sites.cka_binding]
domain = "array"
aggregate = "svd"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_eigh_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_eigh_operate/array_eigh_operate.rg"
trg_file = "proto/modeling/array_eigh_operate/array_eigh_operate.trg"
topo_subdir = "NONE"
intent = "Eigh via OpenBLAS"

[sites.cka_binding]
domain = "array"
aggregate = "eigh"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_eig_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_eig_operate/array_eig_operate.rg"
trg_file = "proto/modeling/array_eig_operate/array_eig_operate.trg"
topo_subdir = "NONE"
intent = "Eig via OpenBLAS"

[sites.cka_binding]
domain = "array"
aggregate = "eig"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_lstsq_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_lstsq_operate/array_lstsq_operate.rg"
trg_file = "proto/modeling/array_lstsq_operate/array_lstsq_operate.trg"
topo_subdir = "NONE"
intent = "Lstsq via OpenBLAS"

[sites.cka_binding]
domain = "array"
aggregate = "lstsq"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_pair_compose.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_pair_compose/array_pair_compose.rg"
trg_file = "proto/modeling/array_pair_compose/array_pair_compose.trg"
topo_subdir = "NONE"
intent = "compose two arrays via Matmul"

[sites.cka_binding]
domain = "array"
aggregate = "pair"
action = "compose"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_sv_truncate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_sv_truncate/array_sv_truncate.rg"
trg_file = "proto/modeling/array_sv_truncate/array_sv_truncate.trg"
topo_subdir = "NONE"
intent = "truncate singular values policy"

[sites.cka_binding]
domain = "array"
aggregate = "sv"
action = "truncate"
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
edge_id = "edge_compose_to_gemm"
edge_kind = "PORT"
from_cka = "modeling.graph.compose"
to_cka = "array.gemm.operate"
intent = "compose wires gemm"
[[intra_plane_edges]]
edge_id = "edge_compose_to_det"
edge_kind = "PORT"
from_cka = "modeling.graph.compose"
to_cka = "array.det.operate"
intent = "compose wires det"
[[intra_plane_edges]]
edge_id = "edge_compose_to_invm"
edge_kind = "PORT"
from_cka = "modeling.graph.compose"
to_cka = "array.invm.operate"
intent = "compose wires invm"
[[intra_plane_edges]]
edge_id = "edge_compose_to_pair"
edge_kind = "PORT"
from_cka = "modeling.graph.compose"
to_cka = "array.pair.compose"
intent = "compose wires pair compose"
[[intra_plane_edges]]
edge_id = "edge_compose_to_sv_trunc"
edge_kind = "PORT"
from_cka = "modeling.graph.compose"
to_cka = "array.sv.truncate"
intent = "compose wires sv truncate"
[[intra_plane_edges]]
edge_id = "edge_matmul_to_dtype"
edge_kind = "PORT"
from_cka = "array.matrix.multiply"
to_cka = "dtype.promote.resolve"
[[intra_plane_edges]]
edge_id = "edge_gemm_to_dtype"
edge_kind = "PORT"
from_cka = "array.gemm.operate"
to_cka = "dtype.promote.resolve"
intent = "gemm uses dtype promote"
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
[[intra_plane_edges]]
edge_id = "edge_gemm_to_planner_port"
edge_kind = "PORT"
from_cka = "array.gemm.operate"
to_cka = "planner.submit.contract"
intent = "gemm cold submit"
[[intra_plane_edges]]
edge_id = "edge_gemm_to_launch_port"
edge_kind = "PORT"
from_cka = "array.gemm.operate"
to_cka = "backend.launch.contract"
intent = "gemm hot launch"
[[intra_plane_edges]]
edge_id = "edge_det_to_dtype"
edge_kind = "PORT"
from_cka = "array.det.operate"
to_cka = "dtype.promote.resolve"
intent = "det dtype"
[[intra_plane_edges]]
edge_id = "edge_det_to_planner_port"
edge_kind = "PORT"
from_cka = "array.det.operate"
to_cka = "planner.submit.contract"
intent = "det cold submit"
[[intra_plane_edges]]
edge_id = "edge_det_to_launch_port"
edge_kind = "PORT"
from_cka = "array.det.operate"
to_cka = "backend.launch.contract"
intent = "det hot launch"
[[intra_plane_edges]]
edge_id = "edge_invm_to_dtype"
edge_kind = "PORT"
from_cka = "array.invm.operate"
to_cka = "dtype.promote.resolve"
intent = "invm dtype"
[[intra_plane_edges]]
edge_id = "edge_invm_to_planner_port"
edge_kind = "PORT"
from_cka = "array.invm.operate"
to_cka = "planner.submit.contract"
intent = "invm cold submit"
[[intra_plane_edges]]
edge_id = "edge_invm_to_launch_port"
edge_kind = "PORT"
from_cka = "array.invm.operate"
to_cka = "backend.launch.contract"
intent = "invm hot launch"
[[intra_plane_edges]]
edge_id = "edge_compose_to_qr"
edge_kind = "PORT"
from_cka = "modeling.graph.compose"
to_cka = "array.qr.operate"
intent = "compose wires qr"
[[intra_plane_edges]]
edge_id = "edge_qr_to_dtype"
edge_kind = "PORT"
from_cka = "array.qr.operate"
to_cka = "dtype.promote.resolve"
intent = "qr dtype"
[[intra_plane_edges]]
edge_id = "edge_qr_to_planner_port"
edge_kind = "PORT"
from_cka = "array.qr.operate"
to_cka = "planner.submit.contract"
intent = "qr planner_port"
[[intra_plane_edges]]
edge_id = "edge_qr_to_launch_port"
edge_kind = "PORT"
from_cka = "array.qr.operate"
to_cka = "backend.launch.contract"
intent = "qr launch_port"
[[intra_plane_edges]]
edge_id = "edge_compose_to_gesvd"
edge_kind = "PORT"
from_cka = "modeling.graph.compose"
to_cka = "array.gesvd.operate"
intent = "compose wires gesvd"
[[intra_plane_edges]]
edge_id = "edge_gesvd_to_dtype"
edge_kind = "PORT"
from_cka = "array.gesvd.operate"
to_cka = "dtype.promote.resolve"
intent = "gesvd dtype"
[[intra_plane_edges]]
edge_id = "edge_gesvd_to_planner_port"
edge_kind = "PORT"
from_cka = "array.gesvd.operate"
to_cka = "planner.submit.contract"
intent = "gesvd planner_port"
[[intra_plane_edges]]
edge_id = "edge_gesvd_to_launch_port"
edge_kind = "PORT"
from_cka = "array.gesvd.operate"
to_cka = "backend.launch.contract"
intent = "gesvd launch_port"
[[intra_plane_edges]]
edge_id = "edge_compose_to_svd"
edge_kind = "PORT"
from_cka = "modeling.graph.compose"
to_cka = "array.svd.operate"
intent = "compose wires svd"
[[intra_plane_edges]]
edge_id = "edge_svd_to_dtype"
edge_kind = "PORT"
from_cka = "array.svd.operate"
to_cka = "dtype.promote.resolve"
intent = "svd dtype"
[[intra_plane_edges]]
edge_id = "edge_svd_to_planner_port"
edge_kind = "PORT"
from_cka = "array.svd.operate"
to_cka = "planner.submit.contract"
intent = "svd planner_port"
[[intra_plane_edges]]
edge_id = "edge_svd_to_launch_port"
edge_kind = "PORT"
from_cka = "array.svd.operate"
to_cka = "backend.launch.contract"
intent = "svd launch_port"
[[intra_plane_edges]]
edge_id = "edge_compose_to_eigh"
edge_kind = "PORT"
from_cka = "modeling.graph.compose"
to_cka = "array.eigh.operate"
intent = "compose wires eigh"
[[intra_plane_edges]]
edge_id = "edge_eigh_to_dtype"
edge_kind = "PORT"
from_cka = "array.eigh.operate"
to_cka = "dtype.promote.resolve"
intent = "eigh dtype"
[[intra_plane_edges]]
edge_id = "edge_eigh_to_planner_port"
edge_kind = "PORT"
from_cka = "array.eigh.operate"
to_cka = "planner.submit.contract"
intent = "eigh planner_port"
[[intra_plane_edges]]
edge_id = "edge_eigh_to_launch_port"
edge_kind = "PORT"
from_cka = "array.eigh.operate"
to_cka = "backend.launch.contract"
intent = "eigh launch_port"
[[intra_plane_edges]]
edge_id = "edge_compose_to_eig"
edge_kind = "PORT"
from_cka = "modeling.graph.compose"
to_cka = "array.eig.operate"
intent = "compose wires eig"
[[intra_plane_edges]]
edge_id = "edge_eig_to_dtype"
edge_kind = "PORT"
from_cka = "array.eig.operate"
to_cka = "dtype.promote.resolve"
intent = "eig dtype"
[[intra_plane_edges]]
edge_id = "edge_eig_to_planner_port"
edge_kind = "PORT"
from_cka = "array.eig.operate"
to_cka = "planner.submit.contract"
intent = "eig planner_port"
[[intra_plane_edges]]
edge_id = "edge_eig_to_launch_port"
edge_kind = "PORT"
from_cka = "array.eig.operate"
to_cka = "backend.launch.contract"
intent = "eig launch_port"
[[intra_plane_edges]]
edge_id = "edge_compose_to_lstsq"
edge_kind = "PORT"
from_cka = "modeling.graph.compose"
to_cka = "array.lstsq.operate"
intent = "compose wires lstsq"
[[intra_plane_edges]]
edge_id = "edge_lstsq_to_dtype"
edge_kind = "PORT"
from_cka = "array.lstsq.operate"
to_cka = "dtype.promote.resolve"
intent = "lstsq dtype"
[[intra_plane_edges]]
edge_id = "edge_lstsq_to_planner_port"
edge_kind = "PORT"
from_cka = "array.lstsq.operate"
to_cka = "planner.submit.contract"
intent = "lstsq planner_port"
[[intra_plane_edges]]
edge_id = "edge_lstsq_to_launch_port"
edge_kind = "PORT"
from_cka = "array.lstsq.operate"
to_cka = "backend.launch.contract"
intent = "lstsq launch_port"
[[intra_plane_edges]]
edge_id = "edge_svd_to_sv_trunc"
edge_kind = "PORT"
from_cka = "array.svd.operate"
to_cka = "array.sv.truncate"
intent = "svd truncate uses sv_truncate"
[[intra_plane_edges]]
edge_id = "edge_pair_to_matmul"
edge_kind = "PORT"
from_cka = "array.pair.compose"
to_cka = "array.matrix.multiply"
intent = "pair compose uses matmul"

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

