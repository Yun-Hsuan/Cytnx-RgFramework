# Record 024: Treatment RG Rule-Architecture Drift

## 0. Scope

Independent architecture audit of the working tree after record_023. record_023 is not rewritten. Records 019 and 020 are layout verdicts. Their MATCH and FAIL rows are not findings here and are not the score baseline. Comparison baseline is record_023 (0.92 / 0.97 / 0.84 / 0.91 / 0.86 / 0.89).

Standards are the record_001 A-F axes and the six 0.0-1.0 metrics. Living law is the three `.cursor/rules` files. This pass did not load `docs/rfc/` as law, did not edit `proto/`, `impl/`, or `test/`, and did not stamp AUTHORIZED.

Test oracles were not scored. No gtest was run. Test bodies were not read. Cross-port fixtures, reconstruct checks, private vectors, and LAPACK row versus column calls do not move Autonomy, Trip, or Drift.

Branch at audit time: `experiment/layout`. HEAD: `5369b3a9`. The expansion is uncommitted. Touched tracked files are `proto/root_space_bind.prg` and `impl/packaging/build_graph_compose/CMakeLists.txt`. New trees are `proto/presentation/`, `impl/presentation/`, `test/presentation/`, and the three mirrors of `connectors/conn_presentation_modeling/`.

Recounted here: 20 `.prg`, 108 `.rg`, 108 `.trg`. `prg_kind` is SPACE_PRG on `proto/root_space_bind.prg` and PLANE_PRG on the other 19. Roles are DOMAIN_CORE 43, PORT 23, ADAPTER 42. No contract sits outside `proto/`. States are DRAFT on 105 contracts and FRACTURE_VERIFY on the three fastpath leaves. Every `human_audit` is PENDING. `source_digest` matches on 107/108. The inherited span scan of the pre-expansion edges is 144 exact, 0 wrapped, and 0 miss, out of 144. The 14 new edges that name a callee are 2 exact, 8 wrapped, and 4 miss. Forty-seven old `.trg` files still have no callee row. Fourteen new `.trg` files contain a bare `[[edges]]` table with none of the 12 required keys.

## 1. What moved since record 023

| Area | record_023 | This tree |
|---|---|---|
| Planes | 6 domain/SSOT plus 6 connectors | 7 domain/SSOT plus 7 connectors |
| `.prg` | 17 | 20 |
| Site pairs | 90 | 108 |
| Census `[[sites]]` rows | 87 plus 3 fracture leaves | 105 plus 3 fracture leaves |
| Roles | 43 / 21 / 26 | 43 / 23 / 42 |
| Digests | 90/90 | 107/108 |
| Span scan | 144 exact, 0 wrapped, 0 miss | old 144 exact, 0 wrapped, 0 miss; new named 2 exact, 8 wrapped, 4 miss of 14 |
| Added plane | none | `@P_presentation` |
| Added connector | none | `conn_presentation_modeling` |
| Authorization | DRAFT / PENDING, three FRACTURE_VERIFY | unchanged |

The six planes from record_023 remain `@P_ssot`, `@P_packaging`, `@P_modeling`, `@P_planner`, `@P_memory_layout`, and `@P_kernel_backend`. The new domain plane is `@P_presentation` (`presentation.surface.admit`, `proto/presentation/presentation_surface_admit.prg`). The six connectors remain `conn_packaging_backend`, `conn_modeling_planner`, `conn_planner_memory`, `conn_planner_backend`, `conn_memory_backend`, and `conn_modeling_backend`. The new connector is `conn_presentation_modeling` (`@P_presentation` to `@P_modeling`, `proto/connectors/conn_presentation_modeling/conn_presentation_modeling.prg`).

New ssot rows are `bind_presentation_ssot` (`@P_presentation` to `@P_ssot`) and `bind_conn_presentation_modeling_ssot` (`@P_conn_presentation_modeling` to `@P_ssot`). `@P_ssot` remains the DAG sink. The connector `plane_id` matches the `from_plane` on its binding, the same shape as the older `@P_conn_*` bindings.

The new census is 15 presentation sites under `facade_cpp` and 3 connector sites. `[[sites]]` grew by those 18 rows (87 to 105). The three `_topo_handlers` files remain fracture micro-contracts outside `[[sites]]`. Their states stay FRACTURE_VERIFY. DOMAIN_CORE stayed 43. PORT grew by 2 (`facade_unitensor_shell`, `protocol_schema_define`). ADAPTER grew by 16.

`facade_cpp_region.prg` is a star. Fourteen ADAPTER sites each have one `edge_kind = "PORT"` row aimed at `facade.unitensor.shell`. The parent `presentation_surface_admit.prg` has an empty `[[sites]]` table and one `[[subplanes]]` row. Both new top `PLANE_PRG` files carry `contract_syntax_profile`, `naming_law`, `ast_binding`, `capability_whitelist`, `domain_invariants`, `test_projection`, and `draft_fill_notes`. The child region sets `parent_cka = "presentation.surface.admit"` and omits that pack, the same inheritance shape as the vendor child `.prg` files.

The 18 new pairs match the census on `impl_file`, `role`, and `cka_binding`. Site stems are three-segment snake_case. Every new site directory has an `impl/` counterpart and a `test/` counterpart. New impl files are ASCII. None exceeds 800 lines. The largest new file is `facade_unitensor_shell.cpp` at 273 lines.

`cytnx_presentation` is compiled from the 15 facade `.cpp` files and links `PUBLIC cytnx_ssot` and `PUBLIC cytnx_conn_presentation_modeling`. `cytnx_conn_presentation_modeling` compiles `protocol_adapt_forward.cpp` and links `PRIVATE cytnx_modeling`. `protocol_adapt_forward.hpp` includes only `protocol_schema_define.hpp`. That schema header includes ssot headers. It does not include `impl/modeling`.

## 2. A-F

### A. Macroscopic orthogonality

`@P_presentation` and `conn_presentation_modeling` are registered on `SPACE_PRG`. The connector is 1-to-1. No file under `impl/presentation` includes `impl/modeling`, `impl/kernel_backend`, `impl/planner`, `impl/memory_layout`, or `impl/packaging`. Presentation includes that leave the plane go to `impl/ssot/` or to `impl/connectors/conn_presentation_modeling/`.

The connector `.cpp` is the modeling include site. Six of those modeling headers are on `protocol_adapt_forward.rg` `[[allowed_imports]]` with `source_kind = "CROSS_PLANE_CONNECTOR"` and `bond_id = "conn_presentation_modeling"`. `array_algo_arrange.hpp` is the seventh modeling include and is absent from that whitelist. The four functions that use it (`adapt_forward_sort`, `adapt_forward_concatenate`, `adapt_forward_vstack`, `adapt_forward_hstack`) are absent from `[[interfaces]]`. The include direction is still the connector, and the header does not publish modeling types.

### B. Contract honesty

The 18 new `target_node` digests match. `build_graph_compose.trg` does not. Its entry file is `impl/packaging/build_graph_compose/CMakeLists.txt`, which this slice edited, and the digest was not rebuilt. Combined result: 107/108.

The pre-expansion callee scan is unchanged: 144 exact, 0 wrapped, 0 miss. The scan rule is the record_021 rule. A row is exact when the callee token sits on `caller_line`. It is wrapped when the token sits on the next line or the line after that. Otherwise it is a miss.

The 14 new named rows are 2 exact, 8 wrapped, and 4 miss.

- Exact: `facade_linalg_matmul.trg` line 30 names `conn_presentation_modeling::adapt_forward_matmul`, and the call is on that line. The same file line 12 names `cytnx::UniTensor::rank`. Line 12 contains the letters `rank` inside the error string. The call `left.rank()` is line 11.
- Wrapped: seven rows on `facade_unitensor_layout.trg` (lines 31, 69, 78, 100, 115, 171, 183) and `facade_unitensor_shell.trg` line 232 (`require_init` on `meta()`).
- Miss: `protocol_adapt_forward.trg` records `modeling::matmul_owned` at line 19. That line is `req.dtype_b = dtype_b;`. The call is line 25. `facade_unitensor_shell.trg` misses `require_init` at lines 208 and 152, and misses `identity_layout` at line 87.

Fourteen new `.trg` files hold a bare `[[edges]]` table. The keys are absent. That shape is not the empty `[[edges]] = []` table record_023 counted as a lawful no-callee file. The fourteen files are `facade_algo_arrange`, `facade_array_factory`, `facade_linalg_ops`, `facade_linop_apply`, `facade_physics_array`, `facade_random_fill`, `facade_unitensor_access`, `facade_unitensor_arith`, `facade_unitensor_convert`, `facade_unitensor_label`, `facade_unitensor_store`, `facade_unitensor_wrap`, `protocol_adapt_reverse`, and `protocol_schema_define`.

Nine of those facade `.rg` files register a single symbol, `::apply`, which the impl does not define: `facade_algo_arrange`, `facade_array_factory`, `facade_linalg_ops`, `facade_linop_apply`, `facade_physics_array`, `facade_random_fill`, `facade_unitensor_label`, `facade_unitensor_store`, and `facade_unitensor_wrap`. Access, arith, and convert name real `UniTensor` symbols, and their `.trg` files still do not index calls.

Twenty-two `#include "..."` lines are absent from the paired `.rg`:

- `facade_unitensor_arith.cpp` -> `facade_unitensor_state.hpp`
- `facade_unitensor_label.cpp` -> `facade_unitensor_state.hpp`
- `facade_linalg_ops.cpp` -> `facade_linalg_matmul.hpp`, `facade_unitensor_access.hpp`, `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `facade_array_factory.cpp` -> `facade_unitensor_access.hpp`, `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `facade_unitensor_wrap.cpp` -> `facade_linalg_ops.hpp`, `facade_unitensor_access.hpp`, `facade_unitensor_convert.hpp`, `protocol_adapt_forward.hpp`
- `facade_random_fill.cpp` -> `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `facade_algo_arrange.cpp` -> `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `facade_linalg_matmul.cpp` -> `schema_error_define.hpp`
- `protocol_adapt_forward.cpp` -> `array_algo_arrange.hpp`
- `protocol_schema_define.hpp` -> `schema_dtype_define.hpp`, `schema_error_define.hpp`, `schema_layout_define.hpp`

`facade_unitensor_shell.rg` registers seven symbols (`init`, `from_storage`, `clone`, `shape`, `same_data`, `equiv_shape`, `storage`). `facade_unitensor_shell.hpp` declares `class UniTensor` and also declares arithmetic, member linalg, label, and file methods whose definitions live in other facade `.cpp` files.

### C. Census and fracture shape

Registered `SAME_PLANE_PORT` bond ids on the new `.rg` files are census `edge_id` values. Registered `SSOT_TYPE_REF` bond ids are `bind_presentation_ssot` or `bind_conn_presentation_modeling_ssot`. Registered `CROSS_PLANE_CONNECTOR` bond ids are `conn_presentation_modeling`. The star census is internally consistent. The impl mesh is wider than that star: ops, wrap, and factory include sibling adapter headers, and arith and label include the shell state header with no whitelist row.

`bond_id = "LOCAL"` is still not a census PORT id. The record_023 file set is unchanged. This slice adds five LOCAL rows on `facade_unitensor_layout.trg` (`e001` through `e005`) and four LOCAL rows on `facade_unitensor_shell.trg` (`e001` through `e004`).

`facade_unitensor_access.rg` and `facade_unitensor_layout.rg` whitelist `facade_unitensor_state.hpp` as `SAME_PLANE_PORT` on `edge_access_to_unitensor` and `edge_layout_to_unitensor`. The shell `.rg` marks that same file `LOCAL_SITE`. The container state is a cross-site header on the two whitelisted sites.

Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still sit on `kernel_backend_dispatch.prg`. Vendor site rows still sit on the child `.prg`. The three fracture leaves are unchanged. `facade_cpp` encodes the language in the subplane directory. `plane_id` stays `@P_presentation`. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` stay directory names under `@P_kernel_backend`.

`array_svd_operate.rg` still has a second interface block with no `[[interfaces]]` header. A strict TOML reader rejects it at line 79. That file is not in this diff.

### D. Executable surface

Not scored. This pass did not run gtest and did not read test bodies.

The connector forward `.cpp` projects modeling results into `MatmulWire` and `ArrangeWire`. It does not host a numeric kernel of its own. `protocol_adapt_reverse.hpp` defines `reverse_noop`. MKL and cuBLAS remain the unlinked skeletons recorded before this slice.

### E. Mirror and dummy

No missing `impl/` or `test/` directory among the 108 site directories. The three new connector sites each have `DUMMY.md` and no other test file. Each of the 15 presentation sites has a `*_test.cpp` file. Those bodies were not read. `layout_dense_contiguous` remains DUMMY-only. The older DUMMY-only directories recorded in record_023 are unchanged.

### F. RBAC

No `AUTHORIZED` stamp on any `.prg` or `.rg`. The three `FRACTURE_VERIFY` leaves are the fracture state. Every `human_audit` is PENDING, including the 18 new contracts. No proto write from this audit.

## 3. Findings

P0: none. No presentation file includes another Domain directory. The connector header does not include `impl/modeling`. `cytnx_modeling` is a PRIVATE link of the connector target. No forged AUTHORIZED.

P1:

1. `facade_unitensor_shell` is `role = "PORT"` and `facade_unitensor_shell.hpp` defines `class UniTensor` with methods. Sec. 1.1.4 limits PORT signatures to PURE_DTO, PRIMITIVE, or OPAQUE_HANDLE. The shell `.rg` registers seven symbols. The header also declares methods defined in other facade sites.
2. Twenty-two includes are absent from the paired `.rg`. The file list is in section B. Sibling adapter includes are ops to matmul and access, wrap to ops, access, and convert, and factory to access. Arith and label include `facade_unitensor_state.hpp` with no whitelist row. `protocol_adapt_forward.cpp` includes `array_algo_arrange.hpp` and defines `adapt_forward_sort`, `adapt_forward_concatenate`, `adapt_forward_vstack`, and `adapt_forward_hstack`, none of which is an `[[interfaces]]` symbol.
3. Nine facade `.rg` files register only `::apply`. The symbol list is in section B. Access, arith, and convert name real symbols, and their `.trg` files do not index calls. Fourteen new `.trg` files contain a bare `[[edges]]` table with zero of the 12 required keys.
4. New named spans are 2 exact, 8 wrapped, and 4 miss, out of 14. The four misses are `modeling::matmul_owned` at `protocol_adapt_forward.trg` line 19 (call at line 25), `require_init` at `facade_unitensor_shell.trg` lines 208 and 152, and `identity_layout` at line 87. The `rank` exact row is a token hit on the error string at line 12. `left.rank()` is line 11.
5. `build_graph_compose.trg` `source_digest` does not match the edited `CMakeLists.txt`.

P2:

1. Ten older `.trg` files still use `bond_id = "LOCAL"`. This slice adds five rows on `facade_unitensor_layout.trg` and four rows on `facade_unitensor_shell.trg`. `LOCAL` is not a PORT row on the plane census.
2. `facade_unitensor_access.rg` and `facade_unitensor_layout.rg` whitelist `facade_unitensor_state.hpp` as `SAME_PLANE_PORT`. The shell `.rg` marks that file `LOCAL_SITE`. The container state is a cross-site header where the whitelist names it.
3. `facade_cpp` encodes the language. `plane_id` stays `@P_presentation`. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` still encode product names.
4. `protocol_adapt_reverse.hpp` defines `reverse_noop` while its `.rg` symbol is `protocol_adapt_reverse::apply`. The three new connector test directories hold `DUMMY.md`. `layout_dense_contiguous` remains DUMMY-only. The parent fastpath directory and `kernel_host_native` still keep `DUMMY.md`.
5. Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still do not sit on the child `.prg` that owns the vendor site. MKL and cuBLAS remain unlinked skeletons.
6. `array_svd_operate.rg` still lacks a second `[[interfaces]]` header at line 79. That file is unchanged in this diff and is not a score input.

Test oracles, Cross-port labels, and the record_019 / record_020 layout rows are not findings in this record.

## 4. Scores

| Metric | record_023 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.92 | 0.74 | The old span table is still 144 exact, 0 wrapped, 0 miss, and the 18 new digests match. The new slice leaves 22 includes, the `::apply` placeholders, the bare `[[edges]]` tables, and a 2/8/4 span table outside the contract union. `build_graph_compose` is the one stale digest. The score stays above the record_001 leak because presentation does not include another Domain. |
| Draft Iteration Autonomy | 0.97 | 0.95 | The slice stayed DRAFT / PENDING. The plane, the connector, and both ssot bindings are registered. Nine facade sites still have placeholder interface rows. Test oracle strength was not scored. |
| Boundary Trip Precision | 0.84 | 0.72 | The macro trip held. The connector and both ssot bindings are registered, the connector header does not include modeling, and presentation includes stay on ssot and that connector. The micro trip did not. The 22 unlisted includes compile, and access plus layout contract the private state header. |
| Mirror and Dummy Compliance | 0.91 | 0.91 | Every site directory has `proto/`, `impl/`, and `test/`. The three new connector sites are DUMMY-only. `layout_dense_contiguous` and the older DUMMY files remain. Test bodies were not read. |
| Skill Dispatch and Schema Hit Rate | 0.86 | 0.78 | Roles stay in the closed set. New stems stay three segments. Both new top law packs carry sections 0-6, and the child region inherits by `parent_cka`. Bare `[[edges]]` rows, `::apply` placeholders, and a method-bearing PORT site miss that schema. |
| Tier 0 Audit and Reopen Friction | 0.89 | 0.84 | Authorization is unchanged: 105 DRAFT, 3 FRACTURE_VERIFY, none AUTHORIZED. The `.rg` surface for the nine placeholder sites does not describe the implementation a human would freeze. |

## 5. Readiness

The plane, the connector, and the two ssot bindings can stay. Further DRAFT work on other planes may proceed when that work does not depend on this facade. Sec. 2.1 still allows an incremental census-first slice while `state` stays DRAFT. A slice that edits a `target_node` file rebuilds that digest in the same pass. `build_graph_compose` is already one such stale digest.

Further behavior work on this facade waits for a repair slice. That slice retargets `facade_unitensor_shell` off `PORT`, or splits a real DTO from `UniTensor`. It replaces the nine `::apply` rows with the symbols the impl defines. It replaces each bare `[[edges]]` table with 12-key spans, or with an empty `[[edges]] = []` where the site truly has no callee. It whitelists or removes the 22 includes. It rebuilds the `build_graph_compose` digest. Census and `.rg` stay ahead of `.trg`, and `.trg` stays ahead of `impl/`.

Do not treat the tree as ready for Tier 0 freeze or `AUTHORIZED`. Every `human_audit` is still PENDING. The P1 rows in section 3 are open. `binding_py` and any further facade methods wait until those rows are closed.

This pass does not clear the record_019 or record_020 layout verdicts. A registered connector is not a statement that a kernel matches baseline storage order.

## 6. Handoff

Do not stamp AUTHORIZED. Leave the LOCAL bond ids, the whitelisted `facade_unitensor_state.hpp` rows, the `facade_cpp` directory name, the `reverse_noop` adapter, the technology-named vendor directories, the DUMMY-only sites, the parent/child kernel PORT split, and the unlinked MKL and cuBLAS skeletons as open P2 until a slice actually touches them. `array_svd_operate.rg` stays a pre-existing TOML defect and is not part of this slice. This record does not score tests and does not change numerical kernels.
