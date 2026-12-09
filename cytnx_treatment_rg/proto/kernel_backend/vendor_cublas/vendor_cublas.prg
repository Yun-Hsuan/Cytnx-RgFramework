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
aggregate = "cublas"
action = "region"

[layout]
proto_dir = "proto/kernel_backend/vendor_cublas"
impl_dir = "impl/kernel_backend/vendor_cublas"
test_dir = "test/kernel_backend/vendor_cublas"

[[subplanes]]

[[sites]]
role = "ADAPTER"
impl_file = "cublas_gemm_adapt.hpp"
interface_file = "NONE"
rg_file = "proto/kernel_backend/vendor_cublas/cublas_gemm_adapt/cublas_gemm_adapt.rg"
trg_file = "proto/kernel_backend/vendor_cublas/cublas_gemm_adapt/cublas_gemm_adapt.trg"
topo_subdir = "NONE"
intent = "vendor_cublas gemm stub"

[sites.cka_binding]
domain = "kernel"
aggregate = "cublas"
action = "gemm"

[[intra_plane_edges]]

[draft_fill_notes]
notes = [
  "Skeleton only; default Pixi preset remains OpenBLAS.",
  "cuBLAS-only; no OpenBLAS/MKL headers."
]
