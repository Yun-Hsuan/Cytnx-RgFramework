[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "DOMAIN"
law_rank = 10
plane_id = "@P_presentation"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "presentation.surface.admit"

[identity.cka_binding]
domain = "facade"
aggregate = "public_surface"
action = "region"

[layout]
proto_dir = "proto/presentation/facade_public_surface"
impl_dir = "impl/presentation/facade_public_surface"
test_dir = "test/presentation/facade_public_surface"

[[subplanes]]

[[sites]]
role = "ADAPTER"
impl_file = "facade_bond_space.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_bond_space/facade_bond_space.rg"
trg_file = "proto/presentation/facade_public_surface/facade_bond_space/facade_bond_space.trg"
topo_subdir = "NONE"
intent = "Public Bond Symmetry Accessor and Scalar"

[sites.cka_binding]
domain = "facade"
aggregate = "bond"
action = "space"

[[sites]]
role = "ADAPTER"
impl_file = "facade_unitensor_shell.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.rg"
trg_file = "proto/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.trg"
topo_subdir = "NONE"
intent = "UniTensor public shell over RankNLayout"

[sites.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "shell"

[[sites]]
role = "ADAPTER"
impl_file = "facade_unitensor_layout.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.rg"
trg_file = "proto/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.trg"
topo_subdir = "NONE"
intent = "UniTensor geometry over RankNLayout"

[sites.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "layout"

[[sites]]
role = "ADAPTER"
impl_file = "facade_linalg_matmul.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_linalg_matmul/facade_linalg_matmul.rg"
trg_file = "proto/presentation/facade_public_surface/facade_linalg_matmul/facade_linalg_matmul.trg"
topo_subdir = "NONE"
intent = "public linalg matmul on UniTensor"

[sites.cka_binding]
domain = "facade"
aggregate = "linalg"
action = "matmul"

[[sites]]
role = "ADAPTER"
impl_file = "facade_unitensor_access.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.rg"
trg_file = "proto/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.trg"
topo_subdir = "NONE"
intent = "UniTensor element access"

[sites.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "access"

[[sites]]
role = "ADAPTER"
impl_file = "facade_unitensor_arith.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_unitensor_arith/facade_unitensor_arith.rg"
trg_file = "proto/presentation/facade_public_surface/facade_unitensor_arith/facade_unitensor_arith.trg"
topo_subdir = "NONE"
intent = "UniTensor elementwise arithmetic and append"

[sites.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "arith"

[[sites]]
role = "ADAPTER"
impl_file = "facade_unitensor_convert.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_unitensor_convert/facade_unitensor_convert.rg"
trg_file = "proto/presentation/facade_public_surface/facade_unitensor_convert/facade_unitensor_convert.trg"
topo_subdir = "NONE"
intent = "UniTensor dtype device and complex parts"

[sites.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "convert"

[[intra_plane_edges]]
edge_id = "edge_layout_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.unitensor.layout"
to_cka = "facade.unitensor.shell"
intent = "geometry reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_matmul_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.linalg.matmul"
to_cka = "facade.unitensor.shell"
intent = "matmul reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_access_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.unitensor.access"
to_cka = "facade.unitensor.shell"
intent = "element access reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_arith_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.unitensor.arith"
to_cka = "facade.unitensor.shell"
intent = "arithmetic reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_convert_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.unitensor.convert"
to_cka = "facade.unitensor.shell"
intent = "conversion reads the UniTensor shell"

[[sites]]
role = "ADAPTER"
impl_file = "facade_linalg_ops.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.rg"
trg_file = "proto/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.trg"
topo_subdir = "NONE"
intent = "Free linalg doors on UniTensor"

[sites.cka_binding]
domain = "facade"
aggregate = "linalg"
action = "ops"

[[sites]]
role = "ADAPTER"
impl_file = "facade_unitensor_wrap.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.rg"
trg_file = "proto/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.trg"
topo_subdir = "NONE"
intent = "Member linalg wrappers"

[sites.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "wrap"

[[sites]]
role = "ADAPTER"
impl_file = "facade_array_factory.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_array_factory/facade_array_factory.rg"
trg_file = "proto/presentation/facade_public_surface/facade_array_factory/facade_array_factory.trg"
topo_subdir = "NONE"
intent = "Generator array factories"

[sites.cka_binding]
domain = "facade"
aggregate = "array"
action = "factory"

[[sites]]
role = "ADAPTER"
impl_file = "facade_algo_arrange.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_algo_arrange/facade_algo_arrange.rg"
trg_file = "proto/presentation/facade_public_surface/facade_algo_arrange/facade_algo_arrange.trg"
topo_subdir = "NONE"
intent = "Algo arrange doors"

[sites.cka_binding]
domain = "facade"
aggregate = "algo"
action = "arrange"

[[sites]]
role = "ADAPTER"
impl_file = "facade_random_fill.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_random_fill/facade_random_fill.rg"
trg_file = "proto/presentation/facade_public_surface/facade_random_fill/facade_random_fill.trg"
topo_subdir = "NONE"
intent = "Random fill doors"

[sites.cka_binding]
domain = "facade"
aggregate = "random"
action = "fill"

[[sites]]
role = "ADAPTER"
impl_file = "facade_physics_array.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_physics_array/facade_physics_array.rg"
trg_file = "proto/presentation/facade_public_surface/facade_physics_array/facade_physics_array.trg"
topo_subdir = "NONE"
intent = "Physics array returns"

[sites.cka_binding]
domain = "facade"
aggregate = "physics"
action = "array"

[[sites]]
role = "ADAPTER"
impl_file = "facade_linop_apply.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_linop_apply/facade_linop_apply.rg"
trg_file = "proto/presentation/facade_public_surface/facade_linop_apply/facade_linop_apply.trg"
topo_subdir = "NONE"
intent = "LinOp array callbacks"

[sites.cka_binding]
domain = "facade"
aggregate = "linop"
action = "apply"

[[sites]]
role = "ADAPTER"
impl_file = "facade_unitensor_label.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_unitensor_label/facade_unitensor_label.rg"
trg_file = "proto/presentation/facade_public_surface/facade_unitensor_label/facade_unitensor_label.trg"
topo_subdir = "NONE"
intent = "Labeled UniTensor construction"

[sites.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "label"

[[sites]]
role = "ADAPTER"
impl_file = "facade_unitensor_store.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_unitensor_store/facade_unitensor_store.rg"
trg_file = "proto/presentation/facade_public_surface/facade_unitensor_store/facade_unitensor_store.trg"
topo_subdir = "NONE"
intent = "IO and GPU pointer gaps"

[sites.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "store"

[[intra_plane_edges]]
edge_id = "edge_ops_to_arith"
edge_kind = "PORT"
from_cka = "facade.linalg.ops"
to_cka = "facade.unitensor.arith"
intent = "Free linalg surface includes the published arithmetic doors"

[[intra_plane_edges]]
edge_id = "edge_ops_to_matmul"
edge_kind = "PORT"
from_cka = "facade.linalg.ops"
to_cka = "facade.linalg.matmul"
intent = "Free linalg doors call the published matmul door"

[[intra_plane_edges]]
edge_id = "edge_ops_to_linop"
edge_kind = "PORT"
from_cka = "facade.linalg.ops"
to_cka = "facade.linop.apply"
intent = "Krylov doors call LinOp matvec"

[[intra_plane_edges]]
edge_id = "edge_wrap_to_ops"
edge_kind = "PORT"
from_cka = "facade.unitensor.wrap"
to_cka = "facade.linalg.ops"
intent = "Member wrappers call free linalg doors"

[[intra_plane_edges]]
edge_id = "edge_ops_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.linalg.ops"
to_cka = "facade.unitensor.shell"
intent = "Free linalg doors on UniTensor reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_wrap_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.unitensor.wrap"
to_cka = "facade.unitensor.shell"
intent = "Member linalg wrappers reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_factory_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.array.factory"
to_cka = "facade.unitensor.shell"
intent = "Generator array factories reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_arrange_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.algo.arrange"
to_cka = "facade.unitensor.shell"
intent = "Algo arrange doors reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_random_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.random.fill"
to_cka = "facade.unitensor.shell"
intent = "Random fill doors reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_physics_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.physics.array"
to_cka = "facade.unitensor.shell"
intent = "Physics array returns reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_linop_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.linop.apply"
to_cka = "facade.unitensor.shell"
intent = "LinOp array callbacks reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_label_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.unitensor.label"
to_cka = "facade.unitensor.shell"
intent = "Labeled UniTensor construction reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_store_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.unitensor.store"
to_cka = "facade.unitensor.shell"
intent = "IO and GPU pointer gaps reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_bond_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.bond.space"
to_cka = "facade.unitensor.shell"
intent = "Bond types land beside the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_shell_to_bond"
edge_kind = "PORT"
from_cka = "facade.unitensor.shell"
to_cka = "facade.bond.space"
intent = "UniTensor shell reads public Bond types"

[[intra_plane_edges]]
edge_id = "edge_label_to_bond"
edge_kind = "PORT"
from_cka = "facade.unitensor.label"
to_cka = "facade.bond.space"
intent = "Label methods read public Bond types"

[[intra_plane_edges]]
edge_id = "edge_layout_to_bond"
edge_kind = "PORT"
from_cka = "facade.unitensor.layout"
to_cka = "facade.bond.space"
intent = "Geometry methods read public Bond types"

[[sites]]
role = "ADAPTER"
impl_file = "facade_unitensor_block.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_unitensor_block/facade_unitensor_block.rg"
trg_file = "proto/presentation/facade_public_surface/facade_unitensor_block/facade_unitensor_block.trg"
topo_subdir = "NONE"
intent = "Block copy shared view put and symmetry index queries"

[sites.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "block"

[[sites]]
role = "ADAPTER"
impl_file = "facade_unitensor_contract.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_unitensor_contract/facade_unitensor_contract.rg"
trg_file = "proto/presentation/facade_public_surface/facade_unitensor_contract/facade_unitensor_contract.trg"
topo_subdir = "NONE"
intent = "Member contract through the presentation modeling connector"

[sites.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "contract"

[[sites]]
role = "ADAPTER"
impl_file = "facade_unitensor_fermion.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_unitensor_fermion/facade_unitensor_fermion.rg"
trg_file = "proto/presentation/facade_public_surface/facade_unitensor_fermion/facade_unitensor_fermion.trg"
topo_subdir = "NONE"
intent = "Fermion twist apply and signflip"

[sites.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "fermion"

[[sites]]
role = "ADAPTER"
impl_file = "facade_unitensor_factory.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_unitensor_factory/facade_unitensor_factory.rg"
trg_file = "proto/presentation/facade_public_surface/facade_unitensor_factory/facade_unitensor_factory.trg"
topo_subdir = "NONE"
intent = "Static UniTensor factories"

[sites.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "factory"

[[intra_plane_edges]]
edge_id = "edge_block_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.unitensor.block"
to_cka = "facade.unitensor.shell"
intent = "Block access reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_block_to_bond"
edge_kind = "PORT"
from_cka = "facade.unitensor.block"
to_cka = "facade.bond.space"
intent = "Block access reads public Bond types"

[[intra_plane_edges]]
edge_id = "edge_contract_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.unitensor.contract"
to_cka = "facade.unitensor.shell"
intent = "Member contract reads the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_fermion_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.unitensor.fermion"
to_cka = "facade.unitensor.shell"
intent = "Fermion methods read the UniTensor shell"

[[intra_plane_edges]]
edge_id = "edge_ufactory_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.unitensor.factory"
to_cka = "facade.unitensor.shell"
intent = "Static factories construct UniTensor"

[[intra_plane_edges]]
edge_id = "edge_access_to_bond"
edge_kind = "PORT"
from_cka = "facade.unitensor.access"
to_cka = "facade.bond.space"
intent = "Labeled access reads public Accessor types"

[[intra_plane_edges]]
edge_id = "edge_arith_to_bond"
edge_kind = "PORT"
from_cka = "facade.unitensor.arith"
to_cka = "facade.bond.space"
intent = "Scalar arithmetic reads public Scalar"

[[intra_plane_edges]]
edge_id = "edge_wrap_to_bond"
edge_kind = "PORT"
from_cka = "facade.unitensor.wrap"
to_cka = "facade.bond.space"
intent = "Member algebra reads public Scalar"

[[sites]]
role = "ADAPTER"
impl_file = "facade_storage_bytes.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_storage_bytes/facade_storage_bytes.rg"
trg_file = "proto/presentation/facade_public_surface/facade_storage_bytes/facade_storage_bytes.trg"
topo_subdir = "NONE"
intent = "Public Storage byte surface"

[sites.cka_binding]
domain = "facade"
aggregate = "storage"
action = "bytes"

[[intra_plane_edges]]
edge_id = "edge_storage_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.storage.bytes"
to_cka = "facade.unitensor.shell"
intent = "Storage reads UniTensor public buffer methods"

[[intra_plane_edges]]
edge_id = "edge_storage_to_bond"
edge_kind = "PORT"
from_cka = "facade.storage.bytes"
to_cka = "facade.bond.space"
intent = "Storage reads public Scalar and error"

[[sites]]
role = "ADAPTER"
impl_file = "facade_network_launch.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_network_launch/facade_network_launch.rg"
trg_file = "proto/presentation/facade_public_surface/facade_network_launch/facade_network_launch.trg"
topo_subdir = "NONE"
intent = "Public Network labeled contraction"

[sites.cka_binding]
domain = "facade"
aggregate = "network"
action = "launch"

[[sites]]
role = "ADAPTER"
impl_file = "facade_ncon_launch.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_ncon_launch/facade_ncon_launch.rg"
trg_file = "proto/presentation/facade_public_surface/facade_ncon_launch/facade_ncon_launch.trg"
topo_subdir = "NONE"
intent = "Public ncon door over Network"

[sites.cka_binding]
domain = "facade"
aggregate = "ncon"
action = "launch"

[[intra_plane_edges]]
edge_id = "edge_network_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.network.launch"
to_cka = "facade.unitensor.shell"
intent = "Network reads UniTensor public methods"

[[intra_plane_edges]]
edge_id = "edge_network_to_bond"
edge_kind = "PORT"
from_cka = "facade.network.launch"
to_cka = "facade.bond.space"
intent = "Network reads public error"

[[intra_plane_edges]]
edge_id = "edge_ncon_to_network"
edge_kind = "PORT"
from_cka = "facade.ncon.launch"
to_cka = "facade.network.launch"
intent = "ncon constructs a Network and calls Launch"

[[intra_plane_edges]]
edge_id = "edge_ncon_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.ncon.launch"
to_cka = "facade.unitensor.shell"
intent = "ncon reads UniTensor public methods"

[[intra_plane_edges]]
edge_id = "edge_ncon_to_bond"
edge_kind = "PORT"
from_cka = "facade.ncon.launch"
to_cka = "facade.bond.space"
intent = "ncon throws public error"

[[sites]]
role = "ADAPTER"
impl_file = "facade_gncon_launch.hpp"
interface_file = "NONE"
rg_file = "proto/presentation/facade_public_surface/facade_gncon_launch/facade_gncon_launch.rg"
trg_file = "proto/presentation/facade_public_surface/facade_gncon_launch/facade_gncon_launch.trg"
topo_subdir = "NONE"
intent = "Public Gncon pairwise contraction"

[sites.cka_binding]
domain = "facade"
aggregate = "gncon"
action = "launch"

[[intra_plane_edges]]
edge_id = "edge_gncon_to_unitensor"
edge_kind = "PORT"
from_cka = "facade.gncon.launch"
to_cka = "facade.unitensor.shell"
intent = "Gncon reads UniTensor public methods"

[[intra_plane_edges]]
edge_id = "edge_gncon_to_bond"
edge_kind = "PORT"
from_cka = "facade.gncon.launch"
to_cka = "facade.bond.space"
intent = "Gncon throws public error"

[[intra_plane_edges]]
edge_id = "edge_ufactory_to_bond"
edge_kind = "PORT"
from_cka = "facade.unitensor.factory"
to_cka = "facade.bond.space"
intent = "Static factories read public Bond types"

[[intra_plane_edges]]
edge_id = "edge_ufactory_to_access"
edge_kind = "PORT"
from_cka = "facade.unitensor.factory"
to_cka = "facade.unitensor.access"
intent = "Static factories read published element access."

[[intra_plane_edges]]
edge_id = "edge_factory_to_access"
edge_kind = "PORT"
from_cka = "facade.array.factory"
to_cka = "facade.unitensor.access"
intent = "Generator factories read published element access."

[[intra_plane_edges]]
edge_id = "edge_ops_to_access"
edge_kind = "PORT"
from_cka = "facade.linalg.ops"
to_cka = "facade.unitensor.access"
intent = "Free linalg doors read published element access."

[[intra_plane_edges]]
edge_id = "edge_wrap_to_access"
edge_kind = "PORT"
from_cka = "facade.unitensor.wrap"
to_cka = "facade.unitensor.access"
intent = "Member wrappers read published element access."

[[intra_plane_edges]]
edge_id = "edge_wrap_to_convert"
edge_kind = "PORT"
from_cka = "facade.unitensor.wrap"
to_cka = "facade.unitensor.convert"
intent = "Member wrappers read published conversion doors."

[[intra_plane_edges]]
edge_id = "edge_wrap_to_layout"
edge_kind = "PORT"
from_cka = "facade.unitensor.wrap"
to_cka = "facade.unitensor.layout"
intent = "Member wrappers read published geometry doors."

[[intra_plane_edges]]
edge_id = "edge_arith_to_layout"
edge_kind = "PORT"
from_cka = "facade.unitensor.arith"
to_cka = "facade.unitensor.layout"
intent = "Arithmetic reads published geometry doors."

[[intra_plane_edges]]
edge_id = "edge_convert_to_layout"
edge_kind = "PORT"
from_cka = "facade.unitensor.convert"
to_cka = "facade.unitensor.layout"
intent = "Conversion reads published geometry doors."

[[intra_plane_edges]]
edge_id = "edge_fermion_to_layout"
edge_kind = "PORT"
from_cka = "facade.unitensor.fermion"
to_cka = "facade.unitensor.layout"
intent = "Fermion methods read published geometry doors."
