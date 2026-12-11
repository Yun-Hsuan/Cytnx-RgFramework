# Record 018: Treatment RG Slice-2 Fill, Kron, and ExpH Re-Audit

## 0. Scope

Independent re-audit of the working tree after record_017. record_017 is not rewritten. HEAD is still 9bc4dcf4. This pass scores array_fill_operate, array_kron_operate, and array_exph_operate, and rechecks the krylov spans, the CMakeLists digest, and the SVD/Gesvd wraps. Standards are the record_009 A-F axes, the six 0.0-1.0 metrics, and P0/P1/P2. Comparison baseline is record_017 (0.86 / 0.96 / 0.84 / 0.91 / 0.86 / 0.89).

No file under proto/, impl/, or test/ was edited by this audit. No contract was set to AUTHORIZED. Recounted here: 17 .prg, 88 .rg, 88 .trg. States are DRAFT on 85 contracts and FRACTURE_VERIFY on the three fastpath leaves. Every human_audit is PENDING. source_digest matches on 88/88. Forty-two .trg files have edges; forty-six are empty. A line scan found 126 edges on the named line, 0 wrapped, and 2 misses, out of 128 edge rows. record_017 was 111 exact, 6 wrapped, and 0 miss, with the krylov table empty. No modeling implementation file includes impl/kernel_backend/, impl/memory_layout/, or impl/planner/. MKL and cuBLAS stay unlinked. O2a, O2b, and the vendor SDK configure check are unchanged. Configure printed VENDOR_ISOLATION_OK.

## 1. What moved

| Area | record_017 | This tree |
|---|---|---|
| Sites | 85 | 88 (fill, kron, expH) |
| Digests | 84/85 | 88/88 |
| Span scan | 111 exact, 6 wrapped, krylov empty | 126 exact, 0 wrapped, 2 krylov misses |
| CMakeLists digest | stale | matches |
| SVD / Gesvd spans | six wraps | on the call |
| Krylov | empty [[edges]] | e001 and e002 name matvec_dense_f64 |
| Tests | 123/123, 31 binaries | 138/138, 34 binaries |

The hub is still one return of dispatch_fastpath at line 10. It has no if. The three micro .rg basenames still match their leaves. FRACTURE_VERIFY remains the leaf state. fastpath_op_handlers.trg still has 34 edges, and the scan places each token on the recorded line.

## 2. A-F

### A. Macroscopic orthogonality

array_fill_operate.cpp includes its own header, cmath, and cstdint. array_kron_operate.cpp includes its own header and SSOT layout and dtype headers. array_exph_operate.cpp includes array_eigh_operate.hpp and calls eigh_owned at line 25. The parent census registers edge_exph_to_eigh. That is a same-plane call. It is not a Domain-to-Domain include. The expH .trg records eigh_owned on line 25, and the scan hits that line.

### B. Contract honesty

Every source_digest matches, including build_graph_compose CMakeLists.txt. The six SVD and Gesvd spans that record_017 found one or two lines above the call now name the call.

unitensor_krylov_solve.trg is no longer empty. e001 and e002 set mechanism to direct_call and name linop_matvec_apply::matvec_dense_f64 at lines 188 and 219. Line 188 is `LinOpMatvecResult mv = hop.matvec(hop.ctx, psi1.data(), xbytes);`. Line 219 is `mv = hop.matvec(hop.ctx, psi1.data(), xbytes);`. The token matvec_dense_f64 is not on either line, and not on the next two lines. The test is what passes matvec_dense_f64 into the function pointer. The cpp does not call that function by name.

array_fill_operate.trg records eye, ones, and normal on the lines that define those functions. array_kron_operate.trg records kron_owned on its own definition. The tokens are on those lines. Each of those rows uses bond_id LOCAL. LOCAL is not a census PORT id. The rows do not describe a cross-site call.

### C. Census and fracture shape

Parent kernel PORT rows edge_fast_to_blas (line 116), edge_fast_to_lapack, and edge_fast_to_native still do not sit on the child vendor .prg. The parent still repeats edge_lapack_to_family at line 128. The new modeling site rows and edge_exph_to_eigh sit on modeling_domain_shell.prg.

### D. Executable surface

Pixi preset openblas-cpu. Configure printed VENDOR_ISOLATION_OK and packaging gate 0.0.1. The build linked the modeling tests. ninja then reported no work. The fill, kron, and expH binaries are newer than their sources. All 34 add_test binaries passed.

Counted assertions: Matmul 10, Gemm 2, Det 1, pair 1, SV truncate 2, diag 2, lapack 8, host permute 3, fastpath table 3, InvM 2, Lstsq 1, Eig 1, Eigh 1, SVD 2, Gesvd 1, QR 1, identity 5, dense 25, pair contract 8, block operate 5, fermion 4, block decompose 6, linop 1, fill 3, kron 3, expH 2, krylov 2, bond 3, symmetry 4, physics 9, block layout 3, negotiate 9, arena 1, integration gates 4. Total 138/138.

Fill checks the handwritten eye 1, 0, 0, 1 and ones 1, 1, 1. A Float32 reject leaves the prefilled buffers {4, 5, 6} and {7, 8, 9, 10} unchanged. normal with one seed is compared to a second call with the same seed. Kron checks the handwritten product {1, 0, 0, 0, 0, -1, 0, 0, 0, 0, 1, 0, 0, 0, 0, -1}. ExpH checks exp(-0.1) and exp(-0.2) on the diagonal, and Dtype on a rejected request. The result buffers are not filled with those values before a successful call. Gemm still passes 38/44/86/100. Matmul still passes 19/22/43/50. No numerical-behavior flag.

### E. Mirror and dummy

The three new tests sit in their site directories. layout_dense_contiguous is still DUMMY-only. The parent fastpath directory and kernel_host_native still keep DUMMY.md beside a real test. The older executable .cpp sites that shipped only DUMMY.md are otherwise unchanged.

### F. RBAC

No AUTHORIZED stamp. The three FRACTURE_VERIFY leaves are the fracture state, not a forged freeze. No proto/ write from this audit.

## 3. Findings

P0: none. No compiling Domain-to-Domain include under impl/. No forged AUTHORIZED.

P1:

1. unitensor_krylov_solve.trg e001 and e002 name matvec_dense_f64 as a direct call at lines 188 and 219. Both lines call hop.matvec. The named function is not on the line. Adding the rows did not close the record_017 residual.

P2:

1. Fill and kron spans index the site's own functions and set bond_id to LOCAL. LOCAL is not a PORT row on the plane census.
2. normal is checked by calling it twice with the same seed. eye, ones, and the Kronecker product use handwritten values.
3. Parent kernel PORT rows edge_fast_to_* still do not sit on the child .prg that owns the vendor site. The parent also repeats the three edge_*_to_family ids.
4. vendor_openblas, vendor_mkl, and vendor_cublas still encode product names. plane_id stays @P_kernel_backend.
5. layout_dense_contiguous remains DUMMY-only. The parent fastpath directory and kernel_host_native still keep DUMMY.md.
6. The executable .cpp sites that already shipped only DUMMY.md are unchanged.
7. MKL and cuBLAS remain unlinked. O2a, O2b, and vendor isolation remain text scans.
8. Some dense permute cases still compare against permute_nd_f64. The prior linalg oracles are unchanged: diagonal eig / eigh / SVD, reconstruction-only QR and Gesvd, and pair checking only c[0] and c[3].

## 4. Scores

| Metric | record_017 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.86 | 0.86 | Digests are 88/88 and the six SVD/Gesvd wraps are now exact. The two krylov rows still name a function the cpp does not call, so the score does not rise. |
| Draft Iteration Autonomy | 0.96 | 0.97 | Pixi gtest 138/138. Eye, ones, the Kronecker product, and exp(-0.1)/exp(-0.2) are handwritten. Gemm and Matmul expectations still pass. The tree stays DRAFT. |
| Boundary Trip Precision | 0.84 | 0.84 | O2a, O2b, and the vendor SDK configure check are the same gates. eigh_owned uses the registered same-plane PORT. |
| Mirror and Dummy Compliance | 0.91 | 0.91 | The new tests sit in the site directories. layout_dense_contiguous and the older DUMMY.md files remain. |
| Skill Dispatch and Schema Hit Rate | 0.86 | 0.86 | The hub if stays gone and the micro basenames stay aligned. The parent/child PORT split remains. |
| Tier 0 Audit and Reopen Friction | 0.89 | 0.89 | The CMakeLists digest is closed. A reviewer still rewrites the two krylov rows so the callee token is the call on the line. |

Adding three sites, and closing the digest and the wraps, did not raise Drift. The krylov rows name a direct call that the source does not make.

## 5. Handoff

Do not stamp AUTHORIZED. Rewrite krylov e001 and e002 so the recorded callee is the hop.matvec call on lines 188 and 219, or change the source if a direct matvec_dense_f64 call is actually intended. Do not leave mechanism as direct_call while the line is a function pointer. The parent/child PORT split is unchanged. This record does not change numerical kernels. The Gemm and Matmul gtests still match the values recorded in earlier passes.
