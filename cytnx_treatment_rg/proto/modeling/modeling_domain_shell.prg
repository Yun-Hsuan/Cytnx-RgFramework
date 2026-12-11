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
[[sites]]
role = "DOMAIN_CORE"
impl_file = "symmetry_rule_validate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/symmetry_rule_validate/symmetry_rule_validate.rg"
trg_file = "proto/modeling/symmetry_rule_validate/symmetry_rule_validate.trg"
topo_subdir = "NONE"
intent = "symmetry mix and fermion detect"

[sites.cka_binding]
domain = "symmetry"
aggregate = "rule"
action = "validate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "bond_space_validate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/bond_space_validate/bond_space_validate.rg"
trg_file = "proto/modeling/bond_space_validate/bond_space_validate.trg"
topo_subdir = "NONE"
intent = "bond dim and qnum presence"

[sites.cka_binding]
domain = "bond"
aggregate = "space"
action = "validate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "unitensor_identity_state.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/unitensor_identity_state/unitensor_identity_state.rg"
trg_file = "proto/modeling/unitensor_identity_state/unitensor_identity_state.trg"
topo_subdir = "NONE"
intent = "Init UtKind select and validate"

[sites.cka_binding]
domain = "unitensor"
aggregate = "identity"
action = "state"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "physics_operator_build.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/physics_operator_build/physics_operator_build.rg"
trg_file = "proto/modeling/physics_operator_build/physics_operator_build.trg"
topo_subdir = "NONE"
intent = "Pauli generator meta fixtures"

[sites.cka_binding]
domain = "physics"
aggregate = "operator"
action = "build"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "unitensor_dense_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/unitensor_dense_operate/unitensor_dense_operate.rg"
trg_file = "proto/modeling/unitensor_dense_operate/unitensor_dense_operate.trg"
topo_subdir = "NONE"
intent = "thin dense UniTensor geometry via control plane"

[sites.cka_binding]
domain = "unitensor"
aggregate = "dense"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "unitensor_pair_contract.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/unitensor_pair_contract/unitensor_pair_contract.rg"
trg_file = "proto/modeling/unitensor_pair_contract/unitensor_pair_contract.trg"
topo_subdir = "NONE"
intent = "dense pairwise UniTensor label contract via control plane"

[sites.cka_binding]
domain = "unitensor"
aggregate = "pair"
action = "contract"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "unitensor_block_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/unitensor_block_operate/unitensor_block_operate.rg"
trg_file = "proto/modeling/unitensor_block_operate/unitensor_block_operate.trg"
topo_subdir = "NONE"
intent = "diag U1 Block shell and F2 full-leg oracle"

[sites.cka_binding]
domain = "unitensor"
aggregate = "block"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "unitensor_fermion_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/unitensor_fermion_operate/unitensor_fermion_operate.rg"
trg_file = "proto/modeling/unitensor_fermion_operate/unitensor_fermion_operate.trg"
topo_subdir = "NONE"
intent = "FermionParity vector shell and F1 contract oracle"

[sites.cka_binding]
domain = "unitensor"
aggregate = "fermion"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "unitensor_block_decompose.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/unitensor_block_decompose/unitensor_block_decompose.rg"
trg_file = "proto/modeling/unitensor_block_decompose/unitensor_block_decompose.trg"
topo_subdir = "NONE"
intent = "Dense f64 UT SVD/Eigh thin wrap over array sites"

[sites.cka_binding]
domain = "unitensor"
aggregate = "block"
action = "decompose"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_diag_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_diag_operate/array_diag_operate.rg"
trg_file = "proto/modeling/array_diag_operate/array_diag_operate.trg"
topo_subdir = "NONE"
intent = "Band2 diag normalize and reciprocal"

[sites.cka_binding]
domain = "array"
aggregate = "diag"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "linop_matvec_apply.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/linop_matvec_apply/linop_matvec_apply.rg"
trg_file = "proto/modeling/linop_matvec_apply/linop_matvec_apply.trg"
topo_subdir = "NONE"
intent = "Dense f64 matvec y=A@x via gemm/matmul n=1"

[sites.cka_binding]
domain = "linop"
aggregate = "matvec"
action = "apply"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_fill_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_fill_operate/array_fill_operate.rg"
trg_file = "proto/modeling/array_fill_operate/array_fill_operate.trg"
topo_subdir = "NONE"
intent = "Band1 eye ones normal fill"

[sites.cka_binding]
domain = "array"
aggregate = "fill"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_kron_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_kron_operate/array_kron_operate.rg"
trg_file = "proto/modeling/array_kron_operate/array_kron_operate.trg"
topo_subdir = "NONE"
intent = "Band2 dense Kronecker via OpRequestSpec"

[sites.cka_binding]
domain = "array"
aggregate = "kron"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_exph_operate.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_exph_operate/array_exph_operate.rg"
trg_file = "proto/modeling/array_exph_operate/array_exph_operate.trg"
topo_subdir = "NONE"
intent = "Band2 Hermitian ExpH via Band2 eigh PORT"

[sites.cka_binding]
domain = "array"
aggregate = "exph"
action = "operate"
[[sites]]
role = "DOMAIN_CORE"
impl_file = "unitensor_krylov_solve.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/unitensor_krylov_solve/unitensor_krylov_solve.rg"
trg_file = "proto/modeling/unitensor_krylov_solve/unitensor_krylov_solve.trg"
topo_subdir = "NONE"
intent = "Band3 Lanczos_Gnd f64 via POD Hop matvec"

[sites.cka_binding]
domain = "unitensor"
aggregate = "krylov"
action = "solve"

[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_algo_arrange.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_algo_arrange/array_algo_arrange.rg"
trg_file = "proto/modeling/array_algo_arrange/array_algo_arrange.trg"
topo_subdir = "NONE"
intent = "Host Sort Concatenate Vstack Hstack Vsplit Hsplit"

[sites.cka_binding]
domain = "array"
aggregate = "algo"
action = "arrange"

[[sites]]
role = "DOMAIN_CORE"
impl_file = "array_stat_histogram.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/array_stat_histogram/array_stat_histogram.rg"
trg_file = "proto/modeling/array_stat_histogram/array_stat_histogram.trg"
topo_subdir = "NONE"
intent = "1d Histogram counts and edges"

[sites.cka_binding]
domain = "array"
aggregate = "stat"
action = "histogram"

[[sites]]
role = "DOMAIN_CORE"
impl_file = "network_ncon_execute.hpp"
interface_file = "NONE"
rg_file = "proto/modeling/network_ncon_execute/network_ncon_execute.rg"
trg_file = "proto/modeling/network_ncon_execute/network_ncon_execute.trg"
topo_subdir = "NONE"
intent = "ncon positive-label contraction via pair contract"

[sites.cka_binding]
domain = "network"
aggregate = "ncon"
action = "execute"

[[intra_plane_edges]]
edge_id = "edge_ncon_to_contract"
edge_kind = "PORT"
from_cka = "network.ncon.execute"
to_cka = "unitensor.pair.contract"
intent = "ncon pairwise step calls contract_pair_owned"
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
[[intra_plane_edges]]
edge_id = "edge_identity_to_symmetry"
edge_kind = "PORT"
from_cka = "unitensor.identity.state"
to_cka = "symmetry.rule.validate"
intent = "Init uses symmetry validate"
[[intra_plane_edges]]
edge_id = "edge_identity_to_bond"
edge_kind = "PORT"
from_cka = "unitensor.identity.state"
to_cka = "bond.space.validate"
intent = "Init uses bond validate"
[[intra_plane_edges]]
edge_id = "edge_physics_to_identity"
edge_kind = "PORT"
from_cka = "physics.operator.build"
to_cka = "unitensor.identity.state"
intent = "Pauli build uses Init validate"
[[intra_plane_edges]]
edge_id = "edge_physics_to_bond"
edge_kind = "PORT"
from_cka = "physics.operator.build"
to_cka = "bond.space.validate"
intent = "QN spin factories check bond dim"
[[intra_plane_edges]]
edge_id = "edge_physics_to_symmetry"
edge_kind = "PORT"
from_cka = "physics.operator.build"
to_cka = "symmetry.rule.validate"
intent = "QN spin factories reject mixed symmetry"
[[intra_plane_edges]]
edge_id = "edge_dense_ut_to_identity"
edge_kind = "PORT"
from_cka = "unitensor.dense.operate"
to_cka = "unitensor.identity.state"
intent = "dense operate may use Init validate"
[[intra_plane_edges]]
edge_id = "edge_block_ut_to_identity"
edge_kind = "PORT"
from_cka = "unitensor.block.operate"
to_cka = "unitensor.identity.state"
intent = "block operate uses Init kind validate"
[[intra_plane_edges]]
edge_id = "edge_fermion_ut_to_identity"
edge_kind = "PORT"
from_cka = "unitensor.fermion.operate"
to_cka = "unitensor.identity.state"
intent = "fermion operate uses Init kind validate"
[[intra_plane_edges]]
edge_id = "edge_ut_decomp_to_svd"
edge_kind = "PORT"
from_cka = "unitensor.block.decompose"
to_cka = "array.svd.operate"
intent = "UT SVD wraps array_svd_operate"
[[intra_plane_edges]]
edge_id = "edge_ut_decomp_to_eigh"
edge_kind = "PORT"
from_cka = "unitensor.block.decompose"
to_cka = "array.eigh.operate"
intent = "UT Eigh wraps array_eigh_operate"
[[intra_plane_edges]]
edge_id = "edge_ut_decomp_to_sv_trunc"
edge_kind = "PORT"
from_cka = "unitensor.block.decompose"
to_cka = "array.sv.truncate"
intent = "Band3 Svd_truncate compose uses Band1 keep-chi"
[[intra_plane_edges]]
edge_id = "edge_linop_to_gemm"
edge_kind = "PORT"
from_cka = "linop.matvec.apply"
to_cka = "array.gemm.operate"
intent = "matvec default path gemm B cols==1"
[[intra_plane_edges]]
edge_id = "edge_linop_to_matmul"
edge_kind = "PORT"
from_cka = "linop.matvec.apply"
to_cka = "array.matrix.multiply"
intent = "matvec default path matmul B cols==1"
[[intra_plane_edges]]
edge_id = "edge_krylov_to_linop"
edge_kind = "PORT"
from_cka = "unitensor.krylov.solve"
to_cka = "linop.matvec.apply"
intent = "Lanczos_Gnd iterates Hop matvec"
[[intra_plane_edges]]
edge_id = "edge_exph_to_eigh"
edge_kind = "PORT"
from_cka = "array.exph.operate"
to_cka = "array.eigh.operate"
intent = "ExpH reconstruction via Band2 eigh"
[[intra_plane_edges]]
edge_id = "edge_diagut_to_diag"
edge_kind = "PORT"
from_cka = "unitensor.dense.operate"
to_cka = "array.diag.operate"
intent = "UT wrap of normalize_diag and diag_inv"
[[intra_plane_edges]]
edge_id = "edge_contract_to_todense"
edge_kind = "PORT"
from_cka = "unitensor.pair.contract"
to_cka = "unitensor.dense.operate"
intent = "Expand is_diag via to_dense_from_diag_owned"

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

