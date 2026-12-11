# Cross-port oracle sweep

A treatment test is a qualified Cross-port only when a baseline gtest has numeric expectations and the treatment test uses those inputs and those numbers. A `Cross-Port` or `CasePort` comment does not qualify a test. The draft addendum tables are not the oracle. The oracle is `cytnx_baseline_snapshot/tests`, including companion headers. A GPU test counts only when the treatment comment names it. This sweep does not change tests, kernels, or records 001-018.

Every `TEST()` under `cytnx_treatment_rg/test` was compared. Twelve tests copy a baseline numeric case. The rest of the labeled Cross-port cases do not.

## Qualified

| Treatment test | Baseline source | Numbers copied |
|---|---|---|
| `ArrayMatrixMultiply.IntegerWideSigned` | `linalg_test/integer_matmul_cases.h` `wide_signed` | lhs `{1,-2,3,-4,5,6}`, rhs `{1,2,-3,4, 0,-1,2,5, 7,3,1,-2}`, product `{22,13,-4,-12, 38,5,28,-3}` |
| `ArrayMatrixMultiply.IntegerNarrowSigned` | same header, `narrow_signed` | product `{-19,-6, -18,25, 52,-15}` |
| `ArrayMatrixMultiply.IntegerMatmulSmoke` | `linalg_test/DtypePromotion_test.cpp` `GemmIntegerFloorsToDouble` | `[[1,2],[3,4]] * [[5,6],[7,8]] = {19,22,43,50}` |
| `ArrayMatrixMultiply.DtypePromoteFloat32Float64Multiply` | same case | same four products, as Float64 |
| `ArrayMatrixMultiply.DoubleSmokeOwned` | same case | same four products |
| `ArrayMatrixMultiply.Complex64SmokeOwned` | same case | same matrices, real parts `{19,22,43,50}` |
| `ArrayMatrixMultiply.Complex128SmokeOwned` | same case | same matrices, real parts `{19,22,43,50}` |
| `UnitensorPairContract.CasePortContractDenseUtLeftAssoc` | `Contract_test.h` `utdnA/B/C` and `utdnAns` | `arange(0,8)`, `ones(2,2)`, `eye(2)`, ans `{1,1,5,5,9,9,13,13}` |
| `UnitensorPairContract.CasePortRankZeroScalarActsAsScalar` | `DenseUniTensor_test.cpp` `RankZeroDenseContractActsAsScalar` | `2*5 = 10`, and `2*{0,1,2} = {0,2,4}` |
| `UnitensorBlockOperate.CasePortF2FullContractOracle161` | `BlockUniTensor_test.cpp` `FullContractPreservesSymmetryMetadata` | bond `Qs(-1),Qs(1),Qs(1),Qs(-1),Qs(2)` with degs `{3,2,1,1,5}`, block `i` filled with `i+1`, scalar `161` |
| `UnitensorBlockOperate.CasePortB3TraceDiag39` | `BlockUniTensor_test.cpp` `Trace` on `UT_diag` | same bond and fill. Baseline sums `ans += i+1` over each degree. That sum is `39`, which the treatment test writes as a literal |
| `UnitensorFermionOperate.CasePortF1VectorContractOracle32` | `BlockFermionicUniTensor_test.h` `BFUT1` and `VectorContract` | coords and values `1..8` at the same eight positions, scalar `32`, `signflip` false |

`ArrayPairCompose.MatchesMatmul` uses the same `{19,22,43,50}` product but checks only `c[0]` and `c[3]`. It is not qualified. The baseline case has four entries.

## Wrong fixture

These comments say Cross-Port or CasePort. The numbers are not the baseline case.

| Treatment test | What it checks | Baseline case that was not copied |
|---|---|---|
| `ArrayKronOperate.CasePortK1KronI2Sz` | `I2` kron `diag(1,-1)` = `{1,0,0,0, 0,-1,0,0, 0,0,1,0, 0,0,0,-1}` | `linalg_test/Kron_test.cpp`: `1.3125/-0.75`, `-0.5/0.375`; `{0.75,-0.125, -6,1, -1,0.25, 8,-2}`; `-15/-35`; 4x4 `{{6, 0.75, -8, -1},{-1.5, 3, 2, -4},{0, 0, 1, 0.125},{0, 0, -0.25, 0.5}}` |
| `ArrayExphOperate.CasePortE1ExpHDiag12` | `std::exp(-0.1)` and `std::exp(-0.2)` on `diag(1,2)` | `linalg_test/ExpH_test.cpp` `ExpHTest` / `UTExpHTest`: input 4x4 with corners `-2,-1,-1,2`, `dt = 0.05`, expected `1.10646`, `5.01042e-2`, `1.00125`, `5.00208e-2`, `9.06048e-1` |
| `ArrayGemmOperate.DoubleAlphaTwoBetaZero` | alpha `2` gives `{38,44,86,100}` | `GemmIntegerFloorsToDouble` is alpha `1` on the same two matrices and expects `{19,22,43,50}` |
| `ArrayInvmOperate.TwoByTwoF64` | inverse `{0.6,-0.7,-0.2,0.4}` of `[[4,7],[2,6]]` | No baseline gtest publishes that inverse. `Inv` tests compare a loaded tensor or `Inv(Inv(T))` |
| `ArrayLstsqOperate.OverdeterminedF64` | `{14/3, 1}` | `DtypePromotion.LstsqComplexfloatDouble` checks the result dtype only. It does not publish `14/3` |
| `ArrayEighOperate.DiagF64` and `UnitensorBlockDecompose.CasePortD3EighDiag23` | eigenvalues `{2,3}` of `diag(2,3)` | Eigh baselines use nondiagonal fixtures and `.cytnx` files, not this diagonal |
| `ArraySvdOperate.GesddDiag`, `UnitensorBlockDecompose.CasePortD1SvdDiag221`, `UnitensorIntegrationGates.CasePortIG3DenseSvd` | singular values `{2,1}` of `diag(2,1)` | `linalg_test/Svd_test.cpp` `DenseOneElem` checks `abs` of a random element. `DenseNondiagTest` loads `dense_nondiag_F64` / `C128` |
| `UnitensorBlockDecompose.CasePortD2SvdOneElem` | `S[0] == abs(a)` for `a = -3.5` | `Svd.DenseOneElem` draws `uniform_(-10,0)` and checks `abs` of that draw. `-3.5` is not the baseline input |
| `ArraySvTruncate.CasePortT1KeepChi` and `DropsSmall` | `{5,3,1,0.1}` kept `{5,3,0,0}`; `{1, 0.5, 1e-12, 0.2}` | `Svd_truncate_test.cpp` loads `test_data_base/linalg/Svd_truncate/*.cytnx` |
| `ArrayDiagOperate.CasePortN1NormalizeDiag` | `{0.6, 0.8}` | No baseline normalize case publishes that pair |
| `ArrayDiagOperate.CasePortN2DiagInv` | `{0.5, -0.25}` | No baseline diag-inverse case publishes that pair |
| `LinopMatvecApply.CasePortK2DiagMatvec` | `diag(2,3)` times `{1,0}` and `{0,1}` gives `{2,0}` and `{0,3}` | No baseline matvec publishes that pair |
| `UnitensorKrylovSolve.CasePortK1LanczosGnd` and `CasePortK1bTinIsGroundEvec` | `E0 ~= 2` | `Lanczos_Gnd_test.cpp` `LanczosUt.K1Test` calls `ExcuteTest`. The numeric check is `abs(ev - Min(block)) < 1e-12` on that operator, not the literal `2` |
| `PhysicsOperatorBuild.CasePortPXPauliX`, `PY`, `PZ`, `P1`, `P1x` | Pauli `X/Y/Z`, so `X = [[0,1],[1,0]]`, `Z = diag(1,-1)` | `Physics_test.cpp` `PhysicsSpin.HalfComponents`: `S = sigma/2`, so `Sx(0,1) = 0.5` and `Sz(0,0) = 0.5`, `Sz(1,1) = -0.5` |
| `PhysicsOperatorBuild.CasePortSZNoQn`, `SP`, `SN`, `H` | `Sz = diag(1,-1)`, raising/lowering `1`, unnormalized Hadamard `[[1,1],[1,-1]]` | `PhysicsSpin.OneComponents` uses `1/sqrt(2)` on spin 1. No baseline case publishes that Hadamard |
| `UnitensorDenseOperate.CasePortPermuteAxes102Elementwise` | index map `src[i,j,k] -> got[j,i,k]` on `arange` `3x4x5` | Dense permute answers live in `test_data_base/common/BlockUniTensor/permute_ans*.cytnx`. The test recomputes the index |
| `UnitensorBlockOperate.CasePortB1PermuteSwapLabels` | swapped labels and bond dirs | Same: the numeric permute answers are the `.cytnx` files, which this test does not read |
| `UnitensorBlockOperate.CasePortB5TruncatePrefix6` | sector qnums after `chi = 6` | Block truncate baselines compare loaded tensors, not this qnum prefix |

`ArrayKronOperate.CasePortK1KronI2SzLayout` and `CasePortK1dDtype` carry the K1 label and check `ErrorCode::Dtype` only. They copy none of the Kron numbers above.

## Derived oracle

The expected buffer is computed in the test, or two calls are compared.

| Treatment test | How the expected value is made |
|---|---|
| `ArrayExphOperate.CasePortE1ExpHDiag12` | `std::exp(-0.1)` and `std::exp(-0.2)` |
| `ArrayFillOperate.CasePortF2OnesNormal` | second `normal` call with the same seed |
| `UnitensorDenseOperate.SwapAxesMatchesHostOracle` and `TransposeReverseAxes` | `permute_nd_f64` fills the oracle |
| `UnitensorDenseOperate.CasePortPermuteAxes102Elementwise` | index formula over `src` |
| `UnitensorDenseOperate.CasePortN1wNormalizeDiag` | `1/sqrt(2)` computed in the test. Baseline `1/sqrt(2)` belongs to `PhysicsSpin.OneComponents`, a different operator |
| `ArrayQrOperate.ReconstructF64`, `ArrayGesvdOperate.ReconstructF64` | `Q*R` or `U*S*VT` rebuilt in the test and compared to `A` |
| `KernelDenseLapack.QrF64Reconstruct`, `GesvdF64Recon`, `GesddF64Recon` | same reconstruction |
| `UnitensorPairContract.ChainLeftAssocMatchesManualFold` | the test folds the chain by hand |
| `KernelHostNativePermute.Rank2SwapAxes` | a handwritten transpose of the input buffer |

`ArrayDetOperate.TwoByTwo` expects `-2` for `[[1,2],[3,4]]`. The CPU `Det_test.cpp` does not publish `-2`. The same matrix and `-2` are in `gpu/linalg_test/CuLibraryHandle_test.cpp`, and the treatment comment does not name that file, so this test is not counted as qualified. `KernelDenseLapack.DetF64TwoByTwo` is the same case.

## Not a cross-port

These tests have no baseline numeric vector to copy. They check an error code, a shape, a dtype, an empty buffer, or a routing tag. They are not qualified, and they are not the wrong-fixture list above.

- Matmul: `ZeroExtentInnerDim`, `ZeroExtentEmptyRows`, `ExtentMismatch`
- Gemm `RejectComplex`; det has no second test; inv `SingularInvalid`
- Kron layout and dtype rejects; expH `CasePortE1dDtype`; fill `CasePortF1Eye2` is the definition of `eye` (`{1,0,0,1}`) with no baseline eye-value vector, and `CasePortF2dDtype` checks that a `Float32` reject leaves `{4,5,6}` and `{7,8,9,10}` untouched
- Pair: `NoCommonLabelInvalidNotExtent`, `MultiLabelPairContractsBoth`, `CasePortD1DiagInvContract`, `CasePortD2Rank0Item`, `ChainRejectsSingleton`
- Dense tests other than the two qualified-style numeric ports and the derived permute/normalize cases: identity axes, duplicate axes, meta, from-buffer, relabel, rowrank, reshape, combine, transpose, dagger, conj, mul-scalar, add, diag expand, `CasePortL1CloneAndPutBlock` (round-trip of `{1,2,3}`), `TruncateStubInvalid`
- Block tests other than F2 and B3: init, put/get, oob, label reject, `B1b`, `B2`, `B2b`, `B3b`, `B4`, `B4b`, `B5b`
- Fermion tests other than F1: init, transpose labels, label reject, `S0`, `S1`, `S2`, `G1`, `P1`
- Decompose `EighNonSquareExtent`, `SvdNbytesMismatchExtent`
- Identity, bond, symmetry, negotiate, arena, block-layout byte counts, fastpath table, host-permute identity and duplicate-axes
- Integration: `IG1` checks Pauli meta only, `IG2` checks labels `a,b,d` and does not check `utdnAns`, `IGItebd` is a mount smoke test

## Counts

| Bucket | Tests |
|---|---|
| Qualified | 12 |
| Wrong fixture | 30 tests named in the table, plus `CasePortK1KronI2SzLayout` and `CasePortK1dDtype` |
| Derived oracle | 13 named tests. `CasePortE1ExpHDiag12` and `CasePortPermuteAxes102Elementwise` are also in the wrong-fixture table |
| Not a cross-port | the remaining tests under `test/` |

Twelve qualified tests out of the full `TEST()` set. A later draft can port the baseline numbers listed in the wrong-fixture table. This sweep does not edit those tests.
