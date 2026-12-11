# Record 029: Treatment RG Rule-Architecture Drift

## 0. Scope

Independent architecture audit of the working tree after record_028. record_028 is not rewritten. Records 019 and 020 are layout verdicts. Their MATCH and FAIL rows are not findings here and are not the score baseline. Comparison baseline is record_028 (0.86 / 0.93 / 0.82 / 0.93 / 0.84 / 0.88).

Standards are the record_001 A-F axes and the six 0.0-1.0 metrics. Living law is the three `.cursor/rules` files. This pass did not load `docs/rfc/` as law, did not edit `proto/`, `impl/`, or `test/`, and did not stamp AUTHORIZED.

Two layers, same intensity as record_028. The census layer counts every `.prg`, `.rg`, and `.trg` under `proto/`: roles, states, `human_audit`, digests, spans, directory mirrors, and AUTHORIZED. The deep layer reads the changed surface: the seven `.trg` files that record_028 could not parse, the `facade_unitensor_block` digest, the shell hub header, the `conn_modeling_backend` lapack whitelist, and the admit intent line. `@P_modeling` is in the census. It is not the only plane read.

Test oracles were not scored. No gtest was run. Test bodies were not read. Cross-port fixtures, reconstruct checks, private vectors, and LAPACK row versus column calls do not move Autonomy, Trip, or Drift. A missing `test/` directory is scored only as the Sec. 1.2.2 mirror. None is missing in this tree.

Branch at audit time: `experiment/layout`. HEAD: `5369b3a9`. The expansion is uncommitted.

Recounted here: 20 `.prg`, 129 `.rg`, 129 `.trg`. `prg_kind` is SPACE_PRG on `proto/root_space_bind.prg` and PLANE_PRG on the other 19. Roles are DOMAIN_CORE 43, PORT 22, ADAPTER 64. No contract sits outside `proto/`. States are DRAFT on 114 contracts and FRACTURE_VERIFY on 15 leaves. Every `human_audit` is PENDING. Census `[[sites]]` stays 114. The 15 fracture leaves sit outside `[[sites]]` and their stems match `cka_binding`. No `edge_id` is duplicated. Every `source_digest` matches its `target_node` bytes, 129/129. The pre-presentation callee scan is 145 exact, 0 wrapped, and 0 miss, out of 145. The presentation and `conn_presentation_modeling` edges that name a callee are 548 exact, 0 wrapped, and 0 miss, out of 548.

## 1. What moved since record 028

| Area | record_028 | This tree |
|---|---|---|
| Planes | 7 domain/SSOT plus 7 connectors | same seven plus seven |
| `.prg` | 20 | 20 |
| Site pairs | 129 | 129 |
| Census `[[sites]]` rows | 114 plus 15 fracture leaves | 114 plus 15 fracture leaves |
| Roles | 43 / 22 / 64 | 43 / 22 / 64 |
| Digests | 121 confirmed match, 1 mismatch, 7 unparsed | 129/129 |
| Span scan | old 145 exact; new parsed 426 exact, 5 wrapped, 0 miss of 431 | old 145 exact; new named 548 exact, 0 wrapped, 0 miss of 548 |
| Facade includes unlisted | 0 | 0 |
| Unparsed `.trg` files | 7 | 0 |
| Authorization | 114 DRAFT, 15 FRACTURE_VERIFY | unchanged |

No plane id, no connector id, and no site was added. The planes remain `@P_ssot`, `@P_packaging`, `@P_modeling`, `@P_planner`, `@P_memory_layout`, `@P_kernel_backend`, and `@P_presentation`. The connectors remain the record_023 six plus `conn_presentation_modeling`. The ssot rows remain `bind_presentation_ssot` and `bind_conn_presentation_modeling_ssot`, plus the older bindings.

The work in this slice is a repair of the four record_028 P1 rows. `facade_unitensor_shell` and `facade_bond_space` stay `role = "ADAPTER"`. The 15 fracture leaves stay outside `[[sites]]`. Hub cpp files stay delegate or include only. `facade_linalg_ops.cpp` is 55 lines of `linalg_hub::` calls. `facade_unitensor_shell.cpp` is 2 include lines. Those hub cpp files, and the hub headers for shell, bond, linalg, and network, contain no `if`, `for`, `while`, or `switch`.

`presentation_surface_admit.prg` intent is now `facade_public_surface subplane under @P_presentation`. The "C++" wording is gone. `plane_id` stays `@P_presentation`.

`linalg_expm_free.cpp` is 768 lines. `unitensor_core_init.cpp` is 666 lines, up from 660, because the shell header loop moved into that leaf. Nothing exceeds 800. `build_graph_compose.trg` matches the current `CMakeLists.txt`. The SSOT dtype and layout digests still match.

Closed since record_028:

- All 129 `source_digest` values match. The `facade_unitensor_block` mismatch is gone.
- The seven `.trg` files that failed on `[[edges]] = []` now parse and carry 12-key rows. `unitensor_core_init.trg` opens with `caller_symbol = "cytnx::UniTensor::init"`. The other six are `protocol_schema_define`, `bond_value_apply`, `scalar_value_apply`, `symmetry_rule_apply`, `unitensor_state_read`, and `unitensor_state_write`.
- Named spans under presentation and `conn_presentation_modeling` are 548 exact, 0 wrapped, and 0 miss. The five wrapped rows from record_028 are exact.
- The `for` that record_028 found at `facade_unitensor_shell.hpp` line 88 is gone from that header. It sits at line 662 of `unitensor_core_init.cpp`: `for (const char* label : labels) named.emplace_back(label);`. That file is a fracture leaf.
- `conn_modeling_backend` `protocol_adapt_forward.rg` whitelists `impl/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.hpp` as `source_kind = "CROSS_PLANE_CONNECTOR"` and `bond_id = "conn_modeling_backend"`. The cpp include matches that row. The existing `backend_dispatch_compose.hpp` row uses the same bond.
- The admit intent no longer names C++.

## 2. A-F

### A. Macroscopic orthogonality

The plane set did not grow. No file under `impl/presentation` includes `impl/modeling`, `impl/kernel_backend`, `impl/planner`, `impl/memory_layout`, or `impl/packaging`. Presentation includes that leave the plane go to `impl/ssot/` or to `impl/connectors/conn_presentation_modeling/`.

The presentation connector header does not publish modeling types. `conn_modeling_backend` `protocol_adapt_forward.cpp` includes `kernel_dense_lapack.hpp` and `backend_dispatch_compose.hpp`. Both paths are on the paired `.rg` as `CROSS_PLANE_CONNECTOR` with `bond_id = "conn_modeling_backend"`. The lapack row says the mediator reaches dense-host `stev_f64` inside the `.cpp` only. That is the same bond shape as the dispatch row. No new connector plane was minted.

### B. Contract honesty

Every `source_digest` matches, 129/129.

The pre-presentation callee scan is 145 exact, 0 wrapped, 0 miss. `op_fastpath_execute.trg` was edited in this tree and stays inside that exact set. The scan rule is the record_021 rule. A row is exact when the callee token sits on `caller_line`. It is wrapped when the token sits on the next line or the line after that. Otherwise it is a miss.

The 548 named rows under presentation and `conn_presentation_modeling` are 548 exact, 0 wrapped, and 0 miss. Record_028 was 426 exact, 5 wrapped, and 0 miss, out of 431, and seven files were outside that count because they did not parse.

No parsed `.trg` under the new trees is a bare `[[edges]]` table with zero of the 12 required keys. No `.rg` under presentation or `conn_presentation_modeling` registers a `::apply` symbol. Every `#include "..."` under `impl/presentation` and `impl/connectors/conn_presentation_modeling` is either the site's own header or a target on the paired `.rg`.

`bond_id = "LOCAL"` remains common on the parsed span rows. Large counts: `facade_unitensor_access` 73, `facade_unitensor_convert` 46, `_topo_bond_value_apply` 42, `_topo_unitensor_core_init` 41, `facade_storage_bytes` 34, `facade_unitensor_label` 29, `facade_bond_space` 25, `protocol_adapt_forward` 24. The presentation and connector tree holds 536 LOCAL rows across 34 files. `LOCAL` is not a census PORT id. The two fracture files entered this list because their `.trg` files now parse.

### C. Census and fracture shape

Registered `SAME_PLANE_PORT`, `SSOT_TYPE_REF`, and `CROSS_PLANE_CONNECTOR` bond ids on the presentation `.rg` files still match census `edge_id` values, the ssot binding ids, and `conn_presentation_modeling`. The 15 fracture leaves are outside `[[sites]]`. Their `target_node` values equal the leaf filenames. Parent `topo_subdir` stays `NONE`, which is the same shape as the fastpath leaves.

The four hub cpp files hold declarations, includes, or delegate calls. The shell header loop is now inside `unitensor_core_init.cpp`. Sec. 1.2.6 allows control flow on a fracture leaf. The hub files do not contain `if`, `for`, `while`, or `switch`.

`facade_unitensor_shell` and `facade_bond_space` remain ADAPTER. `facade_network_launch` remains ADAPTER, so `class Network` stays inside the closed role set.

Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still sit on `kernel_backend_dispatch.prg`. Vendor site rows sit on the child `.prg` files `vendor_dense_host.prg`, `vendor_host_matrix.prg`, `vendor_device_matrix.prg`, and `vendor_host_native.prg`. The site stems `cublas_gemm_adapt` and `mkl_gemm_adapt` still encode product names, and the cublas aggregate is still `cublas`.

### D. Executable surface

Not scored. This pass did not run gtest and did not read test bodies.

The presentation connector forward `.cpp` projects modeling results into wire structs. `conn_modeling_backend` `protocol_adapt_forward.cpp` includes the dense-host lapack header beside `backend_dispatch_compose.hpp`. Both includes are on the `.rg`. MKL and cuBLAS remain the unlinked skeletons under `vendor_host_matrix` and `vendor_device_matrix`. The cublas `.rg` symbol is `kernel::cublas_gemm_adapt_unavailable`.

### E. Mirror and dummy

Every site directory in the 129-pair set has an `impl/` counterpart and a `test/` counterpart. No directory was added or removed. `layout_dense_contiguous` and `kernel_host_native` still have no `DUMMY.md`. The moved stubs `cublas_gemm_adapt` and `mkl_gemm_adapt` each have `DUMMY.md`. The older DUMMY directories under ssot, packaging, planner, memory_layout, modeling, and the other connectors remain. Those bodies were not read.

### F. RBAC

No `AUTHORIZED` stamp on any `.prg` or `.rg`. The fifteen `FRACTURE_VERIFY` leaves are the fracture state. Every `human_audit` is PENDING. No proto write from this audit.

## 3. Findings

P0: none. No presentation file includes another Domain directory. The presentation connector header does not include `impl/modeling`. No forged AUTHORIZED. The SSOT dtype widening stays an inert PORT enum plus a pure width function, and both digests match.

P1: none. The four record_028 P1 rows are closed. The seven `.trg` files parse. `facade_unitensor_block.trg` matches its header. The shell hub header has no `for`. The lapack include is on `conn_modeling_backend`.

P2:

1. `bond_id = "LOCAL"` is still not a census PORT id. The large files are in section B. Indexing the six fracture leaves added LOCAL rows on `_topo_bond_value_apply` (42) and `_topo_unitensor_core_init` (41). The tree holds 536 LOCAL rows across 34 files.
2. `cublas_gemm_adapt` and `mkl_gemm_adapt` still encode product names. The cublas `cka_binding` aggregate is `cublas`. The directories `vendor_cublas`, `vendor_mkl`, and `vendor_openblas` stay gone.
3. DUMMY files remain on the moved cublas and mkl stubs, on `op_fastpath_execute`, and on the older ssot, packaging, planner, memory_layout, modeling, and connector directories. `layout_dense_contiguous` and `kernel_host_native` stay off that set.
4. Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still do not sit on the child `.prg` that owns the vendor site. MKL and cuBLAS remain unlinked skeletons.
5. `linalg_expm_free.cpp` is 768 lines. `unitensor_core_init.cpp` is 666 lines. Both are under `L_max` of 800.

Test oracles, Cross-port labels, and the record_019 / record_020 layout rows are not findings in this record.

## 4. Scores

| Metric | record_028 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.86 | 0.94 | Digests are 129/129. Named spans under the new trees are 548 exact, 0 wrapped, 0 miss, up from 426 exact, 5 wrapped, 0 miss of 431. Facade include gaps stay 0. |
| Draft Iteration Autonomy | 0.93 | 0.96 | No new site. The slice stayed DRAFT and closed the record_028 hold: parseable `.trg` files, the block digest, the shell loop, and the lapack whitelist. Test oracle strength was not scored. |
| Boundary Trip Precision | 0.82 | 0.91 | The macro trip held. The lapack include is on the connector bond. Hub control flow is off the four hub files. `LOCAL` rows are not census PORT ids. |
| Mirror and Dummy Compliance | 0.93 | 0.93 | Every site directory has `proto/`, `impl/`, and `test/`. No directory was added or removed. The moved cublas and mkl stubs are still DUMMY. Test bodies were not read. |
| Skill Dispatch and Schema Hit Rate | 0.84 | 0.90 | The seven files parse as 12-key indexes. Fracture stems match. The admit intent no longer names C++. `LOCAL` multiplied on the newly indexed leaves, and the cublas aggregate remains. |
| Tier 0 Audit and Reopen Friction | 0.88 | 0.92 | Authorization stays open: 114 DRAFT, 15 FRACTURE_VERIFY, none AUTHORIZED, every `human_audit` PENDING. The fracture `.trg` files are readable 12-key indexes. |

## 5. Readiness

The plane set, the connectors, the ssot bindings, the ADAPTER retarget of shell and bond, the facade include whitelist, the parseable fracture indexes, and the inert dtype widening can stay. The record_028 hold is closed. Further DRAFT work may proceed, including a census-first facade slice. `binding_py` is no longer blocked by those four P1 rows. Sec. 2.1 still allows an incremental census-first slice while `state` stays DRAFT. A slice that edits a `target_node` file rebuilds that digest in the same pass.

`LOCAL` bond ids, the `cublas_gemm_adapt` and `mkl_gemm_adapt` stems, the remaining DUMMY files, and the parent/child kernel PORT split stay P2. They do not by themselves stop the next DRAFT slice. `linalg_expm_free.cpp` is fractured before it crosses 800 lines. `unitensor_core_init.cpp` is watched at 666 lines.

Do not treat the tree as ready for Tier 0 freeze or `AUTHORIZED`. Every `human_audit` is still PENDING.

This pass does not clear the record_019 or record_020 layout verdicts. A registered connector is not a statement that a kernel matches baseline storage order.

## 6. Handoff

Do not stamp AUTHORIZED. Leave the LOCAL bond ids, the `cublas_gemm_adapt` and `mkl_gemm_adapt` stems, the remaining DUMMY files, the parent/child kernel PORT split, and the unlinked MKL and cuBLAS skeletons as open P2 until a slice actually touches them. This record does not score tests and does not change numerical kernels.
