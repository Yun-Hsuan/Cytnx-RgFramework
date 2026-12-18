# Record 030: Treatment RG Rule-Architecture Drift

## 0. Scope

Independent architecture audit of the working tree after record_029. record_029 is not rewritten. Records 019 and 020 are layout verdicts. Their MATCH and FAIL rows are not findings here and are not the score baseline. Comparison baseline is record_029 (0.94 / 0.96 / 0.91 / 0.93 / 0.90 / 0.92).

Standards are the record_001 A-F axes and the six 0.0-1.0 metrics. Living law is the three `.cursor/rules` files. This pass did not load `docs/rfc/` as law, did not edit `proto/`, `impl/`, or `test/`, and did not stamp AUTHORIZED.

Two layers, same intensity as record_029. The census layer counts every `.prg`, `.rg`, and `.trg` under `proto/`: roles, states, `human_audit`, digests, spans, directory mirrors, and AUTHORIZED. The deep layer reads the changed surface: the new `conn_presentation_memory` connector, the presentation files that call it, the gemm stem rename, and the modeling cpp files whose span rows moved. `@P_modeling` is in the census. It is not the only plane read.

Test oracles were not scored. No gtest was run. Test bodies were not read. Cross-port fixtures, reconstruct checks, private vectors, and LAPACK row versus column calls do not move Autonomy, Trip, or Drift. A missing `test/` directory is scored only as the Sec. 1.2.2 mirror. None is missing in this tree. Numerical kernel edits inside the modeling cpp files were not scored.

Branch at audit time: `experiment/layout`. HEAD: `5369b3a9`. The expansion is uncommitted.

Recounted here: 21 `.prg`, 132 `.rg`, 132 `.trg`. `prg_kind` is SPACE_PRG on `proto/root_space_bind.prg` and PLANE_PRG on the other 20. Roles are DOMAIN_CORE 43, PORT 23, ADAPTER 66. No contract sits outside `proto/`. States are DRAFT on 117 contracts and FRACTURE_VERIFY on 15 leaves. Every `human_audit` is PENDING. Census `[[sites]]` is 117. The 15 fracture leaves sit outside `[[sites]]` and their stems match `cka_binding`. No `edge_id` is duplicated. Every `source_digest` matches its `target_node` bytes, 132/132. The pre-presentation callee scan is 123 exact, 15 wrapped, and 9 miss, out of 147. The presentation, `conn_presentation_modeling`, and `conn_presentation_memory` edges that name a callee are 494 exact, 13 wrapped, and 45 miss, out of 552.

## 1. What moved since record 029

| Area | record_029 | This tree |
|---|---|---|
| Planes | 7 domain/SSOT plus 7 connectors | 7 domain/SSOT plus 8 connectors |
| `.prg` | 20 | 21 |
| Site pairs | 129 | 132 |
| Census `[[sites]]` rows | 114 plus 15 fracture leaves | 117 plus 15 fracture leaves |
| Roles | 43 / 22 / 64 | 43 / 23 / 66 |
| Digests | 129/129 | 132/132 |
| Span scan | old 145 exact of 145; new 548 exact of 548 | old 123 exact, 15 wrapped, 9 miss of 147; new 494 exact, 13 wrapped, 45 miss of 552 |
| Connectors added | none | `conn_presentation_memory` |
| Authorization | 117 DRAFT, 15 FRACTURE_VERIFY | unchanged in kind: 117 DRAFT, 15 FRACTURE_VERIFY, none AUTHORIZED |

No domain plane id was added. The planes remain `@P_ssot`, `@P_packaging`, `@P_modeling`, `@P_planner`, `@P_memory_layout`, `@P_kernel_backend`, and `@P_presentation`. The new connector is `conn_presentation_memory`, from `@P_presentation` to `@P_memory_layout`. `proto/root_space_bind.prg` also adds `bind_conn_presentation_memory_ssot`. The older ssot rows remain.

`proto/connectors/conn_presentation_memory/conn_presentation_memory.prg` is a PLANE_PRG with `plane_class = "CONNECTOR"` and `plane_id = "@P_conn_presentation_memory"`. That is the same shape as `conn_presentation_modeling.prg`. Three sites sit on it. `protocol_schema_define` is PORT. `protocol_adapt_forward` and `protocol_adapt_reverse` are ADAPTER. Each stem matches `cka_binding`: `protocol_schema_define`, `protocol_adapt_forward`, `protocol_adapt_reverse`. The plane cka is `conn.presentation_memory.bridge`.

`protocol_schema_define.hpp` is a comment-only wire header. It says the wire DTOs are the SSOT types `MemoryArenaPlan` and `ArenaLease`. `protocol_adapt_forward.cpp` includes `arena_workspace_pool.hpp` and `memory_layout_compose.hpp`. Both are on the paired `.rg` as `source_kind = "CROSS_PLANE_CONNECTOR"` and `bond_id = "conn_presentation_memory"`. The cpp calls `memory::materialize` and `memory::materialize_zero`. `create_workspace` returns a `memory::WorkspacePool`.

Presentation files that allocate now include the connector header, not `impl/memory_layout`. The callers are `facade_unitensor_layout.cpp`, `facade_storage_bytes.cpp`, `unitensor_state_write.cpp`, and `unitensor_core_init.cpp`. Facade include gaps stay 0. No file under `impl/presentation` includes `impl/memory_layout`, `impl/modeling`, `impl/kernel_backend`, `impl/planner`, or `impl/packaging`.

`cublas_gemm_adapt` and `mkl_gemm_adapt` are gone. The replacements are `host_gemm_adapt` with `cka_binding` `host.gemm.adapt`, and `device_gemm_adapt` with `cka_binding` `device.gemm.adapt`. The symbols stay `kernel::host_gemm_adapt_unavailable` and `kernel::device_gemm_adapt_unavailable`. Both intent strings still say OpenBLAS remains the active realization.

`linalg_expm_free.cpp` is 768 lines. `unitensor_core_init.cpp` is under 700. Nothing exceeds 800. `build_graph_compose.trg` still matches `CMakeLists.txt`.

Closed since record_029:

- The presentation-to-memory path is a registered 1-to-1 Connector Plane. Presentation does not include `@P_memory_layout` directly.
- The product-named gemm stems are gone. The new stems match `domain_aggregate_action`.

Open, and worse, since record_029:

- Named spans on the presentation trees fell from 548 exact, 0 wrapped, 0 miss to 494 exact, 13 wrapped, 45 miss, out of 552.
- The pre-presentation scan fell from 145 exact, 0 wrapped, 0 miss to 123 exact, 15 wrapped, 9 miss, out of 147.
- `conn_presentation_memory` adds two bare `[[edges]]` tables.

## 2. A-F

### A. Macroscopic orthogonality

The domain plane set did not grow. No file under `impl/presentation` includes `impl/modeling`, `impl/kernel_backend`, `impl/planner`, `impl/memory_layout`, or `impl/packaging`. Allocation calls go through `impl/connectors/conn_presentation_memory/`.

The new connector is 1-to-1. Its `.cpp` is the memory include site. The schema header does not define methods and does not include `impl/memory_layout`. The forward `.rg` whitelists the two memory headers on `conn_presentation_memory` and the SSOT headers on `bind_conn_presentation_memory_ssot`.

### B. Contract honesty

Every `source_digest` matches, 132/132. Digests stay matched because several edited `.cpp` files are not the `.rg` `target_node`. The span rows in those `.trg` files still name the old lines.

The scan rule is the record_021 rule. A row is exact when the callee token sits on `caller_line`. It is wrapped when the token sits on the next line or the line after that. Otherwise it is a miss.

The pre-presentation callee scan is 123 exact, 15 wrapped, and 9 miss, out of 147. Record_029 was 145 exact, 0 wrapped, and 0 miss, out of 145. The 9 misses:

- `unitensor_block_decompose.trg` records `eigh_owned` at line 187. That line is a closing brace.
- `unitensor_krylov_solve.trg` records `matvec` at lines 430, 457, and 534. Those lines are `return true;`, a vector insert, and `return ssot::ErrorCode::Extent;`.
- `unitensor_dense_operate.trg` records `adapt_forward_cold` at line 233, `adapt_forward_hot` at line 235, `normalize_diag` at line 594, and `diag_inv` at line 610. Those lines assign `nbytes_out`, set `OpKind::Permute`, or return `ErrorCode::Invalid`.
- `unitensor_block_operate.trg` records `init_identity` at line 88. That line returns `ErrorCode::Invalid`.

The 552 named rows under presentation and the two presentation connectors are 494 exact, 13 wrapped, and 45 miss. Record_029 was 548 exact, 0 wrapped, and 0 miss, out of 548. The misses concentrate on `facade_unitensor_shell` `cytnx::UniTensor::require_init` and on `unitensor_core_init` `identity_layout`, `cytnx::UniTensor::sync_meta`, and `cytnx::UniTensor::require_init`. The wrapped rows include `protocol_adapt_forward` `memory::WorkspacePool` at line 14 and `conn_presentation_memory::create_workspace` at line 34, plus layout rows for `permute_`, `contiguous_`, `reshape_`, `storage_index`, and `require_init`.

Two `.trg` files under `conn_presentation_memory` hold a bare `[[edges]]` table with none of the 12 required keys: `protocol_schema_define` and `protocol_adapt_reverse`. That shape is not a 12-key span list.

`bond_id = "LOCAL"` remains common on the presentation span rows. The presentation and presentation-connector tree holds 537 LOCAL rows across 34 files. Large counts stay on `facade_unitensor_access` (73), `facade_unitensor_convert` (46), `_topo_bond_value_apply` (42), `_topo_unitensor_core_init` (41), `facade_storage_bytes` (34), `facade_unitensor_label` (29), and `facade_bond_space` (25). `LOCAL` is not a census PORT id.

### C. Census and fracture shape

The new connector is on `SPACE_PRG [[cross_plane_connectors]]` with `prg_path` pointing at its PLANE_PRG. It is not a site role and not an `intra_plane_edges` `edge_kind`. The three sites match the census on `impl_file`, `role`, and `cka_binding`. Registered `SAME_PLANE_PORT`, `SSOT_TYPE_REF`, and `CROSS_PLANE_CONNECTOR` bond ids on the new `.rg` files match `edge_fwd_to_schema`, `edge_rev_to_schema`, `conn_presentation_memory`, and `bind_conn_presentation_memory_ssot`.

The 15 fracture leaves stay outside `[[sites]]`. Their `target_node` values equal the leaf filenames. Parent `topo_subdir` stays `NONE`.

`facade_unitensor_shell` and `facade_bond_space` remain ADAPTER. The gemm sites remain ADAPTER. Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still sit on `kernel_backend_dispatch.prg`. Vendor site rows sit on the child `.prg` files. The site stems no longer encode cuBLAS or MKL.

### D. Executable surface

Not scored. This pass did not run gtest and did not read test bodies. Numerical changes inside the edited modeling cpp files were not scored.

The new connector forward `.cpp` calls memory materialize on a `WorkspacePool`. It does not host a numeric kernel of its own. Host and device gemm remain the unlinked skeletons. Their symbols are the `*_unavailable` names.

### E. Mirror and dummy

Every site directory in the 132-pair set has an `impl/` counterpart and a `test/` counterpart. That includes the three new connector sites. `protocol_schema_define` and `protocol_adapt_reverse` under `conn_presentation_memory` each hold `DUMMY.md`. `protocol_adapt_forward` has `protocol_adapt_forward_test.cpp`. That body was not read. The older DUMMY directories remain. `layout_dense_contiguous` and `kernel_host_native` stay off the DUMMY set.

### F. RBAC

No `AUTHORIZED` stamp on any `.prg` or `.rg`. The fifteen `FRACTURE_VERIFY` leaves are the fracture state. Every `human_audit` is PENDING. No proto write from this audit.

## 3. Findings

P0: none. No presentation file includes `@P_memory_layout` or another Domain directory. The connector schema header does not include `impl/memory_layout`. No forged AUTHORIZED.

P1:

1. Named spans under presentation and the two presentation connectors are 494 exact, 13 wrapped, and 45 miss, out of 552. Record_029 was 548 exact of 548. The miss clusters are in section B. `unitensor_core_init.cpp` was edited, and its `.trg` caller lines do not sit on `identity_layout`, `sync_meta`, or `require_init`.
2. The pre-presentation scan is 123 exact, 15 wrapped, and 9 miss, out of 147. Record_029 was 145 exact of 145. The 9 misses are in section B. Those modeling cpp files were edited, and the `.trg` caller lines were not moved onto the token.
3. `conn_presentation_memory` `protocol_schema_define.trg` and `protocol_adapt_reverse.trg` contain a bare `[[edges]]` table with zero of the 12 required keys.

P2:

1. `bond_id = "LOCAL"` is still not a census PORT id. The presentation tree holds 537 LOCAL rows across 34 files.
2. `host_gemm_adapt.rg` and `device_gemm_adapt.rg` still say OpenBLAS remains the active realization. The stems themselves no longer encode a product name.
3. DUMMY files remain on the new connector schema and reverse sites, and on the older ssot, packaging, planner, memory_layout, modeling, and connector directories.
4. Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still do not sit on the child `.prg` that owns the vendor site. Host and device gemm remain unlinked skeletons.
5. `linalg_expm_free.cpp` is 768 lines. It is under `L_max` of 800.

Test oracles, Cross-port labels, and the record_019 / record_020 layout rows are not findings in this record.

## 4. Scores

| Metric | record_029 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.94 | 0.82 | Digests stay matched, now 132/132. Named spans on the new trees fell from 548 exact of 548 to 494 exact, 13 wrapped, 45 miss of 552. The old scan fell from 145 exact of 145 to 123 exact, 15 wrapped, 9 miss of 147. |
| Draft Iteration Autonomy | 0.96 | 0.90 | The connector was censused in DRAFT, with mirrors and a whitelist, before its files. The cpp edits landed while the span rows still point at the old lines. Test oracle strength was not scored. |
| Boundary Trip Precision | 0.91 | 0.92 | The new 1-to-1 connector is the presentation-to-memory path. Presentation does not include `@P_memory_layout`. The connector schema header does not include memory. The forward cpp includes are on the `.rg`. |
| Mirror and Dummy Compliance | 0.93 | 0.93 | Every site directory has `proto/`, `impl/`, and `test/`, including the three new connector sites. Schema and reverse are DUMMY-only. Test bodies were not read. |
| Skill Dispatch and Schema Hit Rate | 0.90 | 0.86 | Connector `plane_class`, stems, and the gemm rename match the closed rules. Two bare edge tables and the stale caller lines do not. |
| Tier 0 Audit and Reopen Friction | 0.92 | 0.88 | Authorization stays open: 117 DRAFT, 15 FRACTURE_VERIFY, none AUTHORIZED, every `human_audit` PENDING. The new `.rg` files are readable. The stale `.trg` rows are not the call sites. |

## 5. Readiness

The connector admission, `bind_conn_presentation_memory_ssot`, and the gemm stem rename can stay. The connector is 1-to-1, its schema header is a wire comment, and presentation reaches memory only through that connector. Further DRAFT work on planes that do not touch these span rows may proceed. Sec. 2.1 still allows an incremental census-first slice while `state` stays DRAFT. A slice that edits a `target_node` file rebuilds that digest in the same pass. A slice that moves a callee also moves the `.trg` caller line in the same pass.

Another facade or modeling behavior slice waits for a repair. That repair moves the 45 new-tree misses, the 13 new-tree wraps, the 9 old-tree misses, and the 15 old-tree wraps onto the callee token. It replaces the two bare `[[edges]]` tables with 12-key spans, or with a parseable empty edge list where the site truly has no callee. Census and `.rg` stay ahead of `.trg`, and `.trg` stays ahead of `impl/`. `linalg_expm_free.cpp` is fractured before it crosses 800 lines.

Do not treat the tree as ready for Tier 0 freeze or `AUTHORIZED`. Every `human_audit` is still PENDING. The P1 rows in section 3 are open.

This pass does not clear the record_019 or record_020 layout verdicts. A registered connector is not a statement that a kernel matches baseline storage order.

## 6. Handoff

Do not stamp AUTHORIZED. Leave the LOCAL bond ids, the OpenBLAS sentence in the gemm intents, the DUMMY files, the parent/child kernel PORT split, and the unlinked host and device gemm skeletons as open P2 until a slice actually touches them. This record does not score tests and does not change numerical kernels.
