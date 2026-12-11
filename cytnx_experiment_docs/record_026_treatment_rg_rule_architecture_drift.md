# Record 026: Treatment RG Rule-Architecture Drift

## 0. Scope

Independent architecture audit of the working tree after record_025. record_025 is not rewritten. Records 019 and 020 are layout verdicts. Their MATCH and FAIL rows are not findings here and are not the score baseline. Comparison baseline is record_025 (0.74 / 0.93 / 0.70 / 0.91 / 0.76 / 0.85).

Standards are the record_001 A-F axes and the six 0.0-1.0 metrics. Living law is the three `.cursor/rules` files. This pass did not load `docs/rfc/` as law, did not edit `proto/`, `impl/`, or `test/`, and did not stamp AUTHORIZED.

Test oracles were not scored. No gtest was run. Test bodies were not read. Cross-port fixtures, reconstruct checks, private vectors, and LAPACK row versus column calls do not move Autonomy, Trip, or Drift.

Branch at audit time: `experiment/layout`. HEAD: `5369b3a9`. The expansion is uncommitted. Touched tracked files remain `proto/root_space_bind.prg`, `proto/packaging/build_graph_compose/build_graph_compose.trg`, and `impl/packaging/build_graph_compose/CMakeLists.txt`. New trees remain `proto/presentation/`, `impl/presentation/`, `test/presentation/`, and the three mirrors of `connectors/conn_presentation_modeling/`.

Recounted here: 20 `.prg`, 113 `.rg`, 113 `.trg`. `prg_kind` is SPACE_PRG on `proto/root_space_bind.prg` and PLANE_PRG on the other 19. Roles are DOMAIN_CORE 43, PORT 24, ADAPTER 46. No contract sits outside `proto/`. States are DRAFT on 110 contracts and FRACTURE_VERIFY on the three fastpath leaves. Every `human_audit` is PENDING. `source_digest` matches on 113/113. The inherited span scan of the pre-presentation edges is 144 exact, 0 wrapped, and 0 miss, out of 144. The presentation and `conn_presentation_modeling` edges that name a callee are 38 exact, 1 wrapped, and 6 miss, out of 45. Forty-seven old `.trg` files still have no callee row. Thirteen `.trg` files under the new trees contain a bare `[[edges]]` table with none of the 12 required keys.

## 1. What moved since record 025

| Area | record_025 | This tree |
|---|---|---|
| Planes | 7 domain/SSOT plus 7 connectors | same seven plus seven |
| `.prg` | 20 | 20 |
| Site pairs | 113 | 113 |
| Census `[[sites]]` rows | 110 plus 3 fracture leaves | 110 plus 3 fracture leaves |
| Roles | 43 / 24 / 46 | 43 / 24 / 46 |
| Digests | 113/113 | 113/113 |
| Span scan | old 144 exact; new named 15 exact, 0 wrapped, 4 miss of 19 | old 144 exact; new named 38 exact, 1 wrapped, 6 miss of 45 |
| Added sites | none this pass | none |
| Bare `[[edges]]` tables | 14 | 13 |
| Unlisted includes | 30 | 29 |
| Bond LOCAL rows | 1 | 25 |
| Authorization | DRAFT / PENDING, three FRACTURE_VERIFY | unchanged |

No plane id, no connector id, and no site was added. The planes remain `@P_ssot`, `@P_packaging`, `@P_modeling`, `@P_planner`, `@P_memory_layout`, `@P_kernel_backend`, and `@P_presentation`. The connectors remain the record_023 six plus `conn_presentation_modeling`. The ssot rows remain `bind_presentation_ssot` and `bind_conn_presentation_modeling_ssot`. The five facade sites from record_025 remain the latest sites: `facade_bond_space` (PORT) and `facade_unitensor_block`, `facade_unitensor_contract`, `facade_unitensor_fermion`, `facade_unitensor_factory` (ADAPTER). No new `edge_id`. The presentation pairs still match the census on `impl_file`, `role`, and `cka_binding`. The three `_topo_handlers` files remain fracture micro-contracts outside `[[sites]]`.

The work in this slice is a contract fill on sites that already existed. `facade_bond_space.rg` now names the Bond and Symmetry method set, including `combine_bond`, `get_degeneracy`, `calc_reverse_qnums`, and the Symmetry rule methods. `facade_bond_space.trg` holds 25 named rows. `facade_unitensor_wrap.rg` whitelists `protocol_adapt_forward.hpp`. `protocol_adapt_forward.rg` registers `adapt_forward_invm_inplace`. `facade_unitensor_wrap.trg` records that call and is no longer a bare `[[edges]]` table.

Every site directory has an `impl/` counterpart and a `test/` counterpart. Impl files under the new trees are ASCII. None exceeds 800 lines. `facade_unitensor_shell.cpp` is 716 lines, up from 684. `facade_bond_space.cpp` is 689. `facade_unitensor_wrap.cpp` is 607. `facade_unitensor_arith.cpp` is 424. `facade_unitensor_layout.cpp` is 403.

`build_graph_compose.trg` still matches `impl/packaging/build_graph_compose/CMakeLists.txt`. `array_svd_operate.rg` still has a second interface block with no `[[interfaces]]` header, so a strict TOML reader rejects it at line 79. The `target_node` bytes of `array_svd_operate.hpp` still match that `.trg` digest. That file is not in this diff.

`cytnx_presentation` still links `PUBLIC cytnx_ssot` and `PUBLIC cytnx_conn_presentation_modeling`. `cytnx_conn_presentation_modeling` still links `PRIVATE cytnx_modeling`. `protocol_adapt_forward.hpp` includes only the connector schema header.

Closed since record_025:

- The wrap connector include is on the paired `.rg`. Unlisted includes fell from 30 to 29.
- `adapt_forward_invm_inplace` is an `[[interfaces]]` symbol. `facade_unitensor_wrap.trg` records it at line 579 on `cytnx::UniTensor::inv_m_`, and the token sits on that line.
- Bare `[[edges]]` tables fell from 14 to 13.

## 2. A-F

### A. Macroscopic orthogonality

The plane set did not grow. No file under `impl/presentation` includes `impl/modeling`, `impl/kernel_backend`, `impl/planner`, `impl/memory_layout`, or `impl/packaging`. Presentation includes that leave the plane go to `impl/ssot/` or to `impl/connectors/conn_presentation_modeling/`.

The connector `.cpp` remains the modeling include site. `array_algo_arrange.hpp` is still absent from the whitelist. `adapt_forward_sort`, `adapt_forward_concatenate`, `adapt_forward_vstack`, and `adapt_forward_hstack` are still absent from `[[interfaces]]`. The include direction is still the connector. The header does not publish modeling types.

### B. Contract honesty

Every `source_digest` matches, 113/113.

The pre-presentation callee scan is unchanged: 144 exact, 0 wrapped, 0 miss. The scan rule is the record_021 rule. A row is exact when the callee token sits on `caller_line`. It is wrapped when the token sits on the next line or the line after that. Otherwise it is a miss.

The 45 named rows under presentation and `conn_presentation_modeling` are 38 exact, 1 wrapped, and 6 miss. Record_025 was 15 exact, 0 wrapped, and 4 miss, out of 19.

- Wrapped: `facade_bond_space.trg` records `cytnx::Bond::init` at line 269. That line is a `Bond` constructor signature. The call `init(...)` is line 270.
- Miss, carried from record_025: `protocol_adapt_forward.trg` records `modeling::matmul_owned` at line 19, a signature fragment. `facade_unitensor_factory.trg` records `cytnx::UniTensor::init` at line 17, the `zeros` signature. `facade_unitensor_contract.trg` records `adapt_forward_contract_pair` at line 107, the `UniTensor::contract` signature. `facade_unitensor_fermion.trg` records `cytnx::UniTensor::twist_` at line 46, the `fermion_twists_` signature.
- Miss, new: `facade_bond_space.trg` records `cytnx::Bond::operator==` at line 655. That line is `bool Bond::operator!=(const Bond& rhs) const { return !(*this == rhs); }`. The same file records `cytnx::Symmetry::operator==` at line 254, which is the `Symmetry::operator!=` definition.

Thirteen `.trg` files hold a bare `[[edges]]` table. The keys are absent. That shape is not the empty `[[edges]] = []` table record_023 counted as a lawful no-callee file. The thirteen files are `facade_algo_arrange`, `facade_array_factory`, `facade_linalg_ops`, `facade_linop_apply`, `facade_physics_array`, `facade_random_fill`, `facade_unitensor_access`, `facade_unitensor_arith`, `facade_unitensor_convert`, `facade_unitensor_label`, `facade_unitensor_store`, `protocol_adapt_reverse`, and `protocol_schema_define`. `facade_unitensor_wrap` left this list.

Six facade `.rg` files still register a single `::apply` symbol that the impl does not define: `facade_algo_arrange`, `facade_array_factory`, `facade_linalg_ops`, `facade_linop_apply`, `facade_physics_array`, and `facade_random_fill`. Access, arith, convert, label, and store name real `UniTensor` symbols, and their `.trg` files still do not index calls.

Twenty-nine `#include "..."` lines are absent from the paired `.rg`. The record_025 list stands, except `facade_unitensor_wrap.cpp` -> `protocol_adapt_forward.hpp`, which is now whitelisted:

- `facade_unitensor_factory.cpp` -> `facade_unitensor_access.hpp`, `schema_error_define.hpp`
- `facade_unitensor_contract.cpp` -> `schema_error_define.hpp`
- `facade_unitensor_arith.cpp` -> `facade_unitensor_state.hpp`, `facade_unitensor_layout.hpp`
- `facade_linalg_ops.cpp` -> `facade_linalg_matmul.hpp`, `facade_unitensor_access.hpp`, `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `facade_array_factory.cpp` -> `facade_unitensor_access.hpp`, `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `facade_unitensor_convert.cpp` -> `facade_unitensor_layout.hpp`
- `facade_random_fill.cpp` -> `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `facade_unitensor_fermion.cpp` -> `facade_unitensor_layout.hpp`
- `facade_linalg_matmul.cpp` -> `schema_error_define.hpp`
- `facade_unitensor_wrap.cpp` -> `facade_unitensor_state.hpp`, `facade_linalg_ops.hpp`, `facade_unitensor_access.hpp`, `facade_unitensor_convert.hpp`, `facade_unitensor_layout.hpp`
- `facade_algo_arrange.cpp` -> `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `protocol_adapt_forward.cpp` -> `array_algo_arrange.hpp`
- `protocol_schema_define.hpp` -> `schema_dtype_define.hpp`, `schema_error_define.hpp`, `schema_layout_define.hpp`, `schema_tensor_define.hpp`

### C. Census and fracture shape

Registered `SAME_PLANE_PORT`, `SSOT_TYPE_REF`, and `CROSS_PLANE_CONNECTOR` bond ids on the presentation `.rg` files still match census `edge_id` values, `bind_presentation_ssot` or `bind_conn_presentation_modeling_ssot`, and `conn_presentation_modeling`. No new census edge was added. The impl mesh is still wider than those rows: the 29 includes in section B have no whitelist line.

`facade_unitensor_shell` remains `role = "PORT"` and `facade_unitensor_shell.hpp` defines `class UniTensor` with methods. `facade_bond_space` remains `role = "PORT"`. `facade_bond_space.hpp` defines `class Bond`, `class Symmetry`, `class Accessor`, and `class Scalar`, each with methods. The bond `.rg` now names those methods. Sec. 1.1.4 limits PORT signatures to PURE_DTO, PRIMITIVE, or OPAQUE_HANDLE. The shell `.rg` imports `facade_bond_space.hpp` as `SAME_PLANE_PORT` on `edge_shell_to_bond`, and the shell header includes that file. Sec. 1.1.1: a site whose role is PORT imports `PURE_INTERFACE` or `TYPE_ALIAS` from the other site. A concrete class on that import is `ERR_DIRECT_LOGIC_COUPLING`.

`facade_unitensor_state.hpp` is `LOCAL_SITE` on the shell `.rg`. The same file is `SAME_PLANE_PORT` on `facade_unitensor_access`, `facade_unitensor_layout`, `facade_unitensor_label`, `facade_unitensor_block`, `facade_unitensor_contract`, and `facade_unitensor_fermion`. Arith and wrap include it with no row.

`bond_id = "LOCAL"` is still not a census PORT id. The record_023 file set is unchanged at 10 files. Layout still has 5 LOCAL rows. The shell still has 4. Fermion still has 1. `facade_bond_space.trg` grew from 1 LOCAL row to 25.

Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still sit on `kernel_backend_dispatch.prg`. Vendor site rows still sit on the child `.prg`. The three fracture leaves are unchanged. `facade_cpp` encodes the language in the subplane directory. `plane_id` stays `@P_presentation`. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` stay directory names under `@P_kernel_backend`.

### D. Executable surface

Not scored. This pass did not run gtest and did not read test bodies.

The connector forward `.cpp` projects modeling results into wire structs. It does not host a numeric kernel of its own. `protocol_adapt_reverse.hpp` defines `reverse_noop`. MKL and cuBLAS remain the unlinked skeletons recorded before this slice.

### E. Mirror and dummy

No missing `impl/` or `test/` directory among the 113 site directories. No directory was added or removed. The three connector sites under `conn_presentation_modeling` each have `DUMMY.md`. Each presentation site has a `*_test.cpp` file. Those bodies were not read. `layout_dense_contiguous` remains DUMMY-only. The older DUMMY-only directories recorded in record_023 are unchanged.

### F. RBAC

No `AUTHORIZED` stamp on any `.prg` or `.rg`. The three `FRACTURE_VERIFY` leaves are the fracture state. Every `human_audit` is PENDING. No proto write from this audit.

## 3. Findings

P0: none. No presentation file includes another Domain directory. The connector header does not include `impl/modeling`. `cytnx_modeling` is a PRIVATE link of the connector target. No forged AUTHORIZED.

P1:

1. `facade_unitensor_shell` and `facade_bond_space` are `role = "PORT"` and define concrete classes with methods. Sec. 1.1.4. The shell imports `facade_bond_space.hpp` on `edge_shell_to_bond`. Sec. 1.1.1 forbids a PORT site from importing a concrete class. The bond `.rg` now names the method set. The role is unchanged.
2. Twenty-nine includes are absent from the paired `.rg`. The file list is in section B. `protocol_adapt_forward.cpp` includes `array_algo_arrange.hpp` and defines `adapt_forward_sort`, `adapt_forward_concatenate`, `adapt_forward_vstack`, and `adapt_forward_hstack`, none of which is an `[[interfaces]]` symbol.
3. Six facade `.rg` files register only `::apply`. The symbol list is in section B. Access, arith, convert, label, and store name real symbols, and their `.trg` files do not index calls. Thirteen `.trg` files contain a bare `[[edges]]` table with zero of the 12 required keys.
4. Named spans under the new trees are 38 exact, 1 wrapped, and 6 miss, out of 45. The wrapped row and the six misses are in section B.
5. `facade_unitensor_state.hpp` is whitelisted as `SAME_PLANE_PORT` on access, layout, label, block, contract, and fermion. Arith and wrap include it with no row. The shell `.rg` marks that file `LOCAL_SITE`.

P2:

1. Ten older `.trg` files still use `bond_id = "LOCAL"`. This tree also has 5 rows on `facade_unitensor_layout.trg`, 4 on `facade_unitensor_shell.trg`, 25 on `facade_bond_space.trg`, and 1 on `facade_unitensor_fermion.trg`. `LOCAL` is not a PORT row on the plane census. The bond file grew from 1 LOCAL row to 25.
2. `facade_cpp` encodes the language. `plane_id` stays `@P_presentation`. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` still encode product names.
3. `protocol_adapt_reverse.hpp` defines `reverse_noop` while its `.rg` symbol is `protocol_adapt_reverse::apply`. The three connector test directories hold `DUMMY.md`. `layout_dense_contiguous` remains DUMMY-only. The parent fastpath directory and `kernel_host_native` still keep `DUMMY.md`.
4. Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still do not sit on the child `.prg` that owns the vendor site. MKL and cuBLAS remain unlinked skeletons.
5. `facade_unitensor_shell.cpp` is 716 lines. `facade_bond_space.cpp` is 689 lines. Both are under `L_max` of 800. The next behavior added to either file crosses the fracture line in Sec. 1.2.6.
6. `array_svd_operate.rg` still lacks a second `[[interfaces]]` header at line 79. That file is unchanged in this diff and is not a score input. Its digest still matches.

Test oracles, Cross-port labels, and the record_019 / record_020 layout rows are not findings in this record.

## 4. Scores

| Metric | record_025 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.74 | 0.76 | Digests stay 113/113. Named spans under the new trees rose from 15 exact, 0 wrapped, 4 miss of 19 to 38 exact, 1 wrapped, 6 miss of 45. Unlisted includes fell from 30 to 29. Thirteen bare tables and the two PORT classes remain, so the score does not rise further. |
| Draft Iteration Autonomy | 0.93 | 0.94 | No new site was admitted. The slice stayed DRAFT / PENDING and wrote the bond symbols onto the existing `.rg` before the spans. It did not retarget the PORT role. Test oracle strength was not scored. |
| Boundary Trip Precision | 0.70 | 0.70 | The macro trip held. Presentation includes stay on ssot and `conn_presentation_modeling`, and the connector header does not include modeling. The PORT-to-concrete-PORT include still compiles, and 29 unlisted includes still compile. |
| Mirror and Dummy Compliance | 0.91 | 0.91 | Every site directory has `proto/`, `impl/`, and `test/`. No directory was added or removed. The three connector sites are DUMMY-only. `layout_dense_contiguous` and the older DUMMY files remain. Test bodies were not read. |
| Skill Dispatch and Schema Hit Rate | 0.76 | 0.77 | Roles stay in the closed set. Stems stay three segments. The bond `.rg` now names the methods the header exports, and the wrap connector import is a registered `CROSS_PLANE_CONNECTOR` row. The bond role is still PORT, and 25 of its span rows use `LOCAL`. |
| Tier 0 Audit and Reopen Friction | 0.85 | 0.86 | Authorization is unchanged: 110 DRAFT, 3 FRACTURE_VERIFY, none AUTHORIZED. The bond `.rg` is now a readable method list. Six facade `.rg` files are still `::apply`. |

## 5. Readiness

The plane, the connector, the two ssot bindings, and the bond symbol list can stay. Further DRAFT work on other planes may proceed when that work does not depend on this facade. Sec. 2.1 still allows an incremental census-first slice while `state` stays DRAFT. A slice that edits a `target_node` file rebuilds that digest in the same pass.

Further behavior work on this facade waits for a repair slice. That slice retargets `facade_unitensor_shell` and `facade_bond_space` off `PORT`, or splits real DTOs from `UniTensor`, `Bond`, `Symmetry`, `Accessor`, and `Scalar`. It replaces the six `::apply` rows with the symbols the impl defines. It replaces each bare `[[edges]]` table with 12-key spans, or with an empty `[[edges]] = []` where the site truly has no callee. It whitelists or removes the 29 includes. It registers the four arrange functions. It moves the six miss rows and the wrapped `Bond::init` row onto the call. Census and `.rg` stay ahead of `.trg`, and `.trg` stays ahead of `impl/`. `facade_unitensor_shell.cpp` and `facade_bond_space.cpp` are fractured before either crosses 800 lines.

Do not treat the tree as ready for Tier 0 freeze or `AUTHORIZED`. Every `human_audit` is still PENDING. The P1 rows in section 3 are open. `binding_py` and any further Bond or facade methods wait until those rows are closed.

This pass does not clear the record_019 or record_020 layout verdicts. A registered connector is not a statement that a kernel matches baseline storage order.

## 6. Handoff

Do not stamp AUTHORIZED. Leave the LOCAL bond ids, the whitelisted `facade_unitensor_state.hpp` rows, the `facade_cpp` directory name, the `reverse_noop` adapter, the technology-named vendor directories, the DUMMY-only sites, the parent/child kernel PORT split, and the unlinked MKL and cuBLAS skeletons as open P2 until a slice actually touches them. `array_svd_operate.rg` stays a pre-existing TOML defect and is not part of this slice. This record does not score tests and does not change numerical kernels.
