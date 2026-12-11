# LAPACK layout convention census

Cytnx stores matrices row-major. Baseline often calls a column-major LAPACK or Fortran BLAS routine on that same buffer and swaps the dimensions. For QR it also swaps the routine (`gelqf` instead of `geqrf`). For SVD it swaps the `U` and `VT` pointers. Treatment calls the surface routine under `LAPACK_ROW_MAJOR` or `CblasRowMajor` with the logical `m, n`.

Those two forms can return the same factors. A test that only checks `Q*R ~= A` or `U*S*VT ~= A` stays green when the factors differ by a sign or a complex phase. A diagonal fixture hides a dimension swap and a triangle swap. This census pairs every treatment BLAS/LAPACK symbol with the baseline call. It does not edit kernels, tests, or records 001-018.

Classes used below:

- `baseline-numeric`: the test expects numbers copied from a baseline gtest.
- `layout-sensitive self-oracle`: the expected buffer is not a baseline fixture, but a transposed product would fail it.
- `reconstruct-only`: the test multiplies the factors back to `A` and does not lock signs, phases, or a baseline factor buffer.
- `layout-blind`: a diagonal, a determinant, or singular values of a symmetric matrix. Transpose and triangle choice do not change the checked numbers.
- `absent`: the symbol exists and no test calls it.

## QR

Baseline `src/backend/linalg_internal_cpu/QR_internal.cpp`. Treatment `qr_impl` in `impl/kernel_backend/vendor_openblas/kernel_dense_lapack/kernel_dense_lapack.cpp`.

Baseline comment, kept as the finding: the row-major `M x N` input is the column-major `N x M` matrix, so `gelqf` on `A^T` produces `A = Q R` without an explicit transpose. For complex dtypes, `tau` from `gelqf` on `A^T` is the conjugate of the `geqrf` scalars of `A`. Real `tau` matches.

| Dtype | Baseline | Treatment | Names | Test |
|---|---|---|---|---|
| f64 | `dgelqf` + `dorglq`, `COL_MAJOR`, args `(N, M)`, `ldA = N` | `dgeqrf` + `dorgqr`, `ROW_MAJOR`, args `(m, n)`, `lda = n` | no | `KernelDenseLapack.QrF64Reconstruct` and `ArrayQrOperate.ReconstructF64`. `A` is `3x2` `{1..6}`. Checks `Q*R ~= A` only. reconstruct-only |
| f32 | `sgelqf` + `sorglq`, same swap | `sgeqrf` + `sorgqr`, same direct call | no | absent |
| c64 | `cgelqf` + `cunglq`, same swap | `cgeqrf` + `cungqr`, same direct call | no | absent |
| c128 | `zgelqf` + `zunglq`, same swap | `zgeqrf` + `zungqr`, same direct call | no | absent |

No test compares `Q` or `R` to a baseline buffer. No complex QR test covers the `tau` conjugate noted above.

Baseline `QR_pivot_internal.cpp` is the same `gelqf` family with column pivoting. Treatment has no pivot QR symbol.

## Gesvd

Baseline `Gesvd_internal.cpp`. Treatment `gesvd_impl`.

Baseline call shape: `gesvd(COL_MAJOR, jobv, jobu, N, M, A, ldA=N, S, vT, ldu=N, U, ldvT=min, superb)`. The first factor pointer is `vT`. The second is `U`. Treatment call shape: `gesvd(ROW_MAJOR, job, job, m, n, A, lda=n, S, u, ldu, vt, ldvt=n, superb)` with `ldu = k` in economy mode. Routine name matches. Dimension order and factor pointers do not.

| Dtype | Baseline | Treatment | Test |
|---|---|---|---|
| f64 | `dgesvd`, swap above | `dgesvd`, direct | `KernelDenseLapack.GesvdF64Recon` and `ArrayGesvdOperate.ReconstructF64`. `A` is `2x3` `{1..6}`. Checks the product and `s[0] >= s[1]`. A full `U`/`VT` swap would fail this product. Signs are free. reconstruct-only |
| f32 | `sgesvd`, same swap | `sgesvd`, direct | absent |
| c64 | `cgesvd`, same swap | `cgesvd`, direct | absent |
| c128 | `zgesvd`, same swap | `zgesvd`, direct | absent |

## Gesdd

Baseline `Sdd_internal.cpp`. Treatment `gesdd_impl`.

Baseline: `gesdd(COL_MAJOR, jobz, N, M, A, ldA=N, S, vT, ldu=N, U, ldvT=min)`. Treatment: `gesdd(ROW_MAJOR, job, m, n, A, lda=n, S, u, ldu, vt, ldvt=n)`. Same routine name. Swapped dimensions and swapped factor pointers.

| Dtype | Baseline | Treatment | Test |
|---|---|---|---|
| f64 | `dgesdd`, swap above | `dgesdd`, direct | `KernelDenseLapack.GesddF64Recon` on `diag(2, 1)` checks `s = {2, 1}` and does not read `U` or `VT`. `ArraySvdOperate.GesddDiag` is the same diagonal. layout-blind |
| f32 | `sgesdd`, same swap | `sgesdd`, direct | absent |
| c64 | `cgesdd`, same swap | `cgesdd`, direct | absent |
| c128 | `zgesdd`, same swap | `zgesdd`, direct | absent |

No treatment test loads `test_data_base/linalg/Svd_truncate/*.cytnx`.

## GEMM

Baseline `Gemm_internal.cpp` calls Fortran `*gemm("N","N", Nr, Ml, Comm, alpha, right, Nr, left, Comm, beta, out, Nr)`. The right-hand matrix is the first operand, and `M`/`N` are the column-major sizes of the row-major product. Treatment `kernel_dense_blas.cpp` calls `cblas_*gemm(CblasRowMajor, NoTrans, NoTrans, m, n, k, a, lda=k, b, ldb=n, beta, c, ldc=n)`. The family name matches. The argument order does not. Integer matmul is `matmul_i64`, a host loop, not this BLAS entry.

| Dtype | Baseline | Treatment | Test |
|---|---|---|---|
| f64 | `dgemm`, Fortran column-major, operands swapped | `cblas_dgemm`, `CblasRowMajor`, `a` then `b`, alpha and beta passed through | `ArrayMatrixMultiply.DoubleSmokeOwned` expects `{19, 22, 43, 50}` from `[[1,2],[3,4]] * [[5,6],[7,8]]`, the `GemmIntegerFloorsToDouble` product. The transpose product is `{19, 43, 22, 50}`, so this case sees a swap. baseline-numeric. `ArrayGemmOperate.DoubleAlphaTwoBetaZero` expects `{38, 44, 86, 100}` at alpha `2`. That alpha is not the baseline case. layout-sensitive self-oracle |
| f32 | `sgemm`, same Fortran swap | `cblas_sgemm`, same direct call | absent. `DtypePromoteFloat32Float64Multiply` stores Float64 |
| c64 | `cgemm`, same Fortran swap, alpha and beta are caller scalars | `cblas_cgemm`, direct, alpha and beta fixed at `1` and `0` | `ArrayMatrixMultiply.Complex64SmokeOwned` checks the same four real parts. layout-sensitive. It does not pass a non-unit alpha |
| c128 | `zgemm`, same Fortran swap, caller alpha and beta | `cblas_zgemm`, direct, alpha and beta fixed at `1` and `0` | `ArrayMatrixMultiply.Complex128SmokeOwned`, same four real parts. layout-sensitive. Non-unit alpha is not passed |

## Eigh

Baseline `Eigh_internal.cpp`: `syev`/`heev(COL_MAJOR, job, 'U', n, ...)`. Treatment `eigh_impl`: the same routine with `ROW_MAJOR` and `'U'`.

On a row-major buffer, column-major `'U'` is the lower triangle of the logical matrix. Row-major `'U'` is the upper triangle. If both triangles are filled and the matrix is Hermitian, the eigenvalues match. If only one triangle is meaningful, they do not. The current fixture is diagonal, so both triangles are the diagonal.

| Dtype | Baseline | Treatment | Names | Test |
|---|---|---|---|---|
| f64 | `dsyev`, `COL_MAJOR`, `'U'` | `dsyev`, `ROW_MAJOR`, `'U'` | yes | `KernelDenseLapack.EighF64Diag` and `ArrayEighOperate.DiagF64` on `diag(2, 3)`. layout-blind |
| f32 | `ssyev`, same | `ssyev`, same direct | yes | absent |
| c64 | `cheev`, same | `cheev`, same direct | yes | absent |
| c128 | `zheev`, same | `zheev`, same direct | yes | absent |

## Eig

Baseline `Eig_internal.cpp` live paths: `zgeev` / `cgeev(COL_MAJOR, jobvl, 'N', n, A, ..., left, n, right=nullptr, 1)`. Treatment `eig_impl`: `cgeev` / `zgeev(ROW_MAJOR, jobvl, 'N', n, A, ..., vl, n, vr=nullptr, n)`. Both ask for left eigenvectors and no right eigenvectors. Baseline applies that request to the column-major view of the row-major buffer, which is `A^T`. Treatment applies it to `A`. Eigenvalues of `A` and `A^T` match. The eigenvectors do not, in general.

`Eig_internal_d` and `Eig_internal_f` are commented out. Treatment has no real `eig_f64` or `eig_f32` symbol. `ArrayEigOperate.RealPromote` feeds a real diagonal to the complex path.

| Dtype | Baseline | Treatment | Names | Test |
|---|---|---|---|---|
| c128 | `zgeev`, `COL_MAJOR`, left vectors of the column-major view | `zgeev`, `ROW_MAJOR`, left vectors of `A` | yes | `KernelDenseLapack.EigC128` and `ArrayEigOperate.RealPromote` on `diag(1, 2)`. Magnitudes only. layout-blind |
| c64 | `cgeev`, same | `cgeev`, same direct | yes | absent |
| f64 | body commented out | no symbol | n/a | no live pair |
| f32 | body commented out | no symbol | n/a | no live pair |

## Det and Inv

Baseline `Det_internal.cpp` and `InvM_inplace_internal.cpp` call `getrf` / `getri` with `COL_MAJOR` on the square buffer, which is the transpose. Treatment uses `ROW_MAJOR` and the logical `n`. `det(A^T) = det(A)`, so a determinant cannot see the swap. The inverse can.

| Dtype | Baseline | Treatment | Test |
|---|---|---|---|
| det f64 | `dgetrf`, `COL_MAJOR` | `dgetrf`, `ROW_MAJOR` | `KernelDenseLapack.DetF64TwoByTwo` and `ArrayDetOperate.TwoByTwo` expect `-2` for `[[1,2],[3,4]]`. layout-blind |
| det f32, c64, c128 | `sgetrf`, `cgetrf`, `zgetrf`, `COL_MAJOR` | no symbol. `handle_det` rejects any dtype other than Float64 | absent |
| inv f64 | `dgetrf` + `dgetri`, `COL_MAJOR` | `dgetrf` + `dgetri`, `ROW_MAJOR` | `KernelDenseLapack.InvmF64TwoByTwo` and `ArrayInvmOperate.TwoByTwoF64` expect `{0.6, -0.7, -0.2, 0.4}` for `[[4,7],[2,6]]`. That is the inverse of this matrix, not of its transpose. layout-sensitive self-oracle. Not a baseline buffer |
| inv f32 | `sgetrf` + `sgetri`, `COL_MAJOR` | `sgetrf` + `sgetri`, `ROW_MAJOR` | absent |
| inv c64 | `cgetrf` + `cgetri`, `COL_MAJOR` | `cgetrf` + `cgetri`, `ROW_MAJOR` | absent |
| inv c128 | `zgetrf` + `zgetri`, `COL_MAJOR` | `zgetrf` + `zgetri`, `ROW_MAJOR` | absent |

## Lstsq

Both sides call `*gelsd(ROW_MAJOR, m, n, nrhs, A, lda=n, B, ldb=nrhs, ...)`. Routine, order, and dimension order match. This is the one LAPACK family that does not use the column-major swap.

| Dtype | Baseline | Treatment | Test |
|---|---|---|---|
| f64 | `dgelsd`, `ROW_MAJOR`, `(M, N)` | `dgelsd`, `ROW_MAJOR`, `(m, n)` | `KernelDenseLapack.LstsqF64` and `ArrayLstsqOperate.OverdeterminedF64` expect `{14/3, 1}`. A swapped `(n, m)` would not produce that vector. layout-sensitive self-oracle. Baseline `LstsqComplexfloatDouble` checks a dtype, not these numbers |
| f32 | `sgelsd`, same | `sgelsd`, same | absent |
| c64 | `cgelsd`, same | `cgelsd`, same | absent |
| c128 | `zgelsd`, same | `zgelsd`, same | absent |

## Baseline entries with no treatment LAPACK symbol

- `QR_pivot_internal.cpp`: pivoted `gelqf` / `orglq`, `COL_MAJOR`, dimensions swapped. No treatment pivot QR.
- `Tridiag_internal.cpp`: `dstev` / `sstev`, `COL_MAJOR`. Baseline Lanczos uses this tridiagonal solver. Treatment Lanczos does not call `stev`.
- `Ger_internal.cpp`: `cblas_*ger`, `CblasRowMajor`. No treatment `ger`.
- `Matvec_internal.cpp`: Fortran `*gemv("T", Nr, Ml, A, ld=Nr, x, 1, y, 1)`. The transpose and the swapped sizes are the column-major view of a row-major matrix-vector product. A commented line with `("T", Ml, Nr)` is not the live call. Treatment has no `gemv` symbol. The treatment linop is a dense loop.
- `Exp_internal.cpp` is elementwise `exp`. It is not `ExpH`. Treatment `ExpH` is a separate modeling path and its test uses `std::exp` on a diagonal.

## What the current tests cannot prove

These calls can disagree with the baseline factors and still pass the tests that exist:

- All four QR symbols. The only test reconstructs a real `3x2`. Complex phase is untested. `Q` and `R` are not compared to baseline.
- `gesvd` f32, c64, c128. `gesvd` f64 reconstructs a real `2x3` and does not lock singular-vector signs.
- All four `gesdd` symbols. The f64 test reads singular values of a diagonal.
- All four `eigh` symbols. The f64 test is `diag(2, 3)`, so the `'U'` triangle split is invisible.
- `eig` c64. `eig` c128 checks magnitudes of a diagonal. Left-versus-right is the same job letter on both sides, but baseline applies it to the column-major view.
- `det` f64, because `det(A^T) = det(A)`. Det f32, c64, and c128 have no treatment symbol.
- `invm` f32, c64, c128. The f64 inverse is layout-sensitive and self-made.
- `lstsq` f32, c64, c128. The f64 oracle is self-made; the call order already matches.
- `gemm` f32. Complex `gemm` fixes alpha and beta at `1` and `0`, so a caller alpha is not what BLAS sees.

`gemm` f64 is the entry whose product is checked against a baseline numeric case (`{19, 22, 43, 50}`). That check sees a transposed product. It does not compare rectangular `Q`, `U`, or `VT` factors.
