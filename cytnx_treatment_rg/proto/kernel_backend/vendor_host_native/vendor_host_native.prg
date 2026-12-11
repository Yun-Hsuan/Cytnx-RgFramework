[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "DOMAIN"
law_rank = 10
plane_id = "@P_kernel_backend"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "kernel.backend.dispatch"

[identity.cka_binding]
domain = "vendor"
aggregate = "host_native"
action = "region"

[layout]
proto_dir = "proto/kernel_backend/vendor_host_native"
impl_dir = "impl/kernel_backend/vendor_host_native"
test_dir = "test/kernel_backend/vendor_host_native"

[[subplanes]]

[[sites]]
role = "ADAPTER"
impl_file = "kernel_host_native.hpp"
interface_file = "NONE"
rg_file = "proto/kernel_backend/vendor_host_native/kernel_host_native/kernel_host_native.rg"
trg_file = "proto/kernel_backend/vendor_host_native/kernel_host_native/kernel_host_native.trg"
topo_subdir = "NONE"
intent = "Host-native integer Matmul adapter"

[sites.cka_binding]
domain = "kernel"
aggregate = "host"
action = "native"

[[intra_plane_edges]]
edge_id = "edge_fast_to_native"
edge_kind = "PORT"
from_cka = "op.fastpath.execute"
to_cka = "kernel.host.native"
intent = "fastpath native"

[[intra_plane_edges]]
edge_id = "edge_native_to_family"
edge_kind = "PORT"
from_cka = "kernel.host.native"
to_cka = "kernel.family.contract"
intent = "native adapter to family PORT"

[draft_fill_notes]
notes = [
  "Child region inherits plane_law_pack from kernel.backend.dispatch.",
  "Host-native only; no vendor BLAS headers; no edges to other vendor subplanes."
]
