[header]
schema_version = "1.9"
trg_id = "trg_kernel_dense_lapack_001"
rg_ref = "proto/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.rg"
site_id = "kernel_dense_lapack"
law_rank = 0
lang = "cpp"
source_digest = "sha256:6640caf28a1c88c2b0674bbc2e4208835126544eb094251b6caaaa564e6f090e"

[[edges]]
edge_id = "e_stev"
caller_symbol = "kernel_dense_lapack::stev_f64"
caller_file = "impl/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.cpp"
caller_line = 362
callee_symbol = "kernel_dense_lapack::stev_f64"
callee_site = "kernel_dense_lapack"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.cpp"
target_start_line = 362
target_end_line = 374
