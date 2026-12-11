# Record 017: Treatment RG Slice-2 Krylov Re-Audit

## 0. Scope

Independent re-audit of the working tree after record_016. record_016 is not rewritten. HEAD is still 9bc4dcf4. This pass scores the three sites added after that report (array_diag_operate, linop_matvec_apply, unitensor_krylov_solve) and rechecks the record_016 digest and span residuals. Standards are the record_009 A-F axes, the six 0.0-1.0 metrics, and P0/P1/P2. Comparison baseline is record_016 (0.86 / 0.95 / 0.84 / 0.91 / 0.86 / 0.89).

No file under proto/, impl/, or test/ was edited by this audit. No contract was set to AUTHORIZED. Recounted here: 17 .prg, 85 .rg, 85 .trg. States are DRAFT on 82 contracts and FRACTURE_VERIFY on the three fastpath leaves. Every human_audit is PENDING. source_digest matches on 84/85. Thirty-eight .trg files have edges; forty-seven are empty. A line scan found 111 edges on the named line, 6 wrapped onto the next line or the line after that, and 0 misses, out of 117 edge rows. record_016 was 113 exact and 1 miss. No modeling implementation file includes impl/kernel_backend/, impl/memory_layout/, or impl/planner/. MKL and cuBLAS stay unlinked. O2a, O2b, and the vendor SDK configure check are unchanged. Configure printed VENDOR_ISOLATION_OK.

## 1. What moved

| Area | record_016 | This tree |
|---|---|---|
| Sites | 82 | 85 (diag, linop, krylov) |
| Digests | 76/82 | 84/85 |
| Span scan | 113 exact, 1 miss | 111 exact, 6 wrapped, 0 miss |
| Identity e003 | line 50, a return | line 53, any_bond_has_qnums |
| Six UniTensor header digests | stale | match |
| Krylov | absent | hop.matvec at lines 188 and 219, .trg edge table empty |
| Tests | 116/116, 28 binaries | 123/123, 31 binaries |

The hub is still 14 lines and still returns dispatch_fastpath at line 10. It has no if. The three micro .rg basenames still match their leaves. FRACTURE_VERIFY remains the leaf state.

## 2. A-F

### A. Macroscopic orthogonality

array_diag_operate.hpp includes only schema_error_define.hpp. linop_matvec_apply.cpp includes its own header, array_matrix_multiply.hpp, and two SSOT headers. It calls matmul_owned at line 41. unitensor_krylov_solve.hpp includes linop_matvec_apply.hpp for LinOpMatvecResult and MatvecFn. The cpp calls hop.matvec at lines 188 and 219. It does not name a linop function. The parent census registers edge_linop_to_matmul, edge_linop_to_gemm, and edge_krylov_to_linop. These are same-plane calls. They are not Domain-to-Domain includes. The .rg also whitelists edge_linop_to_gemm. The cpp does not call a gemm symbol.

### B. Contract honesty

The six UniTensor header digests from record_016 match. Identity e003 now records any_bond_has_qnums at line 53, and that line is the call.

One digest does not match. build_graph_compose records CMakeLists.txt as 289bbe01. The file hashes to e669e02b. The other 84 digests match.

fastpath_op_handlers.trg still has 34 edges, and the scan places each callee token on the recorded line. linop e001 places matmul_owned on line 41.

unitensor_krylov_solve.trg ends at an empty [[edges]] table. The two hop.matvec calls have no span. array_diag_operate.trg is also empty. That header does not call another site, so the empty table is the lawful type-only shape.

Six spans are one or two lines above the call, after the SVD and Gesvd layout edits:

- array_svd_operate.trg e001 records adapt_forward_cold at line 52. The call is line 54.
- e002 records adapt_forward_hot at line 84. The call is line 86.
- e003 records sv_truncate at line 94. The call is line 96.
- e004 records sv_truncate at line 99. The call is line 101.
- array_gesvd_operate.trg e001 records adapt_forward_cold at line 52. The call is line 53.
- e002 records adapt_forward_hot at line 84. The call is line 85.

### C. Census and fracture shape

Parent kernel PORT rows edge_fast_to_blas (line 116), edge_fast_to_lapack, and edge_fast_to_native still do not sit on the child vendor .prg. The parent still repeats edge_lapack_to_family at line 128. The new modeling edges sit on modeling_domain_shell.prg, which also owns the three new site rows.

### D. Executable surface

Pixi preset openblas-cpu. Configure printed VENDOR_ISOLATION_OK and packaging gate 0.0.1. The build linked the modeling tests. ninja then reported no work. The diag, linop, and krylov binaries are newer than their sources. All 31 add_test binaries passed.

Counted assertions: Matmul 10, Gemm 2, Det 1, pair 1, SV truncate 2, diag 2, lapack 8, host permute 3, fastpath table 3, InvM 2, Lstsq 1, Eig 1, Eigh 1, SVD 2, Gesvd 1, QR 1, identity 5, dense 23, pair contract 6, block operate 5, fermion 4, block decompose 6, linop 1, krylov 2, bond 3, symmetry 4, physics 7, block layout 3, negotiate 9, arena 1, integration gates 3. Total 123/123.

Diag checks the handwritten normalized pair 0.6 and 0.8, whose squares sum to 1, and the inverses 0.5 and -0.25. A zero entry returns Invalid. The zero is the input, not a prefilled result. Linop checks y = (2, 0) and y = (0, 3) on a diagonal matvec. Krylov checks ground energy 2.0 within 1e-8, a unit norm, and a Rayleigh quotient within 1e-7 of that energy. A second case starts from the ground vector and again expects 2.0. The Rayleigh check calls matvec_dense_f64 from the test. The expected energy is still the handwritten 2.0. Gemm still passes 38/44/86/100. Matmul still passes 19/22/43/50.

sv_truncate already zeroed entries below tol in the committed header. This pass adds sv_keep_chi, which zeros the tail past chi, and the test checks kept values 5.0 and 3.0 with the tail at 0.0. The old truncate loop was not rewritten. No numerical-behavior flag.

### E. Mirror and dummy

The three new tests sit in their site directories. layout_dense_contiguous is still DUMMY-only. The parent fastpath directory and kernel_host_native still keep DUMMY.md beside a real test. The older executable .cpp sites that shipped only DUMMY.md are otherwise unchanged.

### F. RBAC

No AUTHORIZED stamp. The three FRACTURE_VERIFY leaves are the fracture state, not a forged freeze. No proto/ write from this audit.

## 3. Findings

P0: none. No compiling Domain-to-Domain include under impl/. No forged AUTHORIZED.

P1:

1. unitensor_krylov_solve.trg has an empty edge table. lanczos_gnd_f64 calls hop.matvec at lines 188 and 219. The header includes linop_matvec_apply.hpp, and the site .rg registers edge_krylov_to_linop. The call is indirect. It is still an unspanned use of that bond.
2. build_graph_compose CMakeLists.txt digest does not match. Recorded 289bbe01, current e669e02b.

P2:

1. Six SVD and Gesvd spans name the line one or two above the call. The tokens are still inside the wrap window. They are not misses.
2. Parent kernel PORT rows edge_fast_to_* still do not sit on the child .prg that owns the vendor site. The parent also repeats the three edge_*_to_family ids.
3. vendor_openblas, vendor_mkl, and vendor_cublas still encode product names. plane_id stays @P_kernel_backend.
4. layout_dense_contiguous remains DUMMY-only. The parent fastpath directory and kernel_host_native still keep DUMMY.md.
5. The executable .cpp sites that already shipped only DUMMY.md are unchanged.
6. MKL and cuBLAS remain unlinked. O2a, O2b, and vendor isolation remain text scans.
7. Some dense permute cases still compare against permute_nd_f64. The prior linalg oracles are unchanged: diagonal eig / eigh / SVD, reconstruction-only QR and Gesvd, and pair checking only c[0] and c[3].

## 4. Scores

| Metric | record_016 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.86 | 0.86 | The six UniTensor header digests match, and identity e003 is on line 53. Krylov's two matvec calls have no span, CMakeLists.txt is stale, and six SVD/Gesvd spans are wrapped. That holds the score. |
| Draft Iteration Autonomy | 0.95 | 0.96 | Pixi gtest 123/123. Diag 0.6/0.8 and 0.5/-0.25, linop (2, 0) and (0, 3), and Lanczos energy 2.0 are handwritten. Gemm and Matmul expectations still pass. The tree stays DRAFT. |
| Boundary Trip Precision | 0.84 | 0.84 | O2a, O2b, and the vendor SDK configure check are the same gates. The new calls use registered same-plane PORT rows. |
| Mirror and Dummy Compliance | 0.91 | 0.91 | The new tests sit in the site directories. layout_dense_contiguous and the older DUMMY.md files remain. |
| Skill Dispatch and Schema Hit Rate | 0.86 | 0.86 | The hub if stays gone and the micro basenames stay aligned. The parent/child PORT split remains. |
| Tier 0 Audit and Reopen Friction | 0.89 | 0.89 | The record_016 digest cluster and the identity line are closed. A reviewer still adds the krylov spans and rebuilds the CMakeLists.txt digest. |

Adding three sites did not raise Drift. The record_016 cluster closed, and a smaller index gap opened in its place.

## 5. Handoff

Do not stamp AUTHORIZED. Span the two hop.matvec calls on edge_krylov_to_linop, and rebuild the build_graph_compose digest, before the next Tier 0 review. Move the six SVD and Gesvd caller lines onto the call. The parent/child PORT split is unchanged. This record does not change numerical kernels. The Gemm and Matmul gtests still match the values recorded in earlier passes. sv_keep_chi is a new function. The previous sv_truncate zeroing loop is the one already on HEAD.
