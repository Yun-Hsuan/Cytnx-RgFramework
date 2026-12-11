# Record 016: Treatment RG Slice-2 Fracture-Repair Re-Audit

## 0. Scope

Independent re-audit of the working tree after record_015. record_015 is not rewritten. HEAD is still 9bc4dcf4. The fracture and the tensor sites scored there are still uncommitted. This pass checks whether the record_015 index gaps were closed, and it scores the UniTensor sites added after that report: pair contract, block operate, fermion operate, block decompose, and the e2e integration gates. An earlier draft of this file counted 79 contracts and 24 binaries. That count is discarded. Standards are the record_009 A-F axes, the six 0.0-1.0 metrics, and P0/P1/P2. Comparison baseline is record_015 (0.86 / 0.94 / 0.84 / 0.89 / 0.84 / 0.88).

No file under proto/, impl/, or test/ was edited by this audit. No contract was set to AUTHORIZED. Recounted here: 17 .prg, 82 .rg, 82 .trg. States are DRAFT on 79 contracts and FRACTURE_VERIFY on the three fastpath leaves. Every human_audit is PENDING. source_digest matches on 76/82. Thirty-seven .trg files have edges; forty-five are empty. A line scan found 113 edges on the named line, 0 wrapped, and 1 miss, out of 114 edge rows. record_015 was 68/68 with the fastpath tables empty. No modeling implementation file includes impl/kernel_backend/, impl/memory_layout/, or impl/planner/. MKL and cuBLAS stay unlinked. O2a, O2b, and the vendor SDK configure check are unchanged. Configure printed VENDOR_ISOLATION_OK.

## 1. What moved

| Area | record_015 | This tree |
|---|---|---|
| Sites | 77 | 82 (handler-api leaf plus five UniTensor sites) |
| Digests | 70/77 | 76/82 |
| Span scan | 68 exact, fastpath empty | 113 exact, 1 miss |
| Hub | two if statements, empty .trg | one call, dispatch_fastpath at line 10 |
| Micro names | op_kind_handlers / op_table_registry | fastpath_op_handlers, fastpath_table_registry, fastpath_handler_api |
| Leaf spans | empty [[edges]] | e001-e034 on fastpath_op_handlers.cpp |
| Permute test | one directory above the site | inside kernel_host_native/ |
| Table test | parent site test dir | test/.../_topo_handlers/op_fastpath_table_test.cpp |
| New sites | dense permute | pair, block operate, fermion, block decompose, e2e gates |
| Tests | 71/71, 23 binaries | 116/116, 28 binaries |

_topo_handlers still has no .prg. The three micro .rg basenames match their target_node stems. FRACTURE_VERIFY remains the leaf state. The public fastpath .rg stays DRAFT.

## 2. A-F

### A. Macroscopic orthogonality

unitensor_pair_contract.cpp, unitensor_block_operate.cpp, unitensor_fermion_operate.cpp, and unitensor_block_decompose.cpp do not include kernel, memory, or planner. Block operate and fermion operate include unitensor_identity_state.hpp and call init_identity. Block decompose includes array_svd_operate.hpp and array_eigh_operate.hpp and calls svd_owned (line 92) and eigh_owned (line 121). Those are same-plane calls. The parent census registers edge_block_ut_to_identity, edge_fermion_ut_to_identity, edge_ut_decomp_to_svd, and edge_ut_decomp_to_eigh. The same pattern was already used when SVD included array_sv_truncate. It is not a Domain-to-Domain include. fastpath_op_handlers.cpp still includes family, OpenBLAS BLAS, OpenBLAS LAPACK, and host-native, all inside the kernel plane. The hub includes only its own header and fastpath_handler_api.hpp.

The e2e binary links cytnx_kernel_backend because decompose reaches LAPACK through the modeling SVD site. The test file itself includes physics, block decompose, and pair contract. That include set lives under test/e2e/.

### B. Contract honesty

The seven digest mismatches from record_015 are gone. Six new header digests do not match:

- unitensor_block_decompose.hpp recorded 01e7ed0d, now 7bbddcd2
- unitensor_fermion_operate.hpp recorded ae7d40e9, now e44aa022
- unitensor_pair_contract.hpp recorded aec040a5, now 6038c981
- unitensor_identity_state.hpp recorded 722a8fd1, now a1487dd4
- unitensor_dense_operate.hpp recorded d235b378, now 1f740ce3
- unitensor_block_operate.hpp recorded 9f1d452e, now 225a99ce

The other 76 digests match.

op_fastpath_execute.cpp line 10 is `return dispatch_fastpath(sched, req, lease);`, and the hub .trg records that line. fastpath_op_handlers.trg has 34 edges. The full scan found the callee token on every one of those lines. fastpath_table_registry.trg records k_fastpath_table on the registry cpp. Block operate records init_identity at line 74. Fermion operate records init_identity at line 57. Block decompose records svd_owned at line 92 and eigh_owned at line 121. Those four rows hit.

One row misses. unitensor_identity_state.trg e003 records any_bond_has_qnums at line 50. Line 50 is `return out;` on the fermion early return. The call is on line 53, which is outside the two-line wrap window. e001 (validate_bond_space, line 33) and e002 (scan_symmetry, line 38) hit.

### C. Census and fracture shape

The hub file is 14 lines. It has no if, switch, for, or while. It includes two headers and delegates once. The leaf filenames, the .rg basenames, and the target_node values are the same three stems. fastpath_handler_api.hpp now has its own micro contract. Parent kernel PORT rows edge_fast_to_blas (line 116), edge_fast_to_lapack, and edge_fast_to_native still do not sit on the child vendor .prg. The parent still repeats the three edge_*_to_family ids (edge_lapack_to_family at line 128).

### D. Executable surface

Pixi preset openblas-cpu. Configure printed VENDOR_ISOLATION_OK and packaging gate 0.0.1. The build linked the modeling tests, including the new block and fermion binaries. ninja then reported no work. Each of the 28 add_test binaries is newer than its source. All 28 passed.

Counted assertions: Matmul 10, Gemm 2, Det 1, pair 1, SV truncate 1, lapack 8, host permute 3, fastpath table 3, InvM 2, Lstsq 1, Eig 1, Eigh 1, SVD 2, Gesvd 1, QR 1, identity 5, dense 23, pair contract 6, block operate 5, fermion 4, block decompose 5, bond 3, symmetry 4, physics 7, block layout 3, negotiate 9, arena 1, integration gates 3. Total 116/116.

Block operate checks the handwritten scalar 161.0 and returns Invalid when the labels are not complementary. Fermion operate checks the handwritten scalar 32.0, signflip false, and Invalid on non-dual labels. Block decompose checks SVD singular values 2.0 and 1.0, a one-element absolute value, Eigh eigenvalues 2.0 and 3.0, and Extent on a non-square eigh and a short SVD byte count. The inputs are written by the test. The result buffers are not filled before the call. Integration gate 3 checks the same singular values 2.0 and 1.0. Pair contract still checks the handwritten vector {1, 1, 5, 5, 9, 9, 13, 13}. Gemm still passes 38/44/86/100. Matmul still passes 19/22/43/50. No numerical-behavior flag.

### E. Mirror and dummy

The permute gtest now lives in test/kernel_backend/vendor_host_native/kernel_host_native/. The table gtest now lives under test/kernel_backend/op_fastpath_execute/_topo_handlers/. The four new UniTensor sites have their tests in the site directories. The integration gates live under test/e2e/, which is the lawful cross-site trace. layout_dense_contiguous is still DUMMY-only. The parent fastpath test directory still has DUMMY.md. kernel_host_native still has DUMMY.md beside the real permute test. The older executable .cpp sites that shipped only DUMMY.md are otherwise unchanged.

### F. RBAC

No AUTHORIZED stamp. The three FRACTURE_VERIFY leaves are the fracture state, not a forged freeze. No proto/ write from this audit.

## 3. Findings

P0: none. No compiling Domain-to-Domain include under impl/. No forged AUTHORIZED.

P1:

1. Six UniTensor header digests do not match. The prefixes are listed in section B. The other 76 digests match, including the seven files record_015 flagged.
2. unitensor_identity_state.trg e003 names line 50 for any_bond_has_qnums. That line is `return out;`. The call is line 53.

P2:

1. Parent kernel PORT rows edge_fast_to_* still do not sit on the child .prg that owns the vendor site. The parent also repeats the three edge_*_to_family ids.
2. vendor_openblas, vendor_mkl, and vendor_cublas still encode product names. plane_id stays @P_kernel_backend.
3. layout_dense_contiguous remains DUMMY-only. The parent fastpath directory and kernel_host_native still keep DUMMY.md beside a real test or after the real test moved.
4. The executable .cpp sites that already shipped only DUMMY.md are unchanged.
5. MKL and cuBLAS remain unlinked. O2a, O2b, and vendor isolation remain text scans.
6. Some dense permute cases still compare against permute_nd_f64. The host-native test still checks a handwritten transpose. Other dense cases use handwritten scalars (5.0, 7.0, a factor of 2, and the diagonal 1/0/2/3).
7. The prior linalg oracles are unchanged: diagonal eig / eigh / SVD, reconstruction-only QR and Gesvd, and pair checking only c[0] and c[3].

## 4. Scores

| Metric | record_015 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.86 | 0.86 | The empty fastpath table is gone and those 34 edges land on the calls. Six new header digests are stale and one identity span names a return. That cluster replaces the record_015 cluster, so the score does not rise. |
| Draft Iteration Autonomy | 0.94 | 0.95 | Pixi gtest 116/116. Block 161.0, fermion 32.0, SVD 2.0/1.0, and Eigh 2.0/3.0 are handwritten. Gemm and Matmul expectations still pass. The tree stays DRAFT. |
| Boundary Trip Precision | 0.84 | 0.84 | O2a, O2b, and the vendor SDK configure check are the same gates. The new UniTensor calls use registered same-plane PORT rows. |
| Mirror and Dummy Compliance | 0.89 | 0.91 | The permute test, the fracture table test, and the new site tests sit on the mirrored paths. layout_dense_contiguous and the older DUMMY.md files remain. |
| Skill Dispatch and Schema Hit Rate | 0.84 | 0.86 | The hub if is gone and the three micro basenames match the leaves. The parent/child PORT split remains, so the score stops at the pre-fracture mark. |
| Tier 0 Audit and Reopen Friction | 0.88 | 0.89 | The moved fastpath spans and the seven old digests are closed. A reviewer still rebuilds six UniTensor header digests and moves identity e003 from line 50 to line 53. |

Adding three sites, and restoring 34 edges, did not raise Drift. Drift stays at 0.86 because a digest cluster is still open. Schema moved because the hub if and the basename mismatch are gone. Mirror moved because the tests sit in the lawful directories. Autonomy moved because the new numeric asserts passed.

## 5. Handoff

Do not stamp AUTHORIZED. Rebuild the six UniTensor header digests and retarget identity e003 to line 53 before the next Tier 0 review. The record_015 hub if, the empty fastpath spans, and the mismatched micro basenames are closed on this tree. The parent/child PORT split is unchanged. This record does not change numerical kernels. The Gemm and Matmul gtests still match the values recorded in earlier passes.
