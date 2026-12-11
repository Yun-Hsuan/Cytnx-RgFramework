# Record 022: Treatment RG Rule-Architecture Drift

## 0. Scope

Independent architecture audit of the working tree after record_021. record_021 is not rewritten. Records 019 and 020 are layout verdicts. Their MATCH and FAIL rows are not findings here and are not the score baseline. Comparison baseline is record_021 (0.80 / 0.97 / 0.84 / 0.91 / 0.86 / 0.89).

Standards are the record_001 A-F axes and the six 0.0-1.0 metrics. Living law is the three `.cursor/rules` files. This pass did not load `docs/rfc/` as law, did not edit `proto/`, `impl/`, or `test/`, and did not stamp AUTHORIZED.

Test oracles were not scored. No gtest was run. Cross-port fixtures, reconstruct checks, private vectors, and LAPACK row versus column calls do not move Autonomy, Trip, or Drift.

Recounted here: 17 `.prg`, 91 `.rg`, 91 `.trg`. `prg_kind` is SPACE_PRG on `proto/root_space_bind.prg` and PLANE_PRG on the other 16. Roles are DOMAIN_CORE 43, PORT 21, ADAPTER 27. No contract sits outside `proto/`. States are DRAFT on 88 contracts and FRACTURE_VERIFY on the three fastpath leaves. Every `human_audit` is PENDING. `source_digest` matches on 91/91. A line scan of edges that name a callee found 147 exact, 0 wrapped, and 0 misses, out of 147 edge rows. Forty-seven `.trg` files have no callee row.

## 1. What moved since record 021

| Area | record_021 | This tree |
|---|---|---|
| Planes | 6 domain/SSOT plus 6 connectors | same six plus six |
| `.prg` | 17 | 17 |
| Site pairs | 91 | 91 |
| Census `[[sites]]` rows | 88 plus 3 fracture leaves | 88 plus 3 fracture leaves |
| Digests | 85/91 | 91/91 |
| Span scan | 92 exact, 21 wrapped, 34 miss, 147 edges | 147 exact, 0 wrapped, 0 miss, 147 edges |
| New sites | none in this interval | none |
| Authorization | DRAFT / PENDING, three FRACTURE_VERIFY | unchanged |

No plane id and no connector id was added. The six planes remain `@P_ssot`, `@P_packaging`, `@P_modeling`, `@P_planner`, `@P_memory_layout`, and `@P_kernel_backend`. The six connectors remain `conn_packaging_backend`, `conn_modeling_planner`, `conn_planner_memory`, `conn_planner_backend`, `conn_memory_backend`, and `conn_modeling_backend`.

The draft repaired the record_021 index. The six stale digests now match the `target_node` bytes: `build_graph_compose`, `protocol_adapt_forward` under `conn_modeling_backend`, `fastpath_op_handlers`, `physics_operator_build`, `unitensor_fermion_operate`, and `unitensor_block_operate`. `fastpath_op_handlers.trg` no longer records callee tokens off the call. `unitensor_krylov_solve.trg` names `conn_modeling_backend::stev_tridiag_f64` at line 227, which is the connector call. The five `KrylovHop::matvec` rows still hit.

Eighty-eight `[[sites]]` rows match the paired `.rg` on `impl_file`, `role`, and `cka_binding`. The three files under `_topo_handlers` are fracture micro-contracts, not missing census rows. Their states are FRACTURE_VERIFY. `fastpath_handler_api.rg` targets `fastpath_handler_api.hpp`. `fastpath_table_registry.rg` targets `fastpath_table_registry.cpp`. `fastpath_op_handlers.rg` targets `fastpath_op_handlers.cpp`. Stems stay `domain_aggregate_action`.

Every `.rg` directory has an `impl/` counterpart and a `test/` counterpart. Test bodies were not read. Every `SAME_PLANE_PORT` `bond_id` is an `edge_id` on a `PLANE_PRG`. Every `SSOT_TYPE_REF` `bond_id` is a `binding_id` on `SPACE_PRG`. Every `CROSS_PLANE_CONNECTOR` `bond_id` is a registered `connector_id`. No file under `impl/modeling`, `impl/kernel_backend`, `impl/memory_layout`, `impl/planner`, or `impl/packaging` includes another Domain directory. Includes of `impl/ssot/` and `impl/connectors/` are the registered sinks and connectors.

Top `PLANE_PRG` files still carry `contract_syntax_profile`, `naming_law`, `ast_binding`, `capability_whitelist`, `domain_invariants`, `test_projection`, and `draft_fill_notes`. The four vendor `.prg` files still set `parent_cka = "kernel.backend.dispatch"`. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` stay directory names under `@P_kernel_backend`.

`op_fastpath_execute.cpp` is 14 lines. Line 10 is `return dispatch_fastpath(sched, req, lease);`. The file has no if.

## 2. A-F

### A. Macroscopic orthogonality

The plane set did not grow. The krylov include of `protocol_adapt_forward.hpp` is the registered 1-to-1 connector `conn_modeling_backend`. No compiling Domain-to-Domain include was found.

### B. Contract honesty

Every `source_digest` matches. Every named callee token sits on the recorded `caller_line`. The record_021 wrap set and the 34 misses are closed, including the fastpath line shift and the krylov `stev_tridiag_f64` row.

Empty callee tables remain on 47 `.trg` files. That is the same lawful shape as record_021 for sites whose `.cpp` does not call across sites.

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
- `layout_dense_contiguous.trg` (1)
- `layout_block_segmented.trg` (1)
- `memory_layout_compose.trg` (1)
- `layout_backend_negotiate.trg` (2)

Record_021 already carried the fill rows as P2. The wider LOCAL set is the same class. It did not add a role or drop a law-pack section.

### D. Executable surface

Not scored. This pass did not run gtest and did not read test bodies.

The hub still has no control-flow statement. MKL and cuBLAS headers still say they are skeletons and are not linked by default. That fact stays P2. It is not a layout verdict.

### E. Mirror and dummy

No missing `impl/` or `test/` directory. `layout_dense_contiguous` remains DUMMY-only. The parent fastpath directory and `kernel_host_native` still keep `DUMMY.md` beside a real test. The older DUMMY-only directories are still present.

### F. RBAC

No `AUTHORIZED` stamp on any `.prg` or `.rg`. The three `FRACTURE_VERIFY` leaves are the fracture state. No proto write from this audit.

## 3. Findings

P0: none. No compiling Domain-to-Domain include under `impl/`. No forged AUTHORIZED.

P1: none. Digests are 91/91. Spans are 147 exact, 0 wrapped, 0 miss.

P2:

1. Twelve `.trg` files still use `bond_id = "LOCAL"`. `LOCAL` is not a PORT row on the plane census. The file list is in section C.
2. Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still do not sit on the child `.prg` that owns the vendor site.
3. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` still encode product names. `plane_id` stays `@P_kernel_backend`.
4. `layout_dense_contiguous` remains DUMMY-only. The parent fastpath directory and `kernel_host_native` still keep `DUMMY.md`. The older DUMMY-only directories are unchanged.
5. MKL and cuBLAS remain unlinked skeletons.

Test oracles, Cross-port labels, and the record_019 / record_020 layout rows are not findings in this record.

## 4. Scores

| Metric | record_021 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.80 | 0.92 | Digests rose from 85/91 to 91/91. Spans rose from 92 exact, 21 wrapped, and 34 misses to 147 exact, 0 wrapped, and 0 misses. The P2 residuals stay, so the score does not go higher. |
| Draft Iteration Autonomy | 0.97 | 0.97 | No new site. The tree stays DRAFT. Test oracle strength was not scored. |
| Boundary Trip Precision | 0.84 | 0.84 | No PORT, SSOT binding, or connector id was added or dropped. The parent/child kernel split is unchanged. |
| Mirror and Dummy Compliance | 0.91 | 0.91 | Every site directory still has `proto/`, `impl/`, and `test/`. The DUMMY set is unchanged. |
| Skill Dispatch and Schema Hit Rate | 0.86 | 0.86 | Roles stay in the closed set. Stems stay three segments. Top law packs still carry sections 0-6. LOCAL did not become a new role or a missing law-pack section. |
| Tier 0 Audit and Reopen Friction | 0.89 | 0.89 | Authorization is unchanged: 88 DRAFT, 3 FRACTURE_VERIFY, none AUTHORIZED. |

## 5. Readiness

Further DRAFT site work may proceed. There is no P0. The contract index is currently honest: every digest matches, and every named span sits on the call. Sec. 2.1 still allows an incremental census-first slice while `state` stays DRAFT.

Do not treat the tree as ready for Tier 0 freeze or `AUTHORIZED`. Every `human_audit` is still PENDING. The P2 residuals in section 3 are still open. A later slice should keep census, `.rg`, and `.trg` ahead of `impl/`, and should rebuild a digest when a `target_node` file changes.

This pass does not clear the record_019 or record_020 layout verdicts. A clean span table is not a statement that a kernel matches baseline storage order.

## 6. Handoff

Do not stamp AUTHORIZED. The next DRAFT slice can start from this index. Leave the LOCAL bond ids, the parent/child kernel PORT split, the technology-named vendor directories, the DUMMY-only sites, and the unlinked MKL and cuBLAS skeletons as open P2 until a slice actually touches them. This record does not score tests and does not change numerical kernels.
