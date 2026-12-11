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
aggregate = "dense_host"
action = "region"

[layout]
proto_dir = "proto/kernel_backend/vendor_dense_host"
impl_dir = "impl/kernel_backend/vendor_dense_host"
test_dir = "test/kernel_backend/vendor_dense_host"

[[subplanes]]

[[sites]]
role = "ADAPTER"
impl_file = "kernel_dense_blas.hpp"
interface_file = "NONE"
rg_file = "proto/kernel_backend/vendor_dense_host/kernel_dense_blas/kernel_dense_blas.rg"
trg_file = "proto/kernel_backend/vendor_dense_host/kernel_dense_blas/kernel_dense_blas.trg"
topo_subdir = "NONE"
intent = "OpenBLAS Matmul gemm adapter"

[sites.cka_binding]
domain = "kernel"
aggregate = "dense"
action = "blas"
[[sites]]
role = "ADAPTER"
impl_file = "kernel_dense_lapack.hpp"
interface_file = "NONE"
rg_file = "proto/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.rg"
trg_file = "proto/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.trg"
topo_subdir = "NONE"
intent = "OpenBLAS LAPACKE det/decomp adapter"

[sites.cka_binding]
domain = "kernel"
aggregate = "dense"
action = "lapack"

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
edge_id = "edge_blas_to_family"
edge_kind = "PORT"
from_cka = "kernel.dense.blas"
to_cka = "kernel.family.contract"
intent = "blas adapter to family PORT"

[[intra_plane_edges]]
edge_id = "edge_lapack_to_family"
edge_kind = "PORT"
from_cka = "kernel.dense.lapack"
to_cka = "kernel.family.contract"
intent = "lapack adapter to family PORT"

[draft_fill_notes]
notes = [
  "Child region inherits plane_law_pack from kernel.backend.dispatch.",
  "OpenBLAS only; no MKL headers; no edges to other vendor subplanes."
]
