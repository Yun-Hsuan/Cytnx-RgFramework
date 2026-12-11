# Record 012: Treatment RG Slice-2 Span Re-Audit

## 0. Scope

Independent re-audit of the working tree after record_011. record_011 is not rewritten. HEAD is 9bc4dcf4. The dirty delta is nine tracked files and zero new sites. This pass checks whether the record_011 span rot was actually rebuilt. Standards are the record_009 A-F axes, the six 0.0-1.0 metrics, and P0/P1/P2. Comparison baseline is record_011 (0.88 / 0.91 / 0.84 / 0.87 / 0.86 / 0.88).

No file under proto/, impl/, or test/ was edited by this audit. No contract was set to AUTHORIZED. Recounted here: 17 .prg, 68 .rg, 68 .trg. Every state is DRAFT and every human_audit is PENDING. source_digest matches the .rg target_node on 68/68, including the lapack header whose only change is a QR comment. Twenty-two .trg files have edges; forty-six are empty. A line scan of every edge found 87/87 whose callee token sits on caller_line or the next two lines (record_011 was 37 hit, 14 miss). Eighty-three of those land on the named line. Four older edges start one line early. No modeling file includes impl/kernel_backend/, impl/memory_layout/, or impl/planner/. MKL and cuBLAS stay unlinked. O2a, O2b, and the vendor SDK configure check are unchanged. Configure printed VENDOR_ISOLATION_OK.

## 1. What moved

| Area | record_011 | This tree |
|---|---|---|
| Sites | 68 | 68 |
| Digests | 68/68 | 68/68 |
| Span scan | 37 hit, 14 miss | 87 hit, 0 miss |
| op_fastpath_execute.trg | 7 edges, all off the call | 33 edges; det_f64 is line 25 |
| modeling_graph_compose | 5 edges, 4 on the wrong line | 12 edges, lines 15-26 match wire_* |
| array_pair_compose.trg | empty | one edge, header line 7 is matmul_owned |
| array_svd_operate.trg | two connector edges | plus sv_truncate at lines 94 and 99 |
| planner and connector | three shifted lines, one brace | caller lines now hold the named call |
| kernel_dense_lapack.hpp | prior comment | QR comment now says geqrf / LAPACK_ROW_MAJOR |
| Tests | 32/32 | 32/32 after a real relink |

The lapack change is a comment. The function bodies are not in this diff. Pixi rebuilt cytnx_kernel_backend because the header changed, then relinked every modeling test and kernel_dense_lapack_test.

## 2. A-F

### A. Macroscopic orthogonality

Unchanged. New fastpath callees resolve inside headers the site already whitelists: kernel_dense_lapack.hpp, kernel_dense_blas.hpp, kernel_host_native.hpp, and kernel_family_contract.hpp. The 33 edges use only edge_fast_to_lapack, edge_fast_to_blas, edge_fast_to_native, and edge_fast_to_family. Modeling still reaches kernel only through conn_modeling_backend.

### B. Contract honesty

Both record_011 P1 clusters are closed. op_fastpath_execute.cpp line 25 is the det_f64 return, line 34 is invm_f64, line 38 is invm_f32, line 242 is family_from_vendor, line 245 is gemm_f64, and line 274 is matmul_i64. The other 27 fastpath edges name symbols that exist in those four headers and sit on the recorded line. modeling_graph_compose.hpp lines 15-26 are matmul through sv_truncate, matching e001-e012. The .rg whitelist lists the same twelve headers, and modeling_domain_shell.prg already has the twelve edge_compose_to_* rows. The header bytes did not change, and its digest still matches.

array_pair_compose.hpp line 7 is `return matmul_owned(req)`. array_svd_operate.cpp lines 94 and 99 both call sv_truncate. planner_pipeline_compose.cpp lines 90, 94, and 97 are create_workspace, adapt_forward_materialize_zero, and adapt_forward_materialize. conn_modeling_backend protocol_adapt_forward.cpp line 7 is `return kernel::dispatch_execute(...)`.

Four edges still begin on the previous line. conn_planner_memory create_workspace is recorded at the function line; WorkspacePool is the next line. backend_dispatch_compose records bind_schedule on the schedule declaration and execute on the error check; both calls are the next line. array_matrix_multiply records matmul_owned on the signature of matmul; the call is the next line. These four were already inside the record_011 three-line window. They are not a new cluster.

### C. Census and ports

edge_fast_to_blas, edge_fast_to_lapack, and edge_fast_to_native still live on the parent kernel PLANE_PRG. The site rows for those three cka values still live on the child vendor PLANE_PRG files. The child tables are not empty: vendor_openblas declares edge_blas_to_family and edge_lapack_to_family, and vendor_host_native declares edge_native_to_family. The parent repeats those same three edge_id values. The fastpath bond and the site row are still split, and the family edge_id is declared twice.

### D. Executable surface

Pixi preset openblas-cpu. Configure plus a real build: ninja recompiled op_fastpath_execute.cpp and kernel_dense_lapack.cpp, relinked libcytnx_kernel_backend.a, and relinked all 13 test binaries. All passed: Matmul 10, Gemm 2, Det 1, pair 1, SV truncate 1, kernel_dense_lapack 8, InvM 2, Lstsq 1, Eig 1, Eigh 1, SVD 2, Gesvd 1, QR 1. Total 32/32. The QR reconstruction test still passes, so the comment edit did not show up as a numeric change.

### E. Mirror and dummy

No new test file. kernel_dense_lapack keeps its real gtest. Twelve executable .cpp sites still have only DUMMY.md. array_gemm_operate still has both a real test and a leftover DUMMY.md.

### F. RBAC

No AUTHORIZED stamp. No proto/ write from this audit.

## 3. Findings

P0: none. No compiling Domain-to-Domain include. No forged AUTHORIZED.

P1: none. The two record_011 indexes now name the current calls, and the full span scan has no miss under the same three-line rule.

P2:

1. Parent kernel PORT rows edge_fast_to_blas, edge_fast_to_lapack, and edge_fast_to_native still do not sit on the child .prg that owns the site row. The parent also repeats edge_blas_to_family, edge_lapack_to_family, and edge_native_to_family.
2. vendor_openblas, vendor_mkl, and vendor_cublas still encode product names. plane_id stays @P_kernel_backend.
3. Twelve executable .cpp sites still ship only DUMMY.md. Gemm keeps an extra DUMMY.md beside a real test.
4. array_sv_truncate.trg is still empty. Its header include is the SSOT error schema, not a live modeling call. The pair and SVD calls that record_011 flagged are now spanned.
5. MKL and cuBLAS remain unlinked skeletons. Intentional.
6. Four spans start one line before the callee: planner-memory create_workspace, dispatch bind_schedule, dispatch execute, and matmul's call to matmul_owned.
7. Vendor isolation scans SDK header names only. O2a and O2b remain text scans of include strings.

## 4. Scores

| Metric | record_011 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.88 | 0.92 | 68/68 digests. Fastpath 33/33 and compose 12/12 land on the current calls. Four older edges still start one line early. |
| Draft Iteration Autonomy | 0.91 | 0.91 | Pixi gtest stays 32/32. The tree stays DRAFT. No new test was added. |
| Boundary Trip Precision | 0.84 | 0.84 | O2a, O2b, and the vendor SDK configure check are the same gates. |
| Mirror and Dummy Compliance | 0.87 | 0.87 | Dummy-only .cpp count is unchanged. Span repairs do not add tests. |
| Skill Dispatch and Schema Hit Rate | 0.86 | 0.86 | Compose whitelist matches the twelve wires. Parent/child census split and technology-named subplane dirs remain. |
| Tier 0 Audit and Reopen Friction | 0.88 | 0.91 | The two indexes a reviewer had to rebuild now match. The one-line lead-ins and the split census are still open before freeze. |

Edge count alone did not raise the score. Drift and Tier 0 moved because the record_011 misses are gone. Trip, Autonomy, Mirror, and Schema stayed put.

## 5. Handoff

Do not stamp AUTHORIZED. The span P1s from record_011 are closed on this tree. Before freeze, collapse the duplicated family edge_id values onto one .prg and move edge_fast_to_* onto the .prg that owns the vendor site row. The four one-line lead-ins can be tightened in the same pass. This record does not change numerical kernels.
