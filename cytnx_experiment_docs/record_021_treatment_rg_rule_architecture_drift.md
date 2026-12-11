# Record 021: Treatment RG Rule-Architecture Drift

## 0. Scope

Independent architecture audit of the working tree after record_018. record_018 is not rewritten. Records 019 and 020 are layout verdicts. Their MATCH and FAIL rows are not findings here and are not the score baseline. Comparison baseline is record_018 (0.86 / 0.97 / 0.84 / 0.91 / 0.86 / 0.89).

Standards are the record_001 A-F axes and the six 0.0-1.0 metrics. Living law is the three `.cursor/rules` files. This pass did not load `docs/rfc/` as law, did not edit `proto/`, `impl/`, or `test/`, and did not stamp AUTHORIZED.

Test oracles were not scored. No gtest was run. Cross-port fixtures, reconstruct checks, private vectors, and LAPACK row versus column calls do not move Autonomy, Trip, or Drift.

Recounted here: 17 `.prg`, 91 `.rg`, 91 `.trg`. `prg_kind` is SPACE_PRG on `proto/root_space_bind.prg` and PLANE_PRG on the other 16. Roles are DOMAIN_CORE 43, PORT 21, ADAPTER 27. No contract sits outside `proto/`. States are DRAFT on 88 contracts and FRACTURE_VERIFY on the three fastpath leaves. Every `human_audit` is PENDING. `source_digest` matches on 85/91. A line scan of edges that name a callee found 92 exact, 21 wrapped, and 34 misses, out of 147 edge rows. Forty-seven `.trg` files have no callee row.

## 1. What moved since record 018

| Area | record_018 | This tree |
|---|---|---|
| Planes | 6 domain/SSOT plus 6 connectors | same six plus six |
| `.prg` | 17 | 17 |
| Site pairs | 88 | 91 |
| Digests | 88/88 | 85/91 |
| Span scan | 126 exact, 0 wrapped, 2 miss, 128 edges | 92 exact, 21 wrapped, 34 miss, 147 edges |
| New sites | fill, kron, expH | array_algo_arrange, array_stat_histogram, network_ncon_execute |
| Authorization | DRAFT / PENDING | DRAFT / PENDING, three FRACTURE_VERIFY leaves |

The three new stems are `domain_aggregate_action`. Each census row, `.rg`, and `.trg` exists, and `proto/`, `impl/`, and `test/` directories exist for each relative path. Test bodies were not read. `target_node` matches the census `impl_file`. `role` and `cka_binding` match. `network_ncon_execute` includes `unitensor_pair_contract.hpp` and calls `contract_pair_owned` at line 127. The census row `edge_ncon_to_contract` and the `.rg` `SAME_PLANE_PORT` row use that bond id. The `.trg` names that callee on line 127. `array_algo_arrange` and `array_stat_histogram` include only their own header, the SSOT error header, and standard headers. Their `.trg` files have no callee rows. That is lawful: the `.cpp` files do not call another site.

`array_algo_arrange.rg` and `array_stat_histogram.rg` declare `SSOT_TYPE_REF` with `bond_id = "bind_modeling_ssot"`. That binding is on `SPACE_PRG [[ssot_bindings]]`. `network_ncon_execute.rg` uses the same binding for `ErrorCode` and `TensorMeta`.

No modeling file includes `impl/kernel_backend/`, `impl/memory_layout/`, or `impl/planner/`. The krylov file includes `protocol_adapt_forward.hpp` under `conn_modeling_backend`. That connector id is on `SPACE_PRG [[cross_plane_connectors]]`. It is not a Domain-to-Domain include.

Top `PLANE_PRG` files still carry `contract_syntax_profile`, `naming_law`, `ast_binding`, `capability_whitelist`, `domain_invariants`, `test_projection`, and `draft_fill_notes`. Child vendor `.prg` files still set `parent_cka` and do not mint a new `@P_`. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` stay the existing directory names under `@P_kernel_backend`.

The hub `op_fastpath_execute.cpp` is still the return of `dispatch_fastpath` at line 10. It has no if. The three fracture leaves stay `FRACTURE_VERIFY`.

## 2. A-F

### A. Macroscopic orthogonality

The plane set did not grow. `edge_ncon_to_contract` is an intra-plane PORT from `network.ncon.execute` to `unitensor.pair.contract`. The ncon include of the pair-contract header is that PORT. The krylov include of the modeling-backend connector is the registered 1-to-1 connector. No compiling Domain-to-Domain include was found under `impl/modeling/`.

### B. Contract honesty

Six `source_digest` values do not match the sha256 of the `target_node` file:

- `proto/packaging/build_graph_compose/build_graph_compose.trg`
- `proto/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.trg`
- `proto/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_op_handlers.trg`
- `proto/modeling/physics_operator_build/physics_operator_build.trg`
- `proto/modeling/unitensor_fermion_operate/unitensor_fermion_operate.trg`
- `proto/modeling/unitensor_block_operate/unitensor_block_operate.trg`

The three new digests match.

`fastpath_op_handlers.trg` records 33 callee tokens on lines that no longer contain those tokens, and not on the next two lines. The file now branches through `gemv_f64` before the gemm calls. The recorded lines sit on that branch or on later argument lines. Record 018 had those rows exact.

`unitensor_krylov_solve.trg` now names `KrylovHop::matvec` on the `hop.matvec` lines. Those five rows hit. The sixth row names `conn_modeling_backend::stev_tridiag_f64` at line 367. Line 367 is `tridiag_ground_stev(...)`. The connector call `stev_tridiag_f64` is at line 227, inside that local function. The token is not on line 367.

Twenty-one other rows are wrapped: the token is on the next line or the line after that. Sixteen of those are `physics_operator_build` (`init_identity`, `validate_bond_space`, `scan_symmetry`). Three are the fill self-rows (`eye`, `ones`, `normal`) that still use `bond_id = "LOCAL"`. One is `dispatch_execute` on the modeling-backend forward adapter.

### C. Census and fracture shape

The new site rows and `edge_ncon_to_contract` sit on `modeling_domain_shell.prg`. Parent kernel PORT rows `edge_fast_to_blas`, `edge_fast_to_lapack`, and `edge_fast_to_native` still do not sit on the child vendor `.prg`. The parent still repeats `edge_lapack_to_family`. That split is unchanged.

CROSS_PLANE_CONNECTOR `bond_id` values on the older `.rg` files are the connector ids registered on `SPACE_PRG`. They are not a new missing PORT.

### D. Executable surface

Not scored. This pass did not run gtest and did not read test bodies. A thin or wrong fixture is outside this record.

The hub still has no control-flow statement. MKL and cuBLAS adapters still return before a linked call. That fact is carried only as the existing P2. It is not a layout verdict.

### E. Mirror and dummy

Every `.rg` directory has an `impl/` counterpart and a `test/` counterpart, including the three new sites. `layout_dense_contiguous` is still DUMMY-only. The parent fastpath directory and `kernel_host_native` still keep `DUMMY.md` beside a real test. The older DUMMY-only directories are still present. No new missing mirror.

### F. RBAC

No `AUTHORIZED` stamp on any `.prg` or `.rg`. The three `FRACTURE_VERIFY` leaves are the fracture state. No proto write from this audit.

## 3. Findings

P0: none. No compiling Domain-to-Domain include under `impl/`. No forged AUTHORIZED.

P1:

1. Six `source_digest` values are stale against the current `target_node` bytes. Record 018 was 88/88. The stale set is the packaging CMakeLists, the modeling-backend forward header, the fastpath handler header, and the physics, fermion, and block headers.
2. `fastpath_op_handlers.trg` has 33 callee rows whose token is not on the recorded line or the next two lines. The handler file moved when the gemv branch was inserted. The header digest for that leaf is also in the stale set.
3. `unitensor_krylov_solve.trg` names `stev_tridiag_f64` as a direct call at line 367. That line calls `tridiag_ground_stev`. The connector symbol is at line 227. The five `KrylovHop::matvec` rows that replaced the record_018 misses now hit.

P2:

1. Fill self-spans still use `bond_id = "LOCAL"`. `LOCAL` is not a census PORT id. The three tokens are one or two lines off the recorded line, so they also sit in the wrap count.
2. Parent kernel PORT rows `edge_fast_to_*` still do not sit on the child `.prg` that owns the vendor site. The parent also repeats the family edge ids.
3. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` still encode product names. `plane_id` stays `@P_kernel_backend`.
4. `layout_dense_contiguous` remains DUMMY-only. The parent fastpath directory and `kernel_host_native` still keep `DUMMY.md`. The older DUMMY-only directories are unchanged.
5. MKL and cuBLAS remain unlinked skeletons.

Test oracles, Cross-port labels, and the record_019 / record_020 layout rows are not findings in this record.

## 4. Scores

| Metric | record_018 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.86 | 0.80 | Digests fell from 88/88 to 85/91. Spans fell from 126 exact and 2 misses to 92 exact, 21 wraps, and 34 misses. The ncon row is exact. The drop is the stale headers and the fastpath line shift. |
| Draft Iteration Autonomy | 0.97 | 0.97 | The three new sites have a census row, a paired `.rg`, and a paired `.trg` beside the impl file, and they stay DRAFT. Test oracle strength was not scored, so this metric does not move. |
| Boundary Trip Precision | 0.84 | 0.84 | `edge_ncon_to_contract` has both the census PORT and the `.rg` import. SSOT rows use `bind_modeling_ssot`. No new Domain-to-Domain include. The parent/child kernel split is unchanged, so the score does not rise. |
| Mirror and Dummy Compliance | 0.91 | 0.91 | The three new relative paths have `proto/`, `impl/`, and `test/` directories. `layout_dense_contiguous` and the older DUMMY files remain. |
| Skill Dispatch and Schema Hit Rate | 0.86 | 0.86 | Roles stay in the closed set. Stems stay three segments. Top law packs still carry sections 0-6. The hub if stays gone. The parent/child PORT split remains. |
| Tier 0 Audit and Reopen Friction | 0.89 | 0.89 | Authorization is unchanged: 88 DRAFT, 3 FRACTURE_VERIFY, none AUTHORIZED. This metric moves only when that state changes. |

## 5. Handoff

Do not stamp AUTHORIZED. Rebuild the six stale digests from the current `target_node` bytes. Retarget the 33 `fastpath_op_handlers.trg` rows onto the lines that call the named functions. Point the krylov `stev_tridiag_f64` row at line 227, where `conn_modeling_backend::stev_tridiag_f64` is called, or record `tridiag_ground_stev` if line 367 is the intended caller. The parent/child PORT split is unchanged. This record does not score tests and does not change numerical kernels.
