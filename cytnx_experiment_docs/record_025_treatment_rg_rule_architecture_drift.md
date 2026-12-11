# Record 025: Treatment RG Rule-Architecture Drift

## 0. Scope

Independent architecture audit of the working tree after record_024. record_024 is not rewritten. Records 019 and 020 are layout verdicts. Their MATCH and FAIL rows are not findings here and are not the score baseline. Comparison baseline is record_024 (0.74 / 0.95 / 0.72 / 0.91 / 0.78 / 0.84).

Standards are the record_001 A-F axes and the six 0.0-1.0 metrics. Living law is the three `.cursor/rules` files. This pass did not load `docs/rfc/` as law, did not edit `proto/`, `impl/`, or `test/`, and did not stamp AUTHORIZED.

Test oracles were not scored. No gtest was run. Test bodies were not read. Cross-port fixtures, reconstruct checks, private vectors, and LAPACK row versus column calls do not move Autonomy, Trip, or Drift.

Branch at audit time: `experiment/layout`. HEAD: `5369b3a9`. The expansion is uncommitted. Touched tracked files are `proto/root_space_bind.prg`, `proto/packaging/build_graph_compose/build_graph_compose.trg`, and `impl/packaging/build_graph_compose/CMakeLists.txt`. New trees remain `proto/presentation/`, `impl/presentation/`, `test/presentation/`, and the three mirrors of `connectors/conn_presentation_modeling/`.

Recounted here: 20 `.prg`, 113 `.rg`, 113 `.trg`. `prg_kind` is SPACE_PRG on `proto/root_space_bind.prg` and PLANE_PRG on the other 19. Roles are DOMAIN_CORE 43, PORT 24, ADAPTER 46. No contract sits outside `proto/`. States are DRAFT on 110 contracts and FRACTURE_VERIFY on the three fastpath leaves. Every `human_audit` is PENDING. `source_digest` matches on 113/113. The inherited span scan of the pre-presentation edges is 144 exact, 0 wrapped, and 0 miss, out of 144. The presentation and `conn_presentation_modeling` edges that name a callee are 15 exact, 0 wrapped, and 4 miss, out of 19. Forty-seven old `.trg` files still have no callee row. Fourteen `.trg` files under the new trees contain a bare `[[edges]]` table with none of the 12 required keys.

## 1. What moved since record 024

| Area | record_024 | This tree |
|---|---|---|
| Planes | 7 domain/SSOT plus 7 connectors | same seven plus seven |
| `.prg` | 20 | 20 |
| Site pairs | 108 | 113 |
| Census `[[sites]]` rows | 105 plus 3 fracture leaves | 110 plus 3 fracture leaves |
| Roles | 43 / 23 / 42 | 43 / 24 / 46 |
| Digests | 107/108 | 113/113 |
| Span scan | old 144 exact; new named 2 exact, 8 wrapped, 4 miss of 14 | old 144 exact; new named 15 exact, 0 wrapped, 4 miss of 19 |
| Added sites | 15 facade plus 3 connector | 20 facade plus 3 connector |
| `::apply` facade rows | 9 | 6 |
| Unlisted includes | 22 | 30 |
| Authorization | DRAFT / PENDING, three FRACTURE_VERIFY | unchanged |

No plane id and no connector id was added. The planes remain `@P_ssot`, `@P_packaging`, `@P_modeling`, `@P_planner`, `@P_memory_layout`, `@P_kernel_backend`, and `@P_presentation`. The connectors remain the record_023 six plus `conn_presentation_modeling`. The ssot rows remain `bind_presentation_ssot` and `bind_conn_presentation_modeling_ssot`. `@P_ssot` remains the DAG sink.

The five new sites sit under `facade_cpp`. `facade_bond_space` is PORT. `facade_unitensor_block`, `facade_unitensor_contract`, `facade_unitensor_fermion`, and `facade_unitensor_factory` are ADAPTER. DOMAIN_CORE stayed 43. PORT grew by 1. ADAPTER grew by 4. `[[sites]]` grew by those 5 rows (105 to 110). The three `_topo_handlers` files remain fracture micro-contracts outside `[[sites]]`. Their states stay FRACTURE_VERIFY.

New census edges on `facade_cpp_region.prg` are `edge_bond_to_unitensor`, `edge_shell_to_bond`, `edge_label_to_bond`, `edge_layout_to_bond`, `edge_block_to_unitensor`, `edge_block_to_bond`, `edge_contract_to_unitensor`, `edge_fermion_to_unitensor`, `edge_ufactory_to_unitensor`, `edge_access_to_bond`, `edge_arith_to_bond`, `edge_wrap_to_bond`, and `edge_ufactory_to_bond`. The earlier star, fourteen ADAPTER sites each with one PORT edge to `facade.unitensor.shell`, is still there. The new edges add a second hub, `facade_bond_space`, and edges from shell, label, layout, block, access, arith, wrap, and factory toward that hub.

The five new pairs match the census on `impl_file`, `role`, and `cka_binding`. Site stems stay three-segment snake_case. Every site directory has an `impl/` counterpart and a `test/` counterpart. New impl files are ASCII. None exceeds 800 lines. `facade_unitensor_shell.cpp` is 684 lines. `facade_unitensor_layout.cpp` is 401. `facade_unitensor_wrap.cpp` is 460. `facade_unitensor_shell.hpp` is 313.

`build_graph_compose.trg` was rebuilt. Its `source_digest` matches `impl/packaging/build_graph_compose/CMakeLists.txt`. `array_svd_operate.rg` still has a second interface block with no `[[interfaces]]` header, so a strict TOML reader rejects it at line 79. The `target_node` bytes of `array_svd_operate.hpp` still match that `.trg` digest. That file is not in this diff.

`cytnx_presentation` compiles the previous 15 facade `.cpp` files plus `facade_bond_space.cpp`, `facade_unitensor_block.cpp`, `facade_unitensor_contract.cpp`, `facade_unitensor_fermion.cpp`, and `facade_unitensor_factory.cpp`. It links `PUBLIC cytnx_ssot` and `PUBLIC cytnx_conn_presentation_modeling`. `cytnx_conn_presentation_modeling` still compiles `protocol_adapt_forward.cpp` and links `PRIVATE cytnx_modeling`. `protocol_adapt_forward.hpp` includes only the connector schema header.

Closed since record_024:

- The packaging digest matches.
- `facade_unitensor_label`, `facade_unitensor_store`, and `facade_unitensor_wrap` name real `UniTensor` symbols. Facade `::apply` rows fell from 9 to 6.
- Named spans under the new trees have 0 wrapped rows. Record_024 had 8.
- `protocol_adapt_forward.rg` registers `adapt_forward_contract_pair`, `adapt_forward_contract_diag`, `adapt_forward_contract_fermion`, and `adapt_forward_fermion_dual`. It whitelists `unitensor_pair_contract.hpp`, `unitensor_block_operate.hpp`, and `unitensor_fermion_operate.hpp`.

## 2. A-F

### A. Macroscopic orthogonality

The plane set did not grow. No file under `impl/presentation` includes `impl/modeling`, `impl/kernel_backend`, `impl/planner`, `impl/memory_layout`, or `impl/packaging`. Presentation includes that leave the plane go to `impl/ssot/` or to `impl/connectors/conn_presentation_modeling/`.

The connector `.cpp` remains the modeling include site. The six older modeling headers stay on `protocol_adapt_forward.rg`, and the three new UniTensor headers above are on that whitelist with `source_kind = "CROSS_PLANE_CONNECTOR"` and `bond_id = "conn_presentation_modeling"`. `array_algo_arrange.hpp` is still absent from the whitelist. `adapt_forward_sort`, `adapt_forward_concatenate`, `adapt_forward_vstack`, and `adapt_forward_hstack` are still absent from `[[interfaces]]`. The include direction is still the connector. The header does not publish modeling types.

### B. Contract honesty

Every `source_digest` matches, 113/113. The record_024 miss on `build_graph_compose` is closed.

The pre-presentation callee scan is unchanged: 144 exact, 0 wrapped, 0 miss. The scan rule is the record_021 rule. A row is exact when the callee token sits on `caller_line`. It is wrapped when the token sits on the next line or the line after that. Otherwise it is a miss.

The 19 named rows under presentation and `conn_presentation_modeling` are 15 exact, 0 wrapped, and 4 miss.

- Miss: `protocol_adapt_forward.trg` records `modeling::matmul_owned` at line 19. That line is a signature fragment, `const ssot::RankNLayout& layout_b, const void* a,`. The token is not on that line or the next two.
- Miss: `facade_unitensor_factory.trg` records `cytnx::UniTensor::init` at line 17. That line is the `zeros` signature.
- Miss: `facade_unitensor_contract.trg` records `conn_presentation_modeling::adapt_forward_contract_pair` at line 107. That line is the `UniTensor::contract` signature.
- Miss: `facade_unitensor_fermion.trg` records `cytnx::UniTensor::twist_` at line 46. That line is the `fermion_twists_` signature.

Fourteen `.trg` files hold a bare `[[edges]]` table. The keys are absent. That shape is not the empty `[[edges]] = []` table record_023 counted as a lawful no-callee file. The fourteen files are `facade_algo_arrange`, `facade_array_factory`, `facade_linalg_ops`, `facade_linop_apply`, `facade_physics_array`, `facade_random_fill`, `facade_unitensor_access`, `facade_unitensor_arith`, `facade_unitensor_convert`, `facade_unitensor_label`, `facade_unitensor_store`, `facade_unitensor_wrap`, `protocol_adapt_reverse`, and `protocol_schema_define`.

Six of those facade `.rg` files still register a single `::apply` symbol that the impl does not define: `facade_algo_arrange`, `facade_array_factory`, `facade_linalg_ops`, `facade_linop_apply`, `facade_physics_array`, and `facade_random_fill`. Access, arith, convert, label, store, and wrap now name real `UniTensor` symbols, and their `.trg` files still do not index calls.

Thirty `#include "..."` lines are absent from the paired `.rg`:

- `facade_unitensor_factory.cpp` -> `facade_unitensor_access.hpp`, `schema_error_define.hpp`
- `facade_unitensor_contract.cpp` -> `schema_error_define.hpp`
- `facade_unitensor_arith.cpp` -> `facade_unitensor_state.hpp`, `facade_unitensor_layout.hpp`
- `facade_linalg_ops.cpp` -> `facade_linalg_matmul.hpp`, `facade_unitensor_access.hpp`, `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `facade_array_factory.cpp` -> `facade_unitensor_access.hpp`, `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `facade_unitensor_convert.cpp` -> `facade_unitensor_layout.hpp`
- `facade_random_fill.cpp` -> `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `facade_unitensor_fermion.cpp` -> `facade_unitensor_layout.hpp`
- `facade_linalg_matmul.cpp` -> `schema_error_define.hpp`
- `facade_unitensor_wrap.cpp` -> `facade_unitensor_state.hpp`, `facade_linalg_ops.hpp`, `facade_unitensor_access.hpp`, `facade_unitensor_convert.hpp`, `facade_unitensor_layout.hpp`, `protocol_adapt_forward.hpp`
- `facade_algo_arrange.cpp` -> `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `protocol_adapt_forward.cpp` -> `array_algo_arrange.hpp`
- `protocol_schema_define.hpp` -> `schema_dtype_define.hpp`, `schema_error_define.hpp`, `schema_layout_define.hpp`, `schema_tensor_define.hpp`

Label's include of `facade_unitensor_state.hpp` is now a whitelist row. Record_024 counted it as unlisted.

### C. Census and fracture shape

Registered `SAME_PLANE_PORT` bond ids on the new `.rg` files are census `edge_id` values. Registered `SSOT_TYPE_REF` bond ids are `bind_presentation_ssot` or `bind_conn_presentation_modeling_ssot`. Registered `CROSS_PLANE_CONNECTOR` bond ids are `conn_presentation_modeling`. The census rows are internally consistent. The impl mesh is wider than those rows: the 30 includes in section B have no whitelist line.

`facade_unitensor_shell` remains `role = "PORT"` and `facade_unitensor_shell.hpp` defines `class UniTensor` with methods. `facade_bond_space` is a second PORT. `facade_bond_space.hpp` defines `class Bond`, `class Symmetry`, `class Accessor`, and `class Scalar`, each with methods. Sec. 1.1.4 limits PORT signatures to PURE_DTO, PRIMITIVE, or OPAQUE_HANDLE. The shell `.rg` imports `facade_bond_space.hpp` as `SAME_PLANE_PORT` on `edge_shell_to_bond`, and the shell header includes that file. Sec. 1.1.1: a site whose role is PORT imports `PURE_INTERFACE` or `TYPE_ALIAS` from the other site. A concrete class on that import is `ERR_DIRECT_LOGIC_COUPLING`.

`facade_unitensor_state.hpp` is `LOCAL_SITE` on the shell `.rg`. The same file is `SAME_PLANE_PORT` on `facade_unitensor_access`, `facade_unitensor_layout`, `facade_unitensor_label`, `facade_unitensor_block`, `facade_unitensor_contract`, and `facade_unitensor_fermion`. Arith and wrap include it with no row. The container state is a cross-site header on every site that names it except the shell.

`bond_id = "LOCAL"` is still not a census PORT id. The record_023 file set is unchanged at 10 files. This tree also has 5 LOCAL rows on `facade_unitensor_layout.trg`, 4 on `facade_unitensor_shell.trg`, 1 on `facade_bond_space.trg`, and 1 on `facade_unitensor_fermion.trg`.

Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still sit on `kernel_backend_dispatch.prg`. Vendor site rows still sit on the child `.prg`. The three fracture leaves are unchanged. `facade_cpp` encodes the language in the subplane directory. `plane_id` stays `@P_presentation`. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` stay directory names under `@P_kernel_backend`.

### D. Executable surface

Not scored. This pass did not run gtest and did not read test bodies.

The connector forward `.cpp` projects modeling results into wire structs. It does not host a numeric kernel of its own. `protocol_adapt_reverse.hpp` defines `reverse_noop`. MKL and cuBLAS remain the unlinked skeletons recorded before this slice.

### E. Mirror and dummy

No missing `impl/` or `test/` directory among the 113 site directories. The three connector sites under `conn_presentation_modeling` each have `DUMMY.md`. Each presentation site has a `*_test.cpp` file. Those bodies were not read. `layout_dense_contiguous` remains DUMMY-only. The older DUMMY-only directories recorded in record_023 are unchanged.

### F. RBAC

No `AUTHORIZED` stamp on any `.prg` or `.rg`. The three `FRACTURE_VERIFY` leaves are the fracture state. Every `human_audit` is PENDING, including the 5 new contracts. No proto write from this audit.

## 3. Findings

P0: none. No presentation file includes another Domain directory. The connector header does not include `impl/modeling`. `cytnx_modeling` is a PRIVATE link of the connector target. No forged AUTHORIZED.

P1:

1. `facade_unitensor_shell` is `role = "PORT"` and defines `class UniTensor` with methods. `facade_bond_space` is `role = "PORT"` and defines `Bond`, `Symmetry`, `Accessor`, and `Scalar` with methods. Sec. 1.1.4. The shell imports `facade_bond_space.hpp` on `edge_shell_to_bond`. Sec. 1.1.1 forbids a PORT site from importing a concrete class.
2. Thirty includes are absent from the paired `.rg`. The file list is in section B. `protocol_adapt_forward.cpp` includes `array_algo_arrange.hpp` and defines `adapt_forward_sort`, `adapt_forward_concatenate`, `adapt_forward_vstack`, and `adapt_forward_hstack`, none of which is an `[[interfaces]]` symbol.
3. Six facade `.rg` files register only `::apply`. The symbol list is in section B. Access, arith, convert, label, store, and wrap name real symbols, and their `.trg` files do not index calls. Fourteen `.trg` files contain a bare `[[edges]]` table with zero of the 12 required keys.
4. Named spans under the new trees are 15 exact, 0 wrapped, and 4 miss, out of 19. The four misses are in section B.
5. `facade_unitensor_state.hpp` is whitelisted as `SAME_PLANE_PORT` on access, layout, label, block, contract, and fermion. Arith and wrap include it with no row. The shell `.rg` marks that file `LOCAL_SITE`.

P2:

1. Ten older `.trg` files still use `bond_id = "LOCAL"`. This tree also has 5 rows on `facade_unitensor_layout.trg`, 4 on `facade_unitensor_shell.trg`, 1 on `facade_bond_space.trg`, and 1 on `facade_unitensor_fermion.trg`. `LOCAL` is not a PORT row on the plane census.
2. `facade_cpp` encodes the language. `plane_id` stays `@P_presentation`. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` still encode product names.
3. `protocol_adapt_reverse.hpp` defines `reverse_noop` while its `.rg` symbol is `protocol_adapt_reverse::apply`. The three connector test directories hold `DUMMY.md`. `layout_dense_contiguous` remains DUMMY-only. The parent fastpath directory and `kernel_host_native` still keep `DUMMY.md`.
4. Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still do not sit on the child `.prg` that owns the vendor site. MKL and cuBLAS remain unlinked skeletons.
5. `facade_unitensor_shell.cpp` is 684 lines. It is under `L_max` of 800. The next behavior added to that file crosses the fracture line in Sec. 1.2.6.
6. `array_svd_operate.rg` still lacks a second `[[interfaces]]` header at line 79. That file is unchanged in this diff and is not a score input. Its digest still matches.

Test oracles, Cross-port labels, and the record_019 / record_020 layout rows are not findings in this record.

## 4. Scores

| Metric | record_024 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.74 | 0.74 | Digests rose from 107/108 to 113/113. Named spans under the new trees rose from 2 exact, 8 wrapped, 4 miss of 14 to 15 exact, 0 wrapped, 4 miss of 19. Unlisted includes rose from 22 to 30, and 14 bare tables still hide real symbols. The two movements cancel. |
| Draft Iteration Autonomy | 0.95 | 0.93 | The slice stayed DRAFT / PENDING and censused the five sites. It added block, contract, fermion, factory, and bond behavior on top of the unrepaired bare tables. Test oracle strength was not scored. |
| Boundary Trip Precision | 0.72 | 0.70 | The macro trip held. Presentation includes stay on ssot and `conn_presentation_modeling`, and the connector header does not include modeling. The micro trip is wider. A PORT site includes another PORT site's concrete classes, and the 30 unlisted includes compile. |
| Mirror and Dummy Compliance | 0.91 | 0.91 | Every site directory has `proto/`, `impl/`, and `test/`. The three connector sites are DUMMY-only. `layout_dense_contiguous` and the older DUMMY files remain. Test bodies were not read. |
| Skill Dispatch and Schema Hit Rate | 0.78 | 0.76 | Roles stay in the closed set. New stems stay three segments. Both top law packs still carry sections 0-6, and the child region inherits by `parent_cka`. `facade_bond_space` repeats the method-bearing PORT shape. Bare `[[edges]]` rows and six `::apply` placeholders remain. |
| Tier 0 Audit and Reopen Friction | 0.84 | 0.85 | Authorization is unchanged: 110 DRAFT, 3 FRACTURE_VERIFY, none AUTHORIZED. Label, store, wrap, bond, block, contract, fermion, and factory `.rg` files now name real symbols. Six facade `.rg` files are still `::apply`. |

## 5. Readiness

The plane, the connector, and the two ssot bindings can stay. Further DRAFT work on other planes may proceed when that work does not depend on this facade. Sec. 2.1 still allows an incremental census-first slice while `state` stays DRAFT. A slice that edits a `target_node` file rebuilds that digest in the same pass. `build_graph_compose` is no longer a stale digest.

Further behavior work on this facade waits for a repair slice. That slice retargets `facade_unitensor_shell` and `facade_bond_space` off `PORT`, or splits real DTOs from `UniTensor`, `Bond`, `Symmetry`, `Accessor`, and `Scalar`. It replaces the six `::apply` rows with the symbols the impl defines. It replaces each bare `[[edges]]` table with 12-key spans, or with an empty `[[edges]] = []` where the site truly has no callee. It whitelists or removes the 30 includes. It registers the four arrange functions. It moves the four miss rows onto the call. Census and `.rg` stay ahead of `.trg`, and `.trg` stays ahead of `impl/`. `facade_unitensor_shell.cpp` is fractured before it crosses 800 lines.

Do not treat the tree as ready for Tier 0 freeze or `AUTHORIZED`. Every `human_audit` is still PENDING. The P1 rows in section 3 are open. `binding_py` and any further facade methods wait until those rows are closed.

This pass does not clear the record_019 or record_020 layout verdicts. A registered connector is not a statement that a kernel matches baseline storage order.

## 6. Handoff

Do not stamp AUTHORIZED. Leave the LOCAL bond ids, the whitelisted `facade_unitensor_state.hpp` rows, the `facade_cpp` directory name, the `reverse_noop` adapter, the technology-named vendor directories, the DUMMY-only sites, the parent/child kernel PORT split, and the unlinked MKL and cuBLAS skeletons as open P2 until a slice actually touches them. `array_svd_operate.rg` stays a pre-existing TOML defect and is not part of this slice. This record does not score tests and does not change numerical kernels.
