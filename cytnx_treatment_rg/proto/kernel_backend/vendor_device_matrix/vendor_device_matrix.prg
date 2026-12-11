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
aggregate = "device_matrix"
action = "region"

[layout]
proto_dir = "proto/kernel_backend/vendor_device_matrix"
impl_dir = "impl/kernel_backend/vendor_device_matrix"
test_dir = "test/kernel_backend/vendor_device_matrix"

[[subplanes]]

[[sites]]
role = "ADAPTER"
impl_file = "device_gemm_adapt.hpp"
interface_file = "NONE"
rg_file = "proto/kernel_backend/vendor_device_matrix/device_gemm_adapt/device_gemm_adapt.rg"
trg_file = "proto/kernel_backend/vendor_device_matrix/device_gemm_adapt/device_gemm_adapt.trg"
topo_subdir = "NONE"
intent = "vendor_device_matrix gemm stub"

[sites.cka_binding]
domain = "device"
aggregate = "gemm"
action = "adapt"

[[intra_plane_edges]]

[draft_fill_notes]
notes = [
  "Named gap: device matrix skeleton stays unlinked behind the vendor seam.",
  "Skeleton only; default Pixi preset remains OpenBLAS.",
  "cuBLAS-only; no OpenBLAS/MKL headers."
]
