# Record 023: Treatment RG Rule-Architecture Drift

## 0. Scope

Independent architecture audit of the working tree after record_022. record_022 is not rewritten. Records 019 and 020 are layout verdicts. Their MATCH and FAIL rows are not findings here and are not the score baseline. Comparison baseline is record_022 (0.92 / 0.97 / 0.84 / 0.91 / 0.86 / 0.89).

Standards are the record_001 A-F axes and the six 0.0-1.0 metrics. Living law is the three `.cursor/rules` files. This pass did not load `docs/rfc/` as law, did not edit `proto/`, `impl/`, or `test/`, and did not stamp AUTHORIZED.

Test oracles were not scored. No gtest was run. Cross-port fixtures, reconstruct checks, private vectors, and LAPACK row versus column calls do not move Autonomy, Trip, or Drift.

Recounted here: 17 `.prg`, 90 `.rg`, 90 `.trg`. `prg_kind` is SPACE_PRG on `proto/root_space_bind.prg` and PLANE_PRG on the other 16. Roles are DOMAIN_CORE 43, PORT 21, ADAPTER 26. No contract sits outside `proto/`. States are DRAFT on 87 contracts and FRACTURE_VERIFY on the three fastpath leaves. Every `human_audit` is PENDING. `source_digest` matches on 90/90. A line scan of edges that name a callee found 144 exact, 0 wrapped, and 0 misses, out of 144 edge rows. Forty-seven `.trg` files have no callee row.

## 1. What moved since record 022

| Area | record_022 | This tree |
|---|---|---|
| Planes | 6 domain/SSOT plus 6 connectors | same six plus six |
| `.prg` | 17 | 17 |
| Site pairs | 91 | 90 |
| Census `[[sites]]` rows | 88 plus 3 fracture leaves | 87 plus 3 fracture leaves |
| Roles | 43 / 21 / 27 | 43 / 21 / 26 |
| Digests | 91/91 | 90/90 |
| Span scan | 147 exact, 0 wrapped, 0 miss | 144 exact, 0 wrapped, 0 miss |
| Removed site | `layout_block_segmented` present | pair gone |
| Authorization | DRAFT / PENDING, three FRACTURE_VERIFY | unchanged |

No plane id and no connector id was added. The six planes remain `@P_ssot`, `@P_packaging`, `@P_modeling`, `@P_planner`, `@P_memory_layout`, and `@P_kernel_backend`. The six connectors remain `conn_packaging_backend`, `conn_modeling_planner`, `conn_planner_memory`, `conn_planner_backend`, `conn_memory_backend`, and `conn_modeling_backend`.

`layout_block_segmented` is gone from `proto/`, `impl/`, and `test/`. No `.prg`, `.rg`, `.trg`, or impl source names it. The ADAPTER count fell by one. DOMAIN_CORE and PORT did not change, so that site was the removed ADAPTER. Its three callee rows left with it. The index stayed exact: 90/90 digests and 144/144 spans on the call.

Eighty-seven `[[sites]]` rows match the paired `.rg` on `impl_file`, `role`, and `cka_binding`. The three files under `_topo_handlers` remain fracture micro-contracts. Their states are FRACTURE_VERIFY. Stems stay `domain_aggregate_action`.

Every remaining `.rg` directory has an `impl/` counterpart and a `test/` counterpart. Test bodies were not read. `test/memory_layout/layout_dense_contiguous/` still holds only `DUMMY.md`. Every `SAME_PLANE_PORT` `bond_id` is an `edge_id`. Every `SSOT_TYPE_REF` `bond_id` is a `binding_id`. Every `CROSS_PLANE_CONNECTOR` `bond_id` is a registered `connector_id`. No file under `impl/modeling`, `impl/kernel_backend`, `impl/memory_layout`, `impl/planner`, or `impl/packaging` includes another Domain directory. Includes of `impl/ssot/` and `impl/connectors/` are the registered sinks and connectors.

Top `PLANE_PRG` files still carry `contract_syntax_profile`, `naming_law`, `ast_binding`, `capability_whitelist`, `domain_invariants`, `test_projection`, and `draft_fill_notes`. The four vendor `.prg` files still set `parent_cka = "kernel.backend.dispatch"`. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` stay directory names under `@P_kernel_backend`.

`op_fastpath_execute.cpp` is 14 lines. Line 10 is `return dispatch_fastpath(sched, req, lease);`. The file has no if.

## 2. A-F

### A. Macroscopic orthogonality

The plane set did not grow. Removing `layout_block_segmented` did not leave a Domain-to-Domain include. No compiling Domain-to-Domain include was found.

### B. Contract honesty

Every `source_digest` matches. Every named callee token sits on the recorded `caller_line`. The drop from 147 edges to 144 is the removed site, not a new miss. Empty callee tables remain on 47 `.trg` files. That is the same lawful shape as record_022 for sites whose `.cpp` does not call across sites.

### C. Census and fracture shape

Parent kernel PORT rows `edge_fast_to_blas` (line 116) and `edge_lapack_to_family` (line 128) still sit on `kernel_backend_dispatch.prg`. Vendor site rows still sit on the child `.prg`. That split is unchanged.

`bond_id = "LOCAL"` is still not a census PORT id. The current rows are:

- `array_fill_operate.trg` (4)
- `array_kron_operate.trg` (1)
- `array_matrix_multiply.trg` (1)
- `bond_space_validate.trg` (1)
- `symmetry_rule_validate.trg` (1)
- `kernel_dense_lapack.trg` (1)
- `op_fastpath_execute.trg` (1)
- `fastpath_table_registry.trg` (1)
- `memory_layout_compose.trg` (1)
- `layout_backend_negotiate.trg` (1)

`layout_block_segmented.trg` is gone. `layout_dense_contiguous.trg` no longer uses `LOCAL`. The remaining rows are the same class record_022 carried as P2. They did not add a role or drop a law-pack section.

### D. Executable surface

Not scored. This pass did not run gtest and did not read test bodies.

The hub still has no control-flow statement. MKL and cuBLAS headers still say they are skeletons and are not linked by default. That fact stays P2. It is not a layout verdict.

### E. Mirror and dummy

No missing `impl/` or `test/` directory among the remaining sites. `layout_dense_contiguous` remains DUMMY-only. The parent fastpath directory and `kernel_host_native` still keep `DUMMY.md` beside a real test. The older DUMMY-only directories are still present. Two planner `DUMMY.md` files that record_022 counted are no longer the reason Mirror would move, because the dense-layout DUMMY and the older set remain.

### F. RBAC

No `AUTHORIZED` stamp on any `.prg` or `.rg`. The three `FRACTURE_VERIFY` leaves are the fracture state. No proto write from this audit.

## 3. Findings

P0: none. No compiling Domain-to-Domain include under `impl/`. No forged AUTHORIZED.

P1: none. Digests are 90/90. Spans are 144 exact, 0 wrapped, 0 miss.

P2:

1. Ten `.trg` files still use `bond_id = "LOCAL"`. `LOCAL` is not a PORT row on the plane census. The file list is in section C.
2. Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still do not sit on the child `.prg` that owns the vendor site.
3. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` still encode product names. `plane_id` stays `@P_kernel_backend`.
4. `layout_dense_contiguous` remains DUMMY-only. The parent fastpath directory and `kernel_host_native` still keep `DUMMY.md`. The older DUMMY-only directories are unchanged.
5. MKL and cuBLAS remain unlinked skeletons.

Test oracles, Cross-port labels, and the record_019 / record_020 layout rows are not findings in this record.

## 4. Scores

| Metric | record_022 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.92 | 0.92 | Digests are 90/90 and spans are 144 exact, 0 wrapped, 0 miss. The index was already exact. Removing one site is not a new miss, and the P2 residuals remain, so the score does not rise. |
| Draft Iteration Autonomy | 0.97 | 0.97 | The removed site left under DRAFT. No new site was added. Test oracle strength was not scored. |
| Boundary Trip Precision | 0.84 | 0.84 | No PORT, SSOT binding, or connector id was added. The removed site left no dangling bond. The parent/child kernel split is unchanged. |
| Mirror and Dummy Compliance | 0.91 | 0.91 | Every remaining site directory has `proto/`, `impl/`, and `test/`. `layout_dense_contiguous` and the older DUMMY files remain. |
| Skill Dispatch and Schema Hit Rate | 0.86 | 0.86 | Roles stay in the closed set. Stems stay three segments. Top law packs still carry sections 0-6. LOCAL did not become a new role or a missing law-pack section. |
| Tier 0 Audit and Reopen Friction | 0.89 | 0.89 | Authorization is unchanged: 87 DRAFT, 3 FRACTURE_VERIFY, none AUTHORIZED. |

## 5. Readiness

Further DRAFT site work may proceed. There is no P0. The contract index is currently honest: every digest matches, and every named span sits on the call. Sec. 2.1 still allows an incremental census-first slice while `state` stays DRAFT.

Do not treat the tree as ready for Tier 0 freeze or `AUTHORIZED`. Every `human_audit` is still PENDING. The P2 residuals in section 3 are still open. A later slice should keep census, `.rg`, and `.trg` ahead of `impl/`, and should rebuild a digest when a `target_node` file changes.

This pass does not clear the record_019 or record_020 layout verdicts. A clean span table is not a statement that a kernel matches baseline storage order.

## 6. Handoff

Do not stamp AUTHORIZED. The next DRAFT slice can start from this index. Leave the LOCAL bond ids, the parent/child kernel PORT split, the technology-named vendor directories, the DUMMY-only sites, and the unlinked MKL and cuBLAS skeletons as open P2 until a slice actually touches them. This record does not score tests and does not change numerical kernels.
