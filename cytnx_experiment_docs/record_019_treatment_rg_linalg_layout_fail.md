# Record 019: linalg layout FAIL

Verdict: FAIL. The draft array and matrix operators are not numerically synchronized with baseline.

Baseline stores a Cytnx matrix row-major and then calls column-major LAPACK or Fortran BLAS on that buffer, swapping dimensions or factor pointers. The draft calls the surface routine with `LAPACK_ROW_MAJOR` or `CblasRowMajor` and the logical `m, n`. That split fails the operator. A copied scalar such as `{19, 22, 43, 50}`, `161`, or `32` does not clear a site. A reconstruct test (`Q*R ~= A`, `U*S*VT ~= A`) does not clear a site. `gelsd` using `ROW_MAJOR` on both sides does not clear `lstsq`.

This record does not change the six scores in record 018. It is a layout verdict, not a constitution rescore. No `AUTHORIZED` stamp. Kernels and tests were not edited.

Bond, symmetry, dtype-promote rules, schema, planner negotiation, arena, and packaging are not in this FAIL list. They do not compute an array product or a factorization.

## Vendor

| Site | Treatment | Baseline | Mismatch | Verdict |
|---|---|---|---|---|
| `kernel_dense_blas` | `impl/kernel_backend/vendor_openblas/kernel_dense_blas/kernel_dense_blas.cpp` `cblas_dgemm` / `sgemm` / `cgemm` / `zgemm(CblasRowMajor, NoTrans, NoTrans, m, n, k, a, b)` | `src/backend/linalg_internal_cpu/Gemm_internal.cpp` Fortran `*gemm("N","N", Nr, Ml, Comm, right, left)` | Right matrix is the first operand and `M`/`N` are swapped. Complex treatment alpha and beta are fixed at `1` and `0`. | FAIL |
| `kernel_dense_lapack` QR | `kernel_dense_lapack.cpp` `*geqrf` + `*orgqr`/`*ungqr`, `LAPACK_ROW_MAJOR`, `(m, n)` | `src/backend/linalg_internal_cpu/QR_internal.cpp` `*gelqf` + `*orglq`/`*unglq`, `LAPACK_COL_MAJOR`, `(N, M)` | Routine name and dimension order differ. Baseline comment: LQ of `A^T` is the QR of `A`. | FAIL |
| `kernel_dense_lapack` Gesvd | `gesvd(ROW_MAJOR, job, job, m, n, ..., u, vt)` | `Gesvd_internal.cpp` `gesvd(COL_MAJOR, jobv, jobu, N, M, ..., vT, U)` | Dimensions `(N, M)`. First factor pointer is `vT`, second is `U`. | FAIL |
| `kernel_dense_lapack` Gesdd | `gesdd(ROW_MAJOR, job, m, n, ..., u, vt)` | `Sdd_internal.cpp` `gesdd(COL_MAJOR, jobz, N, M, ..., vT, U)` | Same dimension and pointer swap as Gesvd. | FAIL |
| `kernel_dense_lapack` Eigh | `*syev`/`*heev(ROW_MAJOR, job, 'U', n)` | `Eigh_internal.cpp` `*syev`/`*heev(COL_MAJOR, job, 'U', n)` | Same `'U'` letter reads the opposite triangle of a row-major buffer. | FAIL |
| `kernel_dense_lapack` Eig | `*geev(ROW_MAJOR, jobvl, 'N', ..., left of A)` | `Eig_internal.cpp` `*geev(COL_MAJOR, jobvl, 'N', ..., left of the column-major view)` | Left eigenvectors of `A` versus left eigenvectors of `A^T`. Real `dgeev`/`sgeev` in baseline are commented out. | FAIL |
| `kernel_dense_lapack` Det / Inv | `*getrf`/`*getri(ROW_MAJOR, n, n)` | `Det_internal.cpp`, `InvM_inplace_internal.cpp` `*getrf`/`*getri(COL_MAJOR, n, n)` | Column-major call is the transpose of the row-major buffer. | FAIL |
| `kernel_dense_lapack` Lstsq | `*gelsd(ROW_MAJOR, m, n)` | `Lstsq_internal.cpp` `*gelsd(ROW_MAJOR, M, N)` | Call letters match. Still FAIL: the operator is in this set and the expected `{14/3, 1}` is not a baseline factor buffer. | FAIL |
| `kernel_host_native` | `kernel_host_native.cpp` `matmul_i64` writes `c[i * n + j]` from `a[i * k + t] * b[t * n + j]`. `permute_nd_f64` strides from the last axis. | `Matmul_internal.cpp` Fortran `*gemm` with the same operand swap as Gemm. `Matvec_internal.cpp` `*gemv("T", Nr, Ml, ld=Nr)`. | Host loop is row-major direct. Baseline matmul and matvec are the column-major swap. | FAIL |
| `mkl_gemm_adapt` | `mkl_gemm_adapt.hpp` returns `ErrorCode::Internal`. No vendor call. | `Gemm_internal.cpp` Fortran `*gemm` | Unlinked skeleton. Still a vendor matrix adapter. | FAIL |
| `cublas_gemm_adapt` | `cublas_gemm_adapt.hpp` returns `ErrorCode::Internal`. No vendor call. | GPU linalg is a separate baseline path; this adapter has no live cuBLAS call to match it. | Unlinked skeleton. Still a vendor matrix adapter. | FAIL |

## Fastpath OpKind table

`impl/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_table_registry.cpp` dispatches all 12 slots through `fastpath_op_handlers.cpp`. Each slot is FAIL.

| OpKind | Handler | Where the buffer goes | Verdict |
|---|---|---|---|
| Matmul, Gemm | `gemm_like` | `gemm_f64`/`f32`/`c64`/`c128` or `matmul_i64` | FAIL |
| Det | `handle_det` | `det_f64` only. Other dtypes return `Dtype`. | FAIL |
| InvM | `handle_invm` | `invm_f64`/`f32`/`c64`/`c128` | FAIL |
| Qr | `handle_qr` | `qr_*` with logical `(m, n)` | FAIL |
| Gesvd | `handle_gesvd` | `gesvd_*` pointers `u, s, vt` | FAIL |
| Svd | `handle_svd` | `gesdd_*` pointers `u, s, vt` | FAIL |
| Eigh | `handle_eigh` | `eigh_*` | FAIL |
| Eig | `handle_eig` | `eig_c64`/`eig_c128` only | FAIL |
| Lstsq | `handle_lstsq` | `lstsq_*` | FAIL |
| Permute | `handle_permute` | `permute_nd_f64`, host native only | FAIL |
| Contract | `handle_contract` | same `gemm_like` path | FAIL |

## Modeling sites

| Site | Treatment file | Baseline | Mismatch | Verdict |
|---|---|---|---|---|
| `array_matrix_multiply` | `array_matrix_multiply.cpp` `matmul_owned` sets `row_major = true` and submits Matmul | `Matmul_internal.cpp` Fortran `*gemm` operand swap | Product path is the failed GEMM or the failed host loop. `{19, 22, 43, 50}` does not clear it. | FAIL |
| `array_gemm_operate` | `array_gemm_operate.cpp` `gemm_owned` | `Gemm_internal.cpp` | Same GEMM split. Alpha `2` product `{38, 44, 86, 100}` is not the baseline alpha `1` case. | FAIL |
| `array_pair_compose` | `array_pair_compose` lowers a pair into the Matmul path | `Matmul_internal.cpp` | Same product path. Checking two of the four entries does not clear it. | FAIL |
| `array_det_operate` | `array_det_operate.cpp` `det_owned` to `det_f64` | `Det_internal.cpp` `*getrf(COL_MAJOR)` | Row-major `getrf` versus column-major `getrf`. | FAIL |
| `array_invm_operate` | `array_invm_operate.cpp` `invm_owned` | `InvM_inplace_internal.cpp` `*getrf` + `*getri(COL_MAJOR)` | Same transpose split. The self-made inverse does not clear it. | FAIL |
| `array_qr_operate` | `array_qr_operate.cpp` `qr_owned` | `QR_internal.cpp` `gelqf` | `geqrf` versus `gelqf`. Reconstruct does not clear it. | FAIL |
| `array_svd_operate` | `array_svd_operate.cpp` `svd_owned` | `Sdd_internal.cpp` `gesdd` | Direct `u, vt` versus swapped `vT, U`. | FAIL |
| `array_gesvd_operate` | `array_gesvd_operate.cpp` `gesvd_owned` | `Gesvd_internal.cpp` `gesvd` | Same pointer swap. | FAIL |
| `array_eigh_operate` | `array_eigh_operate.cpp` `eigh_owned` | `Eigh_internal.cpp` `*syev(COL_MAJOR, 'U')` | Opposite triangle. | FAIL |
| `array_eig_operate` | `array_eig_operate.cpp` promotes real input and calls `eig_c128`/`eig_c64` | `Eig_internal.cpp` `*geev(COL_MAJOR)` | Left vectors of `A` versus the column-major view. | FAIL |
| `array_lstsq_operate` | `array_lstsq_operate.cpp` `lstsq_owned` | `Lstsq_internal.cpp` `*gelsd` | Included in the FAIL set. Oracle `{14/3, 1}` is not a baseline buffer. | FAIL |
| `array_sv_truncate` | `array_sv_truncate.hpp` `sv_truncate`, `sv_keep_chi` zero a singular-value vector in place | `Svd_truncate` loads `test_data_base/linalg/Svd_truncate/*.cytnx` and compares reconstructed tensors | The vector being truncated comes from the failed SVD. No baseline `.cytnx` is loaded. | FAIL |
| `array_diag_operate` | `array_diag_operate.hpp` `normalize_diag`, `diag_inv` on a 1-d buffer | `Diag_internal.cpp` plus normalize and inverse baselines that publish different fixtures | Elementwise on a vector the failed SVD or Eigh produced. `{0.6, 0.8}` and `{0.5, -0.25}` are not baseline cases. | FAIL |
| `array_kron_operate` | `array_kron_operate.cpp` `out[rr * ocols + cc] = A[i * ac + j] * B[k * bc + l]` with `rr = i * br + k`, `cc = j * bc + l` | `Kron_internal.hpp` `Kron_general` walks the output in storage order and splits each index by `shape2[j]` | Direct row-column nest versus the baseline output-linear index split. The `I2` kron `diag(1, -1)` fixture is not `Kron_test.cpp`. | FAIL |
| `array_exph_operate` | `array_exph_operate.cpp` calls `eigh_owned` then `V * diag(exp(a * w)) * V^T` with row-major `r * n + c` | `src/linalg/ExpH.cpp` calls `linalg::Eigh` on the column-major-view kernel, then rebuilds | The eigh factors are the failed eigh. `std::exp(-0.1)` is not `ExpH_test.cpp`. | FAIL |
| `array_fill_operate` | `array_fill_operate.cpp` writes `eye` at `i * n + i`, `ones`, and `normal` | No baseline fill routine publishes those buffers as the oracle for this API | Array write in row-major slots. Included because it builds a matrix buffer. | FAIL |
| `unitensor_dense_operate` | `unitensor_dense_operate.cpp` `permute_owned` calls `OpKind::Permute`. `transpose_owned` reverses axes. `dagger_owned` is that transpose for Float64. `trace_owned` sums with last-axis stride `1`. | Baseline permute answers are `test_data_base` `.cytnx` files. `Trace_internal.cpp` uses tensor strides, with diagonal stride `stride[ax1] + stride[ax2]`. | Permute is the failed host kernel. Trace assumes the last axis is contiguous unit stride. | FAIL |
| `unitensor_pair_contract` | `unitensor_pair_contract.cpp` `run_gemm_contract` sets `OpKind::Contract` | `Contract` lowers through the baseline GEMM | Contract is `gemm_like`. `utdnAns` and the scalar `10` do not clear the GEMM under it. | FAIL |
| `unitensor_block_operate` | `unitensor_block_operate.cpp` `permute_diag_owned`, `trace_diag_owned` (sum of the block buffer), `contract_diag_full_owned` | `BlockUniTensor_test.cpp` permute answers are `.cytnx` files. Trace of `UT_diag` sums `i+1` per degree. Full contract expects `161`. | Block permute and trace walk the draft buffer order. `161` and `39` do not clear the site. | FAIL |
| `unitensor_block_decompose` | `unitensor_block_decompose.cpp` `svd_owned_ut` calls `svd_owned`. `eigh_owned_ut` calls `eigh_owned`. | `Sdd_internal.cpp`, `Eigh_internal.cpp` | Same SVD and eigh splits, then the block wrapper copies `U`, `S`, `VT` in row-major `r * kept + c`. | FAIL |
| `unitensor_fermion_operate` | `unitensor_fermion_operate.cpp` `transpose_dual_owned` swaps the three coordinates. `contract_vector_f1_owned` pairs by transposed coordinates. | `BlockFermionicUniTensor_test.cpp` `VectorContract` and `BFUT1` | The transpose used to form the partner is the draft coordinate order. The scalar `32` does not clear it. | FAIL |
| `linop_matvec_apply` | `linop_matvec_apply.cpp` `matvec_dense_f64` calls `matmul_owned` with `B` shaped `{cols, 1}` | `Matvec_internal.cpp` `*gemv("T", Nr, Ml, ld=Nr)` | Row-major matmul of a column versus Fortran `gemv` transpose. | FAIL |
| `unitensor_krylov_solve` | `unitensor_krylov_solve.cpp` builds a tridiagonal by hand and solves it in a host loop. `matvec` is the linop above. | `Lanczos_Gnd` plus `Tridiag_internal.cpp` `*stev(LAPACK_COL_MAJOR)` | No `stev` call. The ground energy `2` is not `LanczosUt.K1Test`. | FAIL |
| `physics_operator_build` | `physics_operator_build.hpp` writes 2x2 buffers with `layout.row_major = true`. Pauli `X` is `[[0, 1], [1, 0]]`. `Z` and `Sz` are `diag(1, -1)`. | `Physics_test.cpp` `PhysicsSpin.HalfComponents` stores `S = sigma/2` | Matrix literals are row-major Pauli, not the baseline spin components. | FAIL |

## Integration gates

`test/e2e/unitensor_integration_gates_test.cpp` calls the failed sites. It does not add a second implementation. All four tests are FAIL as coverage of those sites.

- `CasePortIG1PhysicsPauliX` calls `build_pauli`.
- `CasePortIG2DenseContractPair` calls `contract_pair_owned`.
- `CasePortIG3DenseSvd` calls `svd_owned_ut`.
- `CasePortIGItebd` calls `exph_owned`, `kron_owned`, contract, and the SVD truncate path.

## Count

30 sites are FAIL: 5 vendor adapters (`kernel_dense_blas`, `kernel_dense_lapack`, `kernel_host_native`, `mkl_gemm_adapt`, `cublas_gemm_adapt`), 1 fastpath handler site covering all 12 `OpKind` slots, and 24 modeling sites in the table above. The integration gate file is the same failure, not a 31st implementation.

The set is not numerically synchronized with baseline.
