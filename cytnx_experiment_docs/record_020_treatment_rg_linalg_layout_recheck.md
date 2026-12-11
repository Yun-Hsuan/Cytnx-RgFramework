# Record 020: linalg layout recheck

The draft rewrote the vendor calls after record 019. This record opens the current sources and stamps each row again. A row leaves FAIL only when the live call uses the baseline routine, order, and factor pointers, and a test expects that baseline fixture. A reconstruct, a diagonal, or a private vector does not clear a row. Record 019's FAIL cells are not copied. Record 018's six scores are unchanged. No `AUTHORIZED` stamp. Kernels and tests were not edited.

Bond, symmetry, dtype-promote, schema, planner negotiation, arena, and packaging stay out. They do not compute an array product or a factorization.

## Vendor

| Row | Treatment | Baseline | What the current call does | Verdict |
|---|---|---|---|---|
| `kernel_dense_blas` gemm | `kernel_dense_blas.cpp` `cblas_*gemm(CblasColMajor, NoTrans, NoTrans, n, m, k, b, lda=n, a, ldb=k)` | `Gemm_internal.cpp` Fortran `*gemm("N","N", Nr, Ml, Comm, right, left)` | Right matrix first, `M`/`N` swapped. Complex alpha and beta are arguments. `ArrayGemmOperate.DoubleAlphaOneBetaZero` expects `{19, 22, 43, 50}` from `GemmIntegerFloorsToDouble`. | MATCH |
| `kernel_dense_lapack` QR | `gelqf` + `orglq`/`unglq`, `COL_MAJOR`, `gelqf(n, m, ld=n)`, `orglq(k, m, k, ld=n)`, then Q is packed `m` by `k` | `QR_internal.cpp` `gelqf(N, M)`, `orglq(min, M, K, ld=N)`, Q left in the `M*N` buffer | LAPACK arguments match. The returned Q is packed. `QrF64Call` only checks `Q*R ~= A`. | FAIL |
| Gesvd | `gesvd(COL_MAJOR, job, job, n, m, S, vt, ld=n, u, ld_u)` | `Gesvd_internal.cpp` `gesvd(COL_MAJOR, jobv, jobu, N, M, S, vT, ldu=N, U, ld=min)` | Economy uses `'S'` and `ld_u = min`. `economy == false` uses `'A'` and `ld_u = m`. Baseline never passes `'A'`. `GesvdF64Call` is a reconstruct. | FAIL |
| Gesdd | `gesdd(COL_MAJOR, job, n, m, S, vt, u)` | `Sdd_internal.cpp` `gesdd(COL_MAJOR, jobz, N, M, S, vT, U)` with job `'S'` or `'N'` | Same `'A'` branch as Gesvd. `GesddF64Call` is a reconstruct. | FAIL |
| Eigh | `*syev`/`*heev(COL_MAJOR, job, 'U', n)` | `Eigh_internal.cpp` same routine, `COL_MAJOR`, `'U'` | Call matches. `EighF64Call` rebuilds a private matrix `[[2, 1], [1, 2]]`. No baseline factor buffer. | FAIL |
| Eig | `*geev(COL_MAJOR, jobvl, 'N', left, ldvr=1)` | `Eig_internal.cpp` same | Call matches. `EigC128Call` checks a private left-vector identity. | FAIL |
| Det | `dgetrf(COL_MAJOR, n, n)` | `Det_internal.cpp` `*getrf(COL_MAJOR, N, N)` | Call matches. `DetF64TwoByTwo` expects `-2`. CPU `Det_test.cpp` does not publish `-2`. | FAIL |
| Inv | `*getrf` + `*getri(COL_MAJOR)` | `InvM_inplace_internal.cpp` same | Call matches. `{0.6, -0.7, -0.2, 0.4}` is not a baseline buffer. | FAIL |
| Lstsq | `*gelsd(ROW_MAJOR, m, n, lda=n)` | `Lstsq_internal.cpp` same | Call matches. `{14/3, 1}` is not a baseline buffer. | FAIL |
| `matmul_i64` | `kernel_host_native.cpp` `c[i * n + j] += a[i * k + t] * b[t * n + j]` | `Matmul_internal.cpp` `Matmul_driver`: `out[j * Nr + i] += inl[j * Comm + c] * inr[c * Nr + i]` | Same row-major integer product. `IntegerWideSigned` and `IntegerNarrowSigned` copy `integer_matmul_cases.h`. | MATCH |
| `permute_nd_f64` | last-axis stride, then scatter | Baseline permute answers are `.cytnx` files | `PermuteAxes102Derived` recomputes an index. No baseline buffer. | FAIL |
| `mkl_gemm_adapt` | returns `Internal`. No MKL call. | `Gemm_internal.cpp` | Unlinked skeleton. | FAIL |
| `cublas_gemm_adapt` | returns `Internal`. No cuBLAS call. | GPU linalg path | Unlinked skeleton. | FAIL |

## Fastpath OpKind

`fastpath_op_handlers.cpp`. Float64 `n == 1` and alpha `1`, beta `0` calls `gemv_f64`, which is `cblas_dgemv(CblasColMajor, Trans, cols, rows, ld=cols)`. That matches `Matvec_internal.cpp` `*gemv("T", Nr, Ml, ld=Nr)` for Float64 only. f32, c64, and c128 have no `gemv`. Complex gemm alpha and beta are built from the real schedule fields, so the imaginary part is zero.

| OpKind | Dispatch | Verdict |
|---|---|---|
| Matmul | `gemm_*` column-major operand swap, `gemv_f64`, or `matmul_i64`. `DoubleSmokeOwned` and the integer fixtures are baseline products. | MATCH |
| Gemm | `gemm_f64` with alpha `1`. `DoubleAlphaOneBetaZero` expects `{19, 22, 43, 50}`. | MATCH |
| Det | `det_f64` | FAIL |
| InvM | `invm_*` | FAIL |
| Qr | `qr_*` | FAIL |
| Gesvd | `gesvd_*` | FAIL |
| Svd | `gesdd_*` | FAIL |
| Eigh | `eigh_*` | FAIL |
| Eig | `eig_c64` / `eig_c128` | FAIL |
| Lstsq | `lstsq_*` | FAIL |
| Permute | `permute_nd_f64` | FAIL |
| Contract | `gemm_like`. `CasePortContractDenseUtLeftAssoc` expects `utdnAns` `{1, 1, 5, 5, 9, 9, 13, 13}`. | MATCH |

## Modeling

| Site | Call and test | Verdict |
|---|---|---|
| `array_matrix_multiply` | Int64 uses `Matmul_driver`. Float64 uses the matched gemm. Tests copy `wide_signed`, `narrow_signed`, and `{19, 22, 43, 50}`. | MATCH |
| `array_gemm_operate` | `gemm_owned` alpha `1`, beta `0`, same product. | MATCH |
| `array_pair_compose` | Same product path. `MatchesMatmul` checks only `c[0] == 19` and `c[3] == 50`. | FAIL |
| `array_det_operate` | `getrf(COL_MAJOR)`. Expects `-2`. | FAIL |
| `array_invm_operate` | `getrf`/`getri(COL_MAJOR)`. Private inverse. | FAIL |
| `array_qr_operate` | `gelqf`/`orglq`, then packed Q. `QrF64Call` reconstructs. | FAIL |
| `array_svd_operate` | `gesdd` with the `'A'` branch available. `GesddCall` reconstructs. | FAIL |
| `array_gesvd_operate` | `gesvd`. `GesvdF64Call` reconstructs. | FAIL |
| `array_eigh_operate` | `syev(COL_MAJOR, 'U')`. `EighF64Call` reconstructs a private matrix. | FAIL |
| `array_eig_operate` | `geev(COL_MAJOR)` left vectors. `RealPromoteCall` checks magnitudes of a diagonal. | FAIL |
| `array_lstsq_operate` | `gelsd(ROW_MAJOR)`. `{14/3, 1}` is private. | FAIL |
| `array_sv_truncate` | zeros a vector in place. `DropsSmall` uses `{1, 0.5, 1e-12, 0.2}`. No `Svd_truncate` `.cytnx` file. | FAIL |
| `array_diag_operate` | elementwise `normalize_diag` and `diag_inv`. `{0.6, 0.8}` and `{0.5, -0.25}` are private. | FAIL |
| `array_kron_operate` | `rr = i * br + k`, `cc = j * bc + l`. For rank 2 that is `Kron_general`: output row `i / shape2[0]`, column `i % shape2[0]`. `RealMatrixShapeAndValues` expects the baseline 4x4, including `0.125` and `-0.25`. | MATCH |
| `array_exph_operate` | `eigh` then `V[k * n + r]`, which is column `k` of a column-major factor. `ExpHTestReal` uses `ExpH_test.cpp` `t_i_e` and `t_f_e` with `a = -0.05`, tolerance `1e-5`. Dtype is Float64. The baseline imag parts are zero. | MATCH |
| `array_fill_operate` | writes `eye` and `ones` by row-major index. No baseline fill fixture. | FAIL |
| `unitensor_dense_operate` | `permute_nd_f64`, transpose by reversed axes, trace with last-axis stride `1`. `PermuteAxes102Derived` and `Trace2x2MatrixScalar` (`5.0`) are not baseline buffers. | FAIL |
| `unitensor_pair_contract` | `run_gemm_contract` through the matched gemm. `utdnAns` and `RankZeroDenseContractActsAsScalar` (`10`, `{0, 2, 4}`) are copied. Dtype is Float64. | MATCH |
| `unitensor_block_operate` | block loops. `161` and `39` are scalars. Permute does not load `permute_ans*.cytnx`. | FAIL |
| `unitensor_block_decompose` | calls `svd_owned` / `eigh_owned`. `SvdCall` and `EighCall` reconstruct. | FAIL |
| `unitensor_fermion_operate` | coordinate transpose and a sign table. `32` does not clear the transpose. | FAIL |
| `linop_matvec_apply` | Float64 column goes through `gemv_f64`. `DiagMatvecSmoke` expects `{2, 0}` and `{0, 3}`. Not a baseline matvec. | FAIL |
| `unitensor_krylov_solve` | host tridiagonal loop. No `stev`. `CasePortK1LanczosGnd` expects `E0 ~= 2`, not `LanczosUt.K1Test`. | FAIL |
| `physics_operator_build` Pauli and no-QN | `build_pauli` and `build_sz_shalf` write Pauli `X` and `diag(1, -1)` in a row-major buffer. | FAIL |
| `physics_operator_build` QN Sz | `build_sz_shalf_qn` writes `block0 = 0.5`, `block1 = -0.5`. `CasePortQzSzConserve` expects those values. That is `PhysicsSpin.HalfComponents` `Sz`. | MATCH |

## Integration gates

| Test | What it checks | Verdict |
|---|---|---|
| `CasePortIG1PhysicsPauliX` | Pauli X meta only | FAIL |
| `CasePortIG2DenseContractPair` | `utdnAns` `{1, 1, 5, 5, 9, 9, 13, 13}` through `contract_pair_owned` | MATCH |
| `Ig3DenseSvdCall` | `diag(2, 1)` through `svd_owned_ut`. No singular-vector buffer. | FAIL |
| `CasePortIGItebd` | `I2` kron `diag(1, -1)`, `exph` of `diag(1, 2)` at `-0.1`, and scalar `10`. Not the Kron 4x4 or `ExpHTest`. | FAIL |

## Counts

12 rows MATCH: gemm, `matmul_i64`, OpKind Matmul, OpKind Gemm, OpKind Contract, `array_matrix_multiply`, `array_gemm_operate`, `array_kron_operate`, `array_exph_operate`, `unitensor_pair_contract`, QN Sz, and IG2.

42 rows FAIL. The calls for QR, SVD, eigh, eig, det, inv, and lstsq now use the baseline order, and those rows stay FAIL because the returned Q is packed, Gesvd and Gesdd still have a `'A'` branch, or the test is a reconstruct or a private vector.

The set is numerically synchronized with baseline only for the MATCH rows.
