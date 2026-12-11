# Record 014: Treatment RG Slice-2 Residual Re-Audit

## 0. Scope

Independent re-audit of the working tree after record_013. record_013 is not rewritten. HEAD is still 9bc4dcf4. The tensor sites and the earlier span repair are still uncommitted and are not scored again. This pass checks the residuals record_013 left open: dedicated tests for bond, symmetry, and physics, the arena harness location, the leftover DUMMY files, and the four spans that started one line early. Standards are the record_009 A-F axes, the six 0.0-1.0 metrics, and P0/P1/P2. Comparison baseline is record_013 (0.92 / 0.92 / 0.84 / 0.86 / 0.86 / 0.91).

No file under proto/, impl/, or test/ was edited by this audit. No contract was set to AUTHORIZED. Recounted here: 17 .prg, 74 .rg, 74 .trg. Every state is DRAFT and every human_audit is PENDING. source_digest matches the .rg target_node on 74/74. Thirty .trg files have edges; forty-four are empty. A line scan found 98 edges on the named line, 0 wrapped, and 0 misses. record_013 was 94 exact, 4 wrapped, 0 miss. No modeling file includes impl/kernel_backend/, impl/memory_layout/, or impl/planner/. MKL and cuBLAS stay unlinked. O2a, O2b, and the vendor SDK configure check are unchanged. Configure printed VENDOR_ISOLATION_OK.

## 1. What moved

| Area | record_013 | This tree |
|---|---|---|
| Sites | 74 | 74 |
| Digests | 74/74 | 74/74 |
| Span scan | 94 exact, 4 wrapped, 0 miss | 98 exact, 0 wrapped, 0 miss |
| bond / symmetry / physics | DUMMY.md only | own gtests, registered with add_test |
| Pauli | meta only, buf unread | X checks all 8 buf slots; Y and Z check the nonzero entries |
| arena harness | test/planner/arena_reuse_harness/ | test/e2e/arena_reuse_harness_test.cpp |
| negotiate / cache | real test plus DUMMY.md | DUMMY.md deleted |
| layout_dense_contiguous | DUMMY.md | still DUMMY.md |
| Tests | 47 listed, 17 binaries | 59/59, 20 binaries |

test/e2e/ also still holds the older matmul_pixi_trace.sh. No other test directory lacks a proto counterpart.

## 2. A-F

### A. Macroscopic orthogonality

Unchanged. The new tests are test files. The arena trace includes the two modeling connector headers and links cytnx_conn_modeling_planner and cytnx_conn_modeling_backend. That include is in test/e2e, not in an impl Domain file.

### B. Contract honesty

The four wrapped edges now name the call line. array_matrix_multiply.cpp line 47 is `matmul_owned(req_in)`. backend_dispatch_compose.cpp line 13 is `bind_schedule` and line 15 is `return execute(...)`. conn_planner_memory protocol_adapt_forward.cpp line 15 constructs `memory::WorkspacePool`. The rest of the span index stayed on the callee token. Digests did not move.

### C. Census and ports

Parent kernel PORT rows edge_fast_to_blas, edge_fast_to_lapack, and edge_fast_to_native still do not sit on the child .prg that owns the site row. The parent still repeats edge_blas_to_family, edge_lapack_to_family, and edge_native_to_family. Vendor directory names are unchanged.

### D. Executable surface

Pixi preset openblas-cpu. Configure plus build. ninja reported no work: the new binaries were already newer than their sources. All 20 add_test binaries passed.

New suites: bond_space_validate 3 (dim-2 Ok, dim-0 Extent, qnums true/false), symmetry_rule_validate 4 (all None, all U1, mixed None/U1 Invalid, FermionParity), physics_operator_build 4. Pauli X reads buf[0..7] and expects the off-diagonal ones. Pauli Y expects buf[3] == -1 and buf[5] == 1. Pauli Z expects buf[0] == 1 and buf[6] == -1. The test does not write buf before the call. The other 16 binaries passed with the same counts as record_013, plus these 11 new tests. Total 59/59.

### E. Mirror and dummy

bond, symmetry, and physics now have a test file next to the header. layout_backend_negotiate and plan_signature_cache no longer keep a DUMMY.md beside the real test. The arena trace sits under test/e2e, which is the cross-site trace location. layout_dense_contiguous is still DUMMY-only; dense_byte_count is still checked from the block-layout test. The earlier executable .cpp sites that shipped only DUMMY.md (connector protocol files, dispatch, fastpath, plan_schedule_bind, dense BLAS, host native, memory compose, planner compose) are unchanged.

### F. RBAC

No AUTHORIZED stamp. No proto/ write from this audit.

## 3. Findings

P0: none. No compiling Domain-to-Domain include. No forged AUTHORIZED.

P1: none. Digests match. Every spanned callee token is on the recorded line.

P2:

1. Parent kernel PORT rows edge_fast_to_* still do not sit on the child .prg that owns the vendor site. The parent also repeats the three edge_*_to_family ids.
2. vendor_openblas, vendor_mkl, and vendor_cublas still encode product names. plane_id stays @P_kernel_backend.
3. layout_dense_contiguous remains DUMMY-only. Its byte-count function is checked from layout_block_segmented_test.
4. The executable .cpp sites listed in section E still ship only DUMMY.md.
5. MKL and cuBLAS remain unlinked skeletons. The negotiate test's MKL result is still an enum tag.
6. Vendor isolation scans SDK header names only. O2a and O2b remain text scans of include strings.
7. The prior linalg oracles are unchanged: diagonal eig / eigh / SVD, reconstruction-only QR and Gesvd, and pair checking only c[0] and c[3].

## 4. Scores

| Metric | record_013 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.92 | 0.94 | 74/74 digests. The four one-line lead-ins now sit on the call. The scan is 98/98 exact. |
| Draft Iteration Autonomy | 0.92 | 0.93 | Pixi gtest 59/59. Bond, symmetry, and Pauli buf assertions are real calls with handwritten expected values. The tree stays DRAFT. |
| Boundary Trip Precision | 0.84 | 0.84 | O2a, O2b, and the vendor SDK configure check are the same gates. |
| Mirror and Dummy Compliance | 0.86 | 0.89 | The three DUMMY executable headers now have their own tests, and the arena trace lives under test/e2e. layout_dense_contiguous and the older .cpp DUMMY set remain. |
| Skill Dispatch and Schema Hit Rate | 0.86 | 0.86 | No census edit. The parent/child split and the technology-named subplane dirs remain. |
| Tier 0 Audit and Reopen Friction | 0.91 | 0.92 | The span lead-ins, the missing dedicated tests, and the unmirrored harness are closed. The split census and layout_dense DUMMY are still open before freeze. |

Extra tests did not raise the score by themselves. Drift moved because the last four spans landed on the call. Mirror moved because those three sites and the harness now match the mirror rule that record_013 asked for. Trip and Schema stayed put.

## 5. Handoff

Do not stamp AUTHORIZED. The record_013 residuals that this pass was aimed at are closed. Before freeze, the remaining items are the parent/child PORT split, a real test or an explicit note for layout_dense_contiguous, and the older DUMMY-only .cpp sites. This record does not change numerical kernels.
