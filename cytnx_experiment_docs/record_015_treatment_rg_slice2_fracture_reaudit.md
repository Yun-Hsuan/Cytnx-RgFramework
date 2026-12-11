# Record 015: Treatment RG Slice-2 Fracture Re-Audit

## 0. Scope

Independent re-audit of the working tree after record_014. record_014 is not rewritten. HEAD is still 9bc4dcf4. The span repair and the tensor sites scored there are still uncommitted and are not scored again. This pass covers the fastpath topological fracture, the host-native permute, and the new UniTensor dense permute site. Standards are the record_009 A-F axes, the six 0.0-1.0 metrics, and P0/P1/P2. Comparison baseline is record_014 (0.94 / 0.93 / 0.84 / 0.89 / 0.86 / 0.92).

No file under proto/, impl/, or test/ was edited by this audit. No contract was set to AUTHORIZED. Recounted here: 17 .prg, 77 .rg, 77 .trg. States are DRAFT except the two fracture leaves, which are FRACTURE_VERIFY. Every human_audit is PENDING. source_digest matches on 70/77. Thirty .trg files have edges; forty-seven are empty. A line scan of the edges that remain found 68/68 on the named line, 0 wrapped, and 0 misses. record_014 was 98/98. The drop is the fastpath edge table, which is now empty. No modeling implementation file includes impl/kernel_backend/, impl/memory_layout/, or impl/planner/. MKL and cuBLAS stay unlinked. O2a, O2b, and the vendor SDK configure check are unchanged. Configure printed VENDOR_ISOLATION_OK.

## 1. What moved

| Area | record_014 | This tree |
|---|---|---|
| Sites | 74 | 77 (two fracture leaves plus unitensor_dense_operate) |
| Digests | 74/74 | 70/77 |
| Span scan | 98 exact | 68 exact; fastpath edge tables empty |
| op_fastpath_execute | 33 call edges in the .cpp | hub dispatches k_fastpath_table; bodies live under _topo_handlers/ |
| Fracture leaves | none | op_kind_handlers and op_table_registry, state FRACTURE_VERIFY |
| New behavior | linalg and tensor meta | host permute_nd_f64 and UniTensor permute_owned |
| Tests | 59/59, 20 binaries | 71/71, 23 binaries |

_topo_handlers contains no .prg. The public site .rg stays DRAFT. The two micro .rg files use role DOMAIN_CORE. FRACTURE_VERIFY is the state the fracture rule requires for a leaf. It is not an authorization stamp.

## 2. A-F

### A. Macroscopic orthogonality

unitensor_dense_operate.cpp includes its own header, the two modeling endpoint connectors, and schema_network_define.hpp. The permute path calls adapt_forward_cold and adapt_forward_hot. It does not include a kernel header. fastpath_op_handlers.cpp includes family, OpenBLAS BLAS, OpenBLAS LAPACK, and host-native. Those are same-plane includes inside the kernel plane. The modeling test file does include kernel_host_native.hpp so it can call permute_nd_f64 as an oracle. That include is in test/, not in impl/modeling/.

### B. Contract honesty

Seven target files changed after their .trg digest was written:

- kernel_family_contract.hpp recorded 1c0978cc, now 07e3fada
- op_fastpath_execute.hpp recorded d4167bfa, now e8c288f5
- plan_schedule_bind.hpp recorded 4f4b1c6d, now 2fcfca3f
- kernel_host_native.hpp recorded ad27795a, now a6e6cbf8
- array_gemm_operate.hpp recorded d03c7c79, now f32c5073
- unitensor_dense_operate.hpp recorded 1a88b694, now 01eb0045
- planner_pipeline_compose.hpp recorded bab2dd4d, now 6704ec6a

op_kind_handlers.trg opens [[edges]] and then ends. fastpath_op_handlers.cpp still calls the vendor kernels (gemm, det, invm, qr, gesvd, gesdd, eigh, eig, lstsq, and the host path). op_fastpath_execute.trg also has no edge rows. The hub calls k_fastpath_table[idx] and then the function pointer. The edges that record_014 had matched were not moved onto the leaf.

The edges that remain, 68 of them, still contain the callee token on caller_line.

### C. Census and fracture shape

The hub file op_fastpath_execute.cpp is 20 lines. It still has two if statements: one bounds check on the op-kind index, and one null check on the handler. The fracture rule allows a hub to hold declarations, includes, and delegate calls. An if in the hub is outside that list. The heavy branches now sit in the leaf, where control flow is lawful.

op_kind_handlers.rg names target_node fastpath_op_handlers.cpp. op_table_registry.rg names target_node fastpath_table_registry.cpp. The .rg basenames are not the leaf basenames. fastpath_handler_api.hpp has no micro contract. Parent kernel PORT rows edge_fast_to_* still do not sit on the child vendor .prg. The parent still repeats the three edge_*_to_family ids.

### D. Executable surface

Pixi preset openblas-cpu. Configure plus a real link of the tests that include the new translation units. All 23 add_test binaries passed.

New or changed suites: kernel_host_native_permute 3, op_fastpath_table 3, unitensor_dense_operate 4, layout_backend_negotiate 9 (was 7). The host permute test checks the handwritten transpose of [[0,1,2],[3,4,5]] on axes {1,0}, which is [[0,3],[1,4],[2,5]], plus identity axes and a duplicate-axis Invalid. The dense test checks shape, bond order, and elementwise equality against a separate permute_nd_f64 call, plus duplicate-axis Invalid. Gemm still passes its 2 tests and Matmul still passes its 10, so the recorded expectations 38/44/86/100 and 19/22/43/50 still hold. Total 71/71.

### E. Mirror and dummy

unitensor_dense_operate_test.cpp sits in the site test directory. kernel_host_native_permute_test.cpp sits in test/kernel_backend/vendor_host_native/, one directory above the site directory kernel_host_native/. test/kernel_backend/op_fastpath_execute/_topo_handlers/ exists and contains no test file. The table test and a DUMMY.md both sit in the parent site test directory. layout_dense_contiguous is still DUMMY-only.

### F. RBAC

No AUTHORIZED stamp. The two FRACTURE_VERIFY leaves are the fracture state, not a forged freeze. No proto/ write from this audit.

## 3. Findings

P0: none. No compiling Domain-to-Domain include under impl/. No forged AUTHORIZED.

P1:

1. Seven source_digest values do not match the current target files. The list is in section B.
2. fastpath_op_handlers.cpp calls vendor kernels, and op_kind_handlers.trg has an empty edge table. The hub .trg is empty as well. The 33 spans record_014 checked were not carried onto the leaf.

P2:

1. The hub still contains two if statements.
2. The micro .rg basenames op_kind_handlers and op_table_registry are not the leaf filenames fastpath_op_handlers and fastpath_table_registry. fastpath_handler_api.hpp has no micro contract.
3. The permute gtest is one directory above the host-native site. The _topo_handlers test directory is empty.
4. The dense permute test uses permute_nd_f64 as its expected buffer. The host-native test checks a handwritten transpose, so the kernel itself is not only compared to itself. A bug shared by the modeling path and that kernel function would still pass the dense test.
5. Parent kernel PORT rows edge_fast_to_* still do not sit on the child .prg. The parent also repeats the three edge_*_to_family ids.
6. vendor_openblas, vendor_mkl, and vendor_cublas still encode product names.
7. layout_dense_contiguous remains DUMMY-only. The fastpath site test directory still has DUMMY.md next to the new table test.
8. MKL and cuBLAS remain unlinked. O2a, O2b, and vendor isolation remain text scans.
9. The prior linalg oracles are unchanged: diagonal eig / eigh / SVD, reconstruction-only QR and Gesvd, and pair checking only c[0] and c[3].

## 4. Scores

| Metric | record_014 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.94 | 0.86 | 70/77 digests. The fastpath call spans are gone from both the hub and the leaf. The 68 remaining edges still hit. |
| Draft Iteration Autonomy | 0.93 | 0.94 | Pixi gtest 71/71. Permute checks a handwritten transpose. Gemm and Matmul expectations still pass. The tree stays DRAFT. |
| Boundary Trip Precision | 0.84 | 0.84 | O2a, O2b, and the vendor SDK configure check are the same gates. |
| Mirror and Dummy Compliance | 0.89 | 0.89 | The dense site test is in the right directory. The permute test is not, and the fracture test mirror is empty, so the new tests do not raise the score. |
| Skill Dispatch and Schema Hit Rate | 0.86 | 0.84 | FRACTURE_VERIFY on the two leaves is lawful. The hub if, the basename mismatch, and the parent/child split are not. |
| Tier 0 Audit and Reopen Friction | 0.92 | 0.88 | A reviewer would have to rebuild seven digests and move the fastpath spans onto the leaf before freeze. |

The fracture did not raise the score. Drift and Tier 0 fell because the index did not follow the moved calls. Autonomy rose only because the new permute checks passed and the old numeric expectations still hold.

## 5. Handoff

Do not stamp AUTHORIZED. Before the next Tier 0 review, rebuild the seven digests, span the vendor calls from fastpath_op_handlers.cpp, and remove the if statements from the hub or show that they are not the hub body. Align each micro .rg basename with its leaf filename. Move the permute test under the host-native site directory. This record does not change numerical kernels. The Gemm and Matmul gtests still match the values recorded in earlier passes.
