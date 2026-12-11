# Record 013: Treatment RG Slice-2 Tensor-Site Re-Audit

## 0. Scope

Independent re-audit of the working tree after record_012. record_012 is not rewritten. HEAD is still 9bc4dcf4. The span repair scored there is still uncommitted and is not scored again. This pass covers the new SSOT tensor types, the block-layout site, and the bond / symmetry / UniTensor / Pauli sites. Standards are the record_009 A-F axes, the six 0.0-1.0 metrics, and P0/P1/P2. Comparison baseline is record_012 (0.92 / 0.91 / 0.84 / 0.87 / 0.86 / 0.91).

No file under proto/, impl/, or test/ was edited by this audit. No contract was set to AUTHORIZED. Recounted here: 17 .prg, 74 .rg, 74 .trg. Every state is DRAFT and every human_audit is PENDING. source_digest matches the .rg target_node on 74/74. Thirty .trg files have edges; forty-four are empty. A line scan found 94 edges on the named line, 4 older edges that start one line early, and 0 misses. No modeling file includes impl/kernel_backend/, impl/memory_layout/, or impl/planner/. No memory file includes impl/modeling/. MKL and cuBLAS stay unlinked. O2a, O2b, and the vendor SDK configure check are unchanged. Configure printed VENDOR_ISOLATION_OK.

## 1. What moved

| Area | record_012 | This tree |
|---|---|---|
| Sites | 68 | 74 |
| Digests | 68/68 | 74/74 |
| Span scan | 83 exact, 4 wrapped, 0 miss | 94 exact, 4 wrapped, 0 miss |
| SSOT | prior schemas | schema_tensor_define: SymmetryKind, BondDir, BondSpec, TensorMeta |
| Memory | dense layout | layout_block_segmented includes layout_dense_contiguous |
| Modeling | linalg operators | bond_space_validate, symmetry_rule_validate, unitensor_identity_state, physics_operator_build |
| Tests | 32/32, 13 binaries | 47/47, 17 binaries |

SPACE_PRG adds bind_modeling_tensor_ssot from @P_modeling to @P_ssot. The SSOT catalog adds the tensor site and edge_tensor_to_dtype. schema_tensor_define.hpp is 36 lines of enums and structs. It has no function body. Its test mirror is DUMMY.md, which is the lawful placeholder for an inert type site.

## 2. A-F

### A. Macroscopic orthogonality

Closed on the new sites. bond, symmetry, UniTensor, and physics include SSOT headers and, where they call a neighbor, another modeling header. Each of those includes is listed on the site .rg, and the tensor includes use bond_id bind_modeling_tensor_ssot. layout_block_segmented stays inside the memory plane plus SSOT. Planner negotiate and the signature cache include schema_tensor_define under the existing planner SSOT binding. They do not include a kernel or modeling header.

### B. Contract honesty

New cross-site calls are spanned. layout_block_segmented.trg has two edges. bond and symmetry each have one. UniTensor has three. physics has one, and that edge is the init_identity call inside build_pauli. layout_dense_contiguous, layout_backend_negotiate, and plan_signature_cache each have one edge. schema_tensor_define.trg is empty. The header's only project include is schema_dtype_define.hpp, used as a field type, and edge_tensor_to_dtype exists on the catalog. That is a type reference, not a live call without a span.

The four wrapped edges are the same ones record_012 already recorded: planner-memory create_workspace, dispatch bind_schedule, dispatch execute, and matmul's call to matmul_owned. The fastpath and compose clusters stay closed.

### C. Census and ports

Parent kernel PORT rows edge_fast_to_blas, edge_fast_to_lapack, and edge_fast_to_native still do not sit on the child .prg that owns the site row. The parent still repeats edge_blas_to_family, edge_lapack_to_family, and edge_native_to_family. Vendor directory names are unchanged. The new tensor binding does not add a plane or a connector.

### D. Executable surface

Pixi preset openblas-cpu. Configure plus build. ninja reported no work because the new test binaries were already newer than the headers they compile. All 17 add_test binaries passed:

- Prior 13 binaries: 32 tests, same counts as record_012.
- unitensor_identity_state_test: 5. Checks Dense versus Invalid for qnums, illegal block diag, fermion rejection, and Pauli meta (Complex128, 2x2, row-major).
- layout_block_segmented_test: 3. Checks dense_byte_count(2,2,Float64) == 32, a two-sector sum (2*2+3*1)*8, and a diag rank-1 length of 4.
- layout_backend_negotiate_test: 7. Checks Dense/OpenBLAS/Matmul, integer HostNative, block layout, an MKL capability tag, diag tensordot, the Slice-2 vendor switch, and a cache hit.
- arena_reuse_harness_test: 1. One cold plan, eight hot calls, stable lease id and plan id, one cache compute, and matmul entries 19, 22, 43, 50.

Total 47/47. The MKL result is VendorKind::Mkl as a negotiate tag. The MKL tree is still not linked.

### E. Mirror and dummy

unitensor_identity_state and layout_block_segmented have real gtests. bond_space_validate, symmetry_rule_validate, and physics_operator_build are inline functions and their own test files are still DUMMY.md. The UniTensor test calls init_identity and build_pauli, so those three are exercised only from the outside. layout_backend_negotiate and plan_signature_cache now have real tests and still keep DUMMY.md. layout_dense_contiguous is still DUMMY-only; dense_byte_count is checked from the block test. test/planner/arena_reuse_harness/ has a gtest and no proto/ or impl/ counterpart.

### F. RBAC

No AUTHORIZED stamp. No proto/ write from this audit.

## 3. Findings

P0: none. No compiling Domain-to-Domain include. No forged AUTHORIZED.

P1: none. New includes are whitelisted. New calls have spans. Digests match.

P2:

1. Parent kernel PORT rows edge_fast_to_* still do not sit on the child .prg that owns the vendor site. The parent also repeats the three edge_*_to_family ids.
2. vendor_openblas, vendor_mkl, and vendor_cublas still encode product names. plane_id stays @P_kernel_backend.
3. bond_space_validate, symmetry_rule_validate, and physics_operator_build have inline bodies and only DUMMY.md. The UniTensor gtest reaches them indirectly.
4. test/planner/arena_reuse_harness/ is not a registered site. It includes both modeling connector headers and links cytnx_conn_modeling_planner and cytnx_conn_modeling_backend. The numeric check is real. The directory is outside the 1:1 site mirror.
5. build_pauli writes Complex128 Pauli entries into buf[8]. PauliMetaComplex128Dense2x2 does not read buf. X, Y, and Z values are untested. The assertions that do exist match the meta the function sets.
6. layout_backend_negotiate and plan_signature_cache keep a DUMMY.md next to a real test. layout_dense_contiguous remains DUMMY-only.
7. MKL and cuBLAS remain unlinked skeletons. The negotiate test's MKL tag is an enum, not a library link.
8. Four spans still start one line before the callee.
9. Vendor isolation scans SDK header names only. O2a and O2b remain text scans of include strings.
10. The prior linalg oracles are unchanged: diagonal eig / eigh / SVD, reconstruction-only QR and Gesvd, and pair checking only c[0] and c[3]. They are thin. They are not self-computed expected values.

## 4. Scores

| Metric | record_012 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.92 | 0.92 | 74/74 digests. New calls are spanned. The four old one-line lead-ins remain. No new miss cluster. |
| Draft Iteration Autonomy | 0.91 | 0.92 | Pixi gtest 47/47. The arena harness checks lease identity across a hot loop and the known matmul entries. The tree stays DRAFT. |
| Boundary Trip Precision | 0.84 | 0.84 | O2a, O2b, and the vendor SDK configure check are the same gates. |
| Mirror and Dummy Compliance | 0.87 | 0.86 | UniTensor and block layout have real tests. Three executable headers are still DUMMY-only, and the arena harness has no site mirror. |
| Skill Dispatch and Schema Hit Rate | 0.86 | 0.86 | schema_tensor_define is an inert POD behind bind_modeling_tensor_ssot and edge_tensor_to_dtype. The parent/child census split remains. |
| Tier 0 Audit and Reopen Friction | 0.91 | 0.91 | New contracts are DRAFT and digest-clean. A reviewer still has the split census, the DUMMY executable headers, and the unmirrored harness. |

New sites did not raise the score by themselves. Autonomy moved because the new harness checks a repeated hot path. Mirror moved down because executable headers and an extra test directory sit outside a dedicated test mirror.

## 5. Handoff

Do not stamp AUTHORIZED. Before freeze, give bond, symmetry, and physics their own tests or keep the indirect coverage explicit, and either register arena_reuse_harness as a test-only trace under test/e2e or drop the extra directory. Assert at least one Pauli buf entry. The parent/child PORT split is unchanged from record_012. This record does not change numerical kernels.
