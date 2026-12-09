# Record 011: Treatment RG Slice-2 Linalg Re-Audit

## 0. Scope

Independent re-audit of the working tree after record_010. record_010 is not rewritten. This pass covers the new modeling operators (InvM, Lstsq, Eig, Eigh, SVD, Gesvd, QR), the repaired fastpath and memory-host contracts, and the vendor-isolation configure check. Standards are the record_009 A-F axes, the six 0.0-1.0 metrics, and P0/P1/P2. Comparison baseline is record_010 (0.87 / 0.90 / 0.82 / 0.84 / 0.85 / 0.86).

No file under proto/, impl/, or test/ was edited. No contract was set to AUTHORIZED. Recounted here: 17 .prg, 68 .rg, 68 .trg. Every state is DRAFT and every human_audit is PENDING. source_digest matches the .rg target_node on 68/68 (record_010 was 58/61). Twenty-one .trg files have edges; forty-seven are empty. New operator .cpp files include only the two endpoint connectors. array_svd_operate.cpp also includes same-plane array_sv_truncate.hpp. No modeling file includes impl/kernel_backend/, impl/memory_layout/, or impl/planner/. Vendor trees do not include each other. MKL and cuBLAS stay unlinked skeletons. O2a and O2b are unchanged. CMake configure runs test/packaging/vendor_blas_resolve/vendor_isolation_check.sh and printed VENDOR_ISOLATION_OK.

## 1. What moved

| Area | record_010 | This tree |
|---|---|---|
| Sites | 61 | 68 (seven new modeling operators) |
| Digests | 58/61 | 68/68 |
| op_fastpath_execute.trg | empty | seven edges, lines stale vs current .cpp |
| memory_host | one PORT | edge_host_to_pool and edge_host_to_lease; lease call spanned |
| modeling_graph_compose | Matmul include only | barrel of twelve operator headers; five edges, lines stale |
| Tests | 15/15 | 32/32 across 13 add_test binaries |

Parent [[intra_plane_edges]] still name kernel.dense.blas, kernel.dense.lapack, and kernel.host.native while those site rows live on child vendor PLANE_PRG files with empty edge tables. Subplane directories still encode vendor product names under the same @P_kernel_backend.

## 2. A-F

### A. Macroscopic orthogonality

Closed on the new operators. Each new .cpp includes its own header plus conn_modeling_planner and conn_modeling_backend. SVD adds the same-plane truncate header. Configure-time vendor isolation rejects OpenBLAS sources that include MKL or cuBLAS headers, and rejects the stub trees that include OpenBLAS or LAPACKE headers. It does not scan project-relative includes between vendor directories; those directories still do not include each other.

### B. Contract honesty

Digests are current. New operator spans that were checked land on the call: array_eig_operate.cpp line 46 is adapt_forward_cold and line 65 is adapt_forward_hot, matching e001 and e002. A line scan of every nonempty .trg found 37 edges whose callee token appears within three lines of caller_line, and 14 that do not. The misses cluster on op_fastpath_execute (all seven: e001 says line 22 det_f64, the return is lines 25-26), modeling_graph_compose (four of five: line 9 is an include, line 19 is wire_qr while the edge says pair_compose), planner_pipeline_compose (two shifted lines), and one connector protocol_adapt_forward edge whose line is a closing brace. The fastpath and compose indexes were not rebuilt when the bodies grew. That is index rot, not a missing edge.

### C. Census and ports

memory_host_allocate.rg now whitelists layout_format_contract, arena_workspace_pool, and arena_lease_issue, matching the two new PORT rows. The .trg spans issue_lease only. The pool header is a type argument of that call, so the missing pool span is acceptable. The parent/child split from record_010 is unchanged: the bond exists, the site row does not sit on the same .prg as the edge.

### D. Executable surface

Pixi preset openblas-cpu, vendor OpenBLAS, configure plus build. Linked sources were not newer than the test binaries; ninja reported no work. All 13 add_test binaries passed: Matmul 10, Gemm 2, Det 1, pair 1, SV truncate 1, kernel_dense_lapack 8, InvM 2, Lstsq 1, Eig 1, Eigh 1, SVD 2, Gesvd 1, QR 1. Total 32/32. Lapack and the new operators use numeric EXPECT_NEAR or EXPECT_DOUBLE_EQ, not empty shells. Eig checks eigenvalues 1 and 2 on diag(1, 2). Lapack checks det -2, a 2x2 inverse, and a QR reconstruction.

### E. Mirror and dummy

The seven new operator sites have real gtest files. kernel_dense_lapack is no longer dummy-only. Twelve executable .cpp sites still have only DUMMY.md (the five connector protocol .cpp files, backend_dispatch_compose, op_fastpath_execute, plan_schedule_bind, kernel_dense_blas, kernel_host_native, memory_layout_compose, planner_pipeline_compose). array_gemm_operate still has both a real test and a leftover DUMMY.md.

### F. RBAC

No AUTHORIZED stamp. No proto/ write from this audit. Residual span rot is a DRAFT defect, not a privilege escalation.

## 3. Findings

P0: none. No compiling Domain-to-Domain include. No forged AUTHORIZED.

P1:

1. op_fastpath_execute.trg has seven edges, and none of the caller_line values contain the named callee. The Det return det_f64 is three lines below e001. The Gemm and HostNative calls are similarly shifted because InvM and later op kinds were inserted above the old Gemm block. The interface name kernel::execute matches the function. The index does not.
2. modeling_graph_compose.hpp now wires twelve operators. Its .trg still has five edges, and four of those lines are includes or a different wire_* function. Invm, QR, Gesvd, SVD, Eigh, Eig, and Lstsq have no edge. Digest of the header matches, so the digest was refreshed without the spans.

P2:

1. Parent kernel PORT rows and child vendor site rows remain on different .prg files. Child [[intra_plane_edges]] stay empty.
2. vendor_openblas, vendor_mkl, and vendor_cublas still encode product names. plane_id stays @P_kernel_backend.
3. Twelve executable .cpp sites still ship only DUMMY.md. Gemm keeps an extra DUMMY.md beside a real test.
4. array_pair_compose and array_sv_truncate still include another site from a header and still have empty .trg files. Both have numeric tests.
5. MKL and cuBLAS remain unlinked skeletons. Intentional.
6. Two planner_pipeline_compose edges and one connector edge are off the current call line. Smaller than the fastpath and compose clusters.
7. Vendor isolation scans SDK header names only. O2a and O2b remain text scans of include strings.

## 4. Scores

| Metric | record_010 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.87 | 0.88 | 68/68 digests and real spans on the new operators. Fastpath and compose spans are stale, so the gain stays small. |
| Draft Iteration Autonomy | 0.90 | 0.91 | 32 numeric gtests pass under Pixi. The tree stays DRAFT. |
| Boundary Trip Precision | 0.82 | 0.84 | O2a/O2b unchanged. Configure now fails if a vendor tree includes another vendor SDK header. |
| Mirror and Dummy Compliance | 0.84 | 0.87 | Seven new operators and lapack have real tests. Twelve dummy-only .cpp sites remain. |
| Skill Dispatch and Schema Hit Rate | 0.85 | 0.86 | Host PORTs and whitelists match. Parent/child census split and technology-named subplane dirs remain. |
| Tier 0 Audit and Reopen Friction | 0.86 | 0.88 | Digests are handoff-clean. A reviewer still has to rebuild fastpath and compose spans before freeze. |

No metric rose because the operator count rose. Trip moved only because the vendor SDK scan is a configure gate. Drift stayed near record_010 because the two previously empty indexes are now wrong rather than absent.

## 5. Handoff

Do not stamp AUTHORIZED. Before the next Tier 0 review, rebuild op_fastpath_execute.trg and modeling_graph_compose.trg against the current line numbers, and span the seven unindexed wire_* calls. The parent/child PORT census can stay a P2 until a later census pass. This record does not change numerical kernels.
