[header]
schema_version = "1.9"
trg_id = "trg_op_fastpath_execute_001"
rg_ref = "proto/kernel_backend/op_fastpath_execute/op_fastpath_execute.rg"
site_id = "op_fastpath_execute"
law_rank = 0
lang = "cpp"
source_digest = "sha256:48f5495f8b78fd0587a8ec7b31eb37f6bb17f5659776733a204a646f670c0d4c"

[[edges]]
edge_id = "e001"
caller_symbol = "kernel::execute"
caller_file = "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.cpp"
caller_line = 22
callee_symbol = "det_f64"
callee_site = "kernel_dense_lapack"
bond_id = "edge_fast_to_lapack"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/vendor_openblas/kernel_dense_lapack/kernel_dense_lapack.hpp"
target_start_line = 6
target_end_line = 6

[[edges]]
edge_id = "e002"
caller_symbol = "kernel::execute"
caller_file = "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.cpp"
caller_line = 33
callee_symbol = "family_from_vendor"
callee_site = "kernel_family_contract"
bond_id = "edge_fast_to_family"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/kernel_family_contract/kernel_family_contract.hpp"
target_start_line = 8
target_end_line = 13

[[edges]]
edge_id = "e003"
caller_symbol = "kernel::execute"
caller_file = "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.cpp"
caller_line = 37
callee_symbol = "gemm_f64"
callee_site = "kernel_dense_blas"
bond_id = "edge_fast_to_blas"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/vendor_openblas/kernel_dense_blas/kernel_dense_blas.hpp"
target_start_line = 6
target_end_line = 8

[[edges]]
edge_id = "e004"
caller_symbol = "kernel::execute"
caller_file = "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.cpp"
caller_line = 43
callee_symbol = "gemm_f32"
callee_site = "kernel_dense_blas"
bond_id = "edge_fast_to_blas"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/vendor_openblas/kernel_dense_blas/kernel_dense_blas.hpp"
target_start_line = 9
target_end_line = 11

[[edges]]
edge_id = "e005"
caller_symbol = "kernel::execute"
caller_file = "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.cpp"
caller_line = 50
callee_symbol = "gemm_c64"
callee_site = "kernel_dense_blas"
bond_id = "edge_fast_to_blas"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/vendor_openblas/kernel_dense_blas/kernel_dense_blas.hpp"
target_start_line = 12
target_end_line = 14

[[edges]]
edge_id = "e006"
caller_symbol = "kernel::execute"
caller_file = "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.cpp"
caller_line = 56
callee_symbol = "gemm_c128"
callee_site = "kernel_dense_blas"
bond_id = "edge_fast_to_blas"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/vendor_openblas/kernel_dense_blas/kernel_dense_blas.hpp"
target_start_line = 15
target_end_line = 17

[[edges]]
edge_id = "e007"
caller_symbol = "kernel::execute"
caller_file = "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.cpp"
caller_line = 66
callee_symbol = "matmul_i64"
callee_site = "kernel_host_native"
bond_id = "edge_fast_to_native"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/vendor_host_native/kernel_host_native/kernel_host_native.hpp"
target_start_line = 6
target_end_line = 8
