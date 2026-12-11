# Record 027: Treatment RG Rule-Architecture Drift

## 0. Scope

Independent architecture audit of the working tree after record_026. record_026 is not rewritten. Records 019 and 020 are layout verdicts. Their MATCH and FAIL rows are not findings here and are not the score baseline. Comparison baseline is record_026 (0.76 / 0.94 / 0.70 / 0.91 / 0.77 / 0.86).

Standards are the record_001 A-F axes and the six 0.0-1.0 metrics. Living law is the three `.cursor/rules` files. This pass did not load `docs/rfc/` as law, did not edit `proto/`, `impl/`, or `test/`, and did not stamp AUTHORIZED.

Test oracles were not scored. No gtest was run. Test bodies were not read. Cross-port fixtures, reconstruct checks, private vectors, and LAPACK row versus column calls do not move Autonomy, Trip, or Drift. A missing `test/` directory is scored only as the Sec. 1.2.2 mirror.

Branch at audit time: `experiment/layout`. HEAD: `5369b3a9`. The expansion is uncommitted. Touched tracked files are `proto/root_space_bind.prg`, `proto/packaging/build_graph_compose/build_graph_compose.trg`, `impl/packaging/build_graph_compose/CMakeLists.txt`, and the dtype and layout SSOT pairs under `proto/ssot/` plus their two headers under `impl/ssot/`. New trees remain `proto/presentation/`, `impl/presentation/`, `test/presentation/`, and the three mirrors of `connectors/conn_presentation_modeling/`.

Recounted here: 20 `.prg`, 123 `.rg`, 123 `.trg`. `prg_kind` is SPACE_PRG on `proto/root_space_bind.prg` and PLANE_PRG on the other 19. Roles are DOMAIN_CORE 43, PORT 24, ADAPTER 56. No contract sits outside `proto/`. States are DRAFT on 114 contracts and FRACTURE_VERIFY on 9 leaves. Every `human_audit` is PENDING. Every `source_digest` matches its `target_node` bytes. The inherited span scan of the pre-presentation edges is 144 exact, 0 wrapped, and 0 miss, out of 144. The presentation and `conn_presentation_modeling` edges that name a callee are 190 exact, 1 wrapped, and 16 miss, out of 207. Forty-seven old `.trg` files still have no callee row. Nine `.trg` files under the new trees contain a bare `[[edges]]` table with none of the 12 required keys.

## 1. What moved since record 026

| Area | record_026 | This tree |
|---|---|---|
| Planes | 7 domain/SSOT plus 7 connectors | same seven plus seven |
| `.prg` | 20 | 20 |
| Site pairs | 113 | 123 |
| Census `[[sites]]` rows | 110 plus 3 fracture leaves | 114 plus 9 fracture leaves |
| Roles | 43 / 24 / 46 | 43 / 24 / 56 |
| Digests | 113/113 | 123/123 |
| Span scan | old 144 exact; new named 38 exact, 1 wrapped, 6 miss of 45 | old 144 exact; new named 190 exact, 1 wrapped, 16 miss of 207 |
| Added sites | none | 4 ADAPTER sites and 6 fracture leaves |
| Bare `[[edges]]` tables | 13 | 9 |
| Unlisted includes | 29 | 25 |
| Authorization | DRAFT / PENDING, three FRACTURE_VERIFY | 114 DRAFT, 9 FRACTURE_VERIFY, none AUTHORIZED |

No plane id and no connector id was added. The planes remain `@P_ssot`, `@P_packaging`, `@P_modeling`, `@P_planner`, `@P_memory_layout`, `@P_kernel_backend`, and `@P_presentation`. The connectors remain the record_023 six plus `conn_presentation_modeling`. The ssot rows remain `bind_presentation_ssot` and `bind_conn_presentation_modeling_ssot`.

Four new ADAPTER sites sit on `facade_cpp_region.prg`: `facade_storage_bytes`, `facade_network_launch`, `facade_ncon_launch`, and `facade_gncon_launch`. Each is DRAFT, three-segment `cka_binding`, and paired with `.rg` and `.trg`. New census PORT rows are `edge_storage_to_unitensor`, `edge_storage_to_bond`, `edge_network_to_unitensor`, `edge_network_to_bond`, `edge_ncon_to_network`, `edge_ncon_to_unitensor`, `edge_ncon_to_bond`, `edge_gncon_to_unitensor`, and `edge_gncon_to_bond`. The parent mesh also gained `edge_ops_to_arith`, `edge_ops_to_matmul`, `edge_ops_to_linop`, and `edge_wrap_to_ops`.

Six new fracture leaves sit under `_topo_*` and outside `[[sites]]`: `linalg_product_free`, `linalg_factor_free`, `linalg_expm_free`, `linalg_krylov_free`, `network_parse_text`, and `network_order_search`. Each micro `.rg` is `state = "FRACTURE_VERIFY"`, `role = "ADAPTER"`, and `target_node` equals the leaf filename. Each `cka_binding` stem matches the site id. The three fastpath leaves remain the other FRACTURE_VERIFY contracts. Census sites are 114. Fracture leaves are 9. Together they are the 123 pairs.

`@P_ssot` widened `enum class Dtype` with `Uint64`, `Uint32`, `Int16`, and `Uint16`. `dtype_nbytes` returns 8, 4, and 2 for those widths. Both sites stay `role = "PORT"`. The `.rg` intent strings name the new widths. Both `.trg` digests match the header bytes.

The fracture is not hub-clean. `facade_linalg_ops.cpp` is 377 lines and `facade_network_launch.cpp` is 407 lines. Both contain `if`, `for`, and `while`. The leaf bodies are real: `linalg_product_free.cpp` 436, `linalg_factor_free.cpp` 562, `linalg_expm_free.cpp` 389, `linalg_krylov_free.cpp` 411, `network_parse_text.cpp` 305, `network_order_search.cpp` 167. Sec. 1.2.6: once the fracture is minted, the hub holds declarations, imports, and delegate calls. Hub `if`, `for`, or `while` is `ERR_HUB_AST_VIOLATION`. The two headers are declaration-only. The two `.cpp` hubs are not.

`test/presentation/facade_cpp/facade_network_launch/_topo_network_parse_text` and `_topo_network_order_search` are absent. Proto and impl counterparts of those two leaves exist. The four linalg `_topo_*` directories have `impl/` and `test/` mirrors. `facade_storage_bytes`, `facade_ncon_launch`, `facade_gncon_launch`, and the `facade_network_launch` parent each have a `test/` directory.

`facade_unitensor_shell.cpp` is 720 lines, up from 716. `facade_bond_space.cpp` is 689. `facade_unitensor_wrap.cpp` is 609. `facade_gncon_launch.cpp` is 506. `facade_storage_bytes.cpp` is 566. None exceeds 800 lines.

`build_graph_compose.trg` matches the grown `CMakeLists.txt`. That list compiles the four linalg leaves, the two network leaves, and `facade_storage_bytes.cpp`, `facade_network_launch.cpp`, `facade_ncon_launch.cpp`, and `facade_gncon_launch.cpp`. `cytnx_presentation` still links `PUBLIC cytnx_ssot` and `PUBLIC cytnx_conn_presentation_modeling`. `cytnx_conn_presentation_modeling` still links `PRIVATE cytnx_modeling`.

`array_svd_operate.rg` still has a second interface block with no `[[interfaces]]` header, so a strict TOML reader rejects it at line 79. The `target_node` bytes of `array_svd_operate.hpp` still match that `.trg` digest. That file is not in this diff and is not a score input. The role count above restores that DOMAIN_CORE.

Closed since record_026:

- Four includes left the unlisted list. `facade_linalg_ops.rg` now whitelists `facade_linalg_matmul.hpp` on `edge_ops_to_matmul`, `protocol_adapt_forward.hpp` on `conn_presentation_modeling`, and `schema_error_define.hpp` on `bind_presentation_ssot`. `facade_unitensor_wrap` no longer includes `facade_linalg_ops.hpp` without a row; `edge_wrap_to_ops` is the census edge. Unlisted includes fell from 29 to 25.
- Bare `[[edges]]` tables fell from 13 to 9. `facade_linalg_ops`, `facade_linop_apply`, `facade_unitensor_arith`, and `protocol_schema_define` now have named rows.
- Apply-only facade `.rg` files fell from six to four: `facade_array_factory`, `facade_random_fill`, `facade_physics_array`, and `facade_algo_arrange`.
- The SSOT dtype widening rebuilt both digests, and both match.

## 2. A-F

### A. Macroscopic orthogonality

The plane set did not grow. No file under `impl/presentation` includes `impl/modeling`, `impl/kernel_backend`, `impl/planner`, `impl/memory_layout`, or `impl/packaging`. Presentation includes that leave the plane go to `impl/ssot/` or to `impl/connectors/conn_presentation_modeling/`.

The connector `.cpp` remains the modeling include site. `array_algo_arrange.hpp` is still absent from the whitelist. `adapt_forward_sort`, `adapt_forward_concatenate`, `adapt_forward_vstack`, and `adapt_forward_hstack` are still absent from `[[interfaces]]`. The include direction is still the connector. The header does not publish modeling types. The new Network, ncon, gncon, and storage sites stay inside `@P_presentation`.

### B. Contract honesty

Every `source_digest` matches, 123/123, counting the `array_svd_operate.hpp` bytes that the strict reader cannot reach through the broken `.rg`.

The pre-presentation callee scan is unchanged: 144 exact, 0 wrapped, 0 miss. The scan rule is the record_021 rule. A row is exact when the callee token sits on `caller_line`. It is wrapped when the token sits on the next line or the line after that. Otherwise it is a miss.

The 207 named rows under presentation and `conn_presentation_modeling` are 190 exact, 1 wrapped, and 16 miss. Record_026 was 38 exact, 1 wrapped, and 6 miss, out of 45.

- Wrapped, carried: `facade_bond_space.trg` records `cytnx::Bond::init` at line 269. That line is a `Bond` constructor signature. The call `init(...)` is line 270.
- Miss, carried: `facade_unitensor_factory.trg` records `cytnx::UniTensor::init` at line 17, the `zeros` signature. `facade_unitensor_contract.trg` records `adapt_forward_contract_pair` at line 107, the `UniTensor::contract` signature. `facade_unitensor_fermion.trg` records `cytnx::UniTensor::twist_` at line 46, the `fermion_twists_` signature. `facade_bond_space.trg` records `cytnx::Bond::operator==` at line 655 on `Bond::operator!=`, and `cytnx::Symmetry::operator==` at line 254 on `Symmetry::operator!=`.
- Miss, new: `facade_linalg_ops.trg` records `facade_linalg_ops::apply` at line 1, which is `#pragma once`. `protocol_schema_define.trg` records `protocol_schema_define::apply` at line 1, which is `#pragma once`. `facade_unitensor_shell.trg` records `cytnx::UniTensor::require_init` at lines 609, 401, and 643, which return `state_->data`, `"CPU"`, and `true`. The same file records `identity_layout` at line 248, which is `state_ = std::make_shared<State>()`.
- Miss, fracture leaves: `network_order_search.trg` records `cytnx::Network::get_optimal_order` at line 1. `network_parse_text.trg` records `cytnx::Network::from_string`, `from_file`, `contract_plan`, and `construct` at line 1. Each of those lines is the leaf's own `#include`.

The record_026 miss row for `modeling::matmul_owned` is gone from `protocol_adapt_forward.trg`. The call `modeling::matmul_owned(req)` remains at line 36 of `protocol_adapt_forward.cpp` and has no span. Deleting the row removed it from the miss count. It did not index the call.

Nine `.trg` files hold a bare `[[edges]]` table. The keys are absent. That shape is not the empty `[[edges]] = []` table record_023 counted as a lawful no-callee file. The nine files are `facade_algo_arrange`, `facade_array_factory`, `facade_physics_array`, `facade_random_fill`, `facade_unitensor_access`, `facade_unitensor_convert`, `facade_unitensor_label`, `facade_unitensor_store`, and `protocol_adapt_reverse`.

Four facade `.rg` files still register a single `::apply` symbol that the impl does not define: `facade_algo_arrange`, `facade_array_factory`, `facade_physics_array`, and `facade_random_fill`. `facade_linalg_ops.rg` now names `gemm`, `det`, `kron`, `svd`, `eigh`, and `exp_h` and still keeps `facade_linalg_ops::apply`. `facade_linop_apply.rg` now names `LinOp` methods and still keeps `facade_linop_apply::apply`. Access, convert, label, and store name real `UniTensor` symbols, and their `.trg` files still do not index calls.

Twenty-five `#include "..."` lines are absent from the paired `.rg`:

- `facade_unitensor_factory.cpp` -> `facade_unitensor_access.hpp`, `schema_error_define.hpp`
- `facade_unitensor_contract.cpp` -> `schema_error_define.hpp`
- `facade_unitensor_arith.cpp` -> `facade_unitensor_state.hpp`, `facade_unitensor_layout.hpp`
- `facade_linalg_ops.cpp` -> `facade_unitensor_access.hpp`
- `facade_array_factory.cpp` -> `facade_unitensor_access.hpp`, `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `facade_unitensor_convert.cpp` -> `facade_unitensor_layout.hpp`
- `facade_random_fill.cpp` -> `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `facade_unitensor_fermion.cpp` -> `facade_unitensor_layout.hpp`
- `facade_linalg_matmul.cpp` -> `schema_error_define.hpp`
- `facade_unitensor_wrap.cpp` -> `facade_unitensor_state.hpp`, `facade_unitensor_access.hpp`, `facade_unitensor_convert.hpp`, `facade_unitensor_layout.hpp`
- `facade_algo_arrange.cpp` -> `protocol_adapt_forward.hpp`, `schema_error_define.hpp`
- `protocol_adapt_forward.cpp` -> `array_algo_arrange.hpp`
- `protocol_schema_define.hpp` -> `schema_dtype_define.hpp`, `schema_error_define.hpp`, `schema_layout_define.hpp`, `schema_tensor_define.hpp`

### C. Census and fracture shape

The new PORT `edge_id` values in section 1 resolve on the presentation `.rg` files that name them. Registered `SAME_PLANE_PORT`, `SSOT_TYPE_REF`, and `CROSS_PLANE_CONNECTOR` bond ids still match census edges, `bind_presentation_ssot` or `bind_conn_presentation_modeling_ssot`, and `conn_presentation_modeling`. The six fracture leaves are outside `[[sites]]`, which matches the fastpath pattern. Their stems and `FRACTURE_VERIFY` state match Sec. 1.2.6.

The hub files do not. `facade_linalg_ops.cpp` and `facade_network_launch.cpp` still contain `if`, `for`, and `while` beside leaves that already hold hundreds of lines. The leaf spans that miss at line 1 are the index of that split: the recorded callee is not in the leaf, and the hub still owns the control flow.

`facade_unitensor_shell` remains `role = "PORT"` and `facade_unitensor_shell.hpp` defines `class UniTensor` with methods. `facade_bond_space` remains `role = "PORT"`. `facade_bond_space.hpp` defines `class Bond`, `class Symmetry`, `class Accessor`, and `class Scalar`, each with methods. Sec. 1.1.4 limits PORT signatures to PURE_DTO, PRIMITIVE, or OPAQUE_HANDLE. The shell `.rg` imports `facade_bond_space.hpp` as `SAME_PLANE_PORT` on `edge_shell_to_bond`. Sec. 1.1.1: a site whose role is PORT imports `PURE_INTERFACE` or `TYPE_ALIAS` from the other site. A concrete class on that import is `ERR_DIRECT_LOGIC_COUPLING`. `facade_network_launch` is ADAPTER, so `class Network` on that site is inside the closed role set.

`facade_unitensor_state.hpp` is `LOCAL_SITE` on the shell `.rg`. The same file is `SAME_PLANE_PORT` on `facade_unitensor_access`, `facade_unitensor_layout`, `facade_unitensor_label`, `facade_unitensor_block`, `facade_unitensor_contract`, and `facade_unitensor_fermion`. Arith and wrap include it with no row.

`bond_id = "LOCAL"` is still not a census PORT id. The record_023 file set is unchanged at 10 files. Layout still has 5 LOCAL rows. The shell still has 4. Fermion still has 1. Bond still has 25. New LOCAL rows sit on `facade_storage_bytes.trg` (34), `facade_network_launch.trg` (20), `facade_unitensor_wrap.trg` (21), `protocol_adapt_forward.trg` (20), `facade_unitensor_arith.trg` (16), `facade_linalg_ops.trg` (15), `facade_gncon_launch.trg` (14), and `facade_linop_apply.trg` (13), plus smaller counts on the fracture leaves, ncon, matmul, and schema.

Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still sit on `kernel_backend_dispatch.prg`. Vendor site rows still sit on the child `.prg`. `facade_cpp` encodes the language in the subplane directory. `plane_id` stays `@P_presentation`. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` stay directory names under `@P_kernel_backend`.

### D. Executable surface

Not scored. This pass did not run gtest and did not read test bodies.

The connector forward `.cpp` projects modeling results into wire structs. It does not host a numeric kernel of its own. `protocol_adapt_reverse.hpp` defines `reverse_noop`. MKL and cuBLAS remain the unlinked skeletons recorded before this slice.

### E. Mirror and dummy

The two network fracture leaves have proto and impl directories and no `test/` directory. Sec. 1.2.2 requires the three mirrors. Every other site directory in the 123-pair set, including the four linalg fracture leaves and the four new ADAPTER sites, has an `impl/` counterpart and a `test/` counterpart. The three connector sites under `conn_presentation_modeling` each have `DUMMY.md`. Presentation `*_test.cpp` bodies were not read. `layout_dense_contiguous` remains DUMMY-only. The older DUMMY-only directories recorded in record_023 are unchanged.

### F. RBAC

No `AUTHORIZED` stamp on any `.prg` or `.rg`. The nine `FRACTURE_VERIFY` leaves are the fracture state. Every `human_audit` is PENDING. No proto write from this audit.

## 3. Findings

P0: none. No presentation file includes another Domain directory. The connector header does not include `impl/modeling`. `cytnx_modeling` is a PRIVATE link of the connector target. No forged AUTHORIZED. The SSOT dtype widening stays an inert PORT enum plus a pure width function, and both digests match.

P1:

1. `facade_linalg_ops.cpp` (377 lines) and `facade_network_launch.cpp` (407 lines) contain `if`, `for`, and `while` while six `FRACTURE_VERIFY` leaves already exist under those sites. Sec. 1.2.6. The leaves are real bodies, from 167 to 562 lines. The hub is not a declaration-and-delegate surface.
2. `test/presentation/facade_cpp/facade_network_launch/_topo_network_parse_text` and `_topo_network_order_search` are missing. Proto and impl of those leaves exist. Sec. 1.2.2.
3. `facade_unitensor_shell` and `facade_bond_space` are `role = "PORT"` and define concrete classes with methods. Sec. 1.1.4. The shell imports `facade_bond_space.hpp` on `edge_shell_to_bond`. Sec. 1.1.1 forbids a PORT site from importing a concrete class.
4. Twenty-five includes are absent from the paired `.rg`. The file list is in section B. `protocol_adapt_forward.cpp` includes `array_algo_arrange.hpp` and defines `adapt_forward_sort`, `adapt_forward_concatenate`, `adapt_forward_vstack`, and `adapt_forward_hstack`, none of which is an `[[interfaces]]` symbol.
5. Four facade `.rg` files register only `::apply`. The symbol list is in section B. Nine `.trg` files contain a bare `[[edges]]` table with zero of the 12 required keys. Access, convert, label, and store name real symbols and still do not index calls.
6. Named spans under the new trees are 190 exact, 1 wrapped, and 16 miss, out of 207. The wrapped row and the 16 misses are in section B. Five of the misses are fracture rows whose `caller_line` is the leaf include.
7. `facade_unitensor_state.hpp` is whitelisted as `SAME_PLANE_PORT` on access, layout, label, block, contract, and fermion. Arith and wrap include it with no row. The shell `.rg` marks that file `LOCAL_SITE`.

P2:

1. `bond_id = "LOCAL"` grew with the new sites. The large files are in section C. `LOCAL` is not a PORT row on the plane census.
2. `facade_linalg_ops.rg` and `facade_linop_apply.rg` name real symbols and still keep a `::apply` row. The linalg `::apply` span misses at line 1.
3. `facade_cpp` encodes the language. `plane_id` stays `@P_presentation`. `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` still encode product names.
4. `protocol_adapt_reverse.hpp` defines `reverse_noop` while its `.rg` symbol is `protocol_adapt_reverse::apply`. The three connector test directories hold `DUMMY.md`. `layout_dense_contiguous` remains DUMMY-only. The parent fastpath directory and `kernel_host_native` still keep `DUMMY.md`.
5. Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still do not sit on the child `.prg` that owns the vendor site. MKL and cuBLAS remain unlinked skeletons.
6. `facade_unitensor_shell.cpp` is 720 lines. `facade_bond_space.cpp` is 689 lines. Both are under `L_max` of 800. The next behavior added to either file crosses the fracture line in Sec. 1.2.6. The linalg and network hubs already carry that fracture and still contain control flow.
7. `modeling::matmul_owned(req)` at line 36 of `protocol_adapt_forward.cpp` has no span. The previous miss row was removed.
8. `array_svd_operate.rg` still lacks a second `[[interfaces]]` header at line 79. That file is unchanged in this diff and is not a score input. Its digest still matches.

Test oracles, Cross-port labels, and the record_019 / record_020 layout rows are not findings in this record.

## 4. Scores

| Metric | record_026 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.76 | 0.78 | Digests stay matched, now 123/123 including the widened SSOT headers. Named spans rose from 38 exact, 1 wrapped, 6 miss of 45 to 190 exact, 1 wrapped, 16 miss of 207. Unlisted includes fell from 29 to 25. Sixteen misses, nine bare tables, and hub logic outside the leaf spans keep the rise to 0.02. |
| Draft Iteration Autonomy | 0.94 | 0.90 | The four new sites and six fracture leaves are DRAFT or FRACTURE_VERIFY and are censused before their files. record_026 said not to add facade behavior until the PORT repair. The hubs were fractured in the census and still contain control flow. Test oracle strength was not scored. |
| Boundary Trip Precision | 0.70 | 0.68 | The macro trip held. Presentation includes stay on ssot and `conn_presentation_modeling`, and the connector header does not include modeling. Hub `if` / `for` / `while` still compiles beside the fracture leaves, and 25 unlisted includes still compile. |
| Mirror and Dummy Compliance | 0.91 | 0.88 | The four linalg leaves and the four new ADAPTER sites have `proto/`, `impl/`, and `test/`. The two network fracture leaves have no `test/` directory. Connector DUMMY files and `layout_dense_contiguous` remain. Test bodies were not read. |
| Skill Dispatch and Schema Hit Rate | 0.77 | 0.74 | Fracture state, three-segment stems, and `target_node` match the leaf filenames, and the leaves stay outside `[[sites]]`. The hub AST rule fails on both parents. `facade_linalg_ops.rg` and `facade_linop_apply.rg` still carry `::apply`. LOCAL rows multiplied on the new sites. |
| Tier 0 Audit and Reopen Friction | 0.86 | 0.85 | Authorization stays open: 114 DRAFT, 9 FRACTURE_VERIFY, none AUTHORIZED, every `human_audit` PENDING. The fracture `.rg` files are readable. The hub `.cpp` is not a declaration surface a reviewer can sign. |

## 5. Readiness

The plane, the connector, the two ssot bindings, and the inert dtype widening can stay. `Uint64`, `Uint32`, `Int16`, and `Uint16` are an enum extension on a PORT site, `dtype_nbytes` stays a pure width function, and both digests match. Further DRAFT work on other planes may proceed when that work does not depend on this facade. Sec. 2.1 still allows an incremental census-first slice while `state` stays DRAFT. A slice that edits a `target_node` file rebuilds that digest in the same pass.

Further behavior work on this facade waits for a repair slice. That slice moves the `if`, `for`, and `while` bodies out of `facade_linalg_ops.cpp` and `facade_network_launch.cpp` into the leaves, or it drops the fracture contracts. It adds the two missing `test/` mirrors for `network_parse_text` and `network_order_search`. It retargets `facade_unitensor_shell` and `facade_bond_space` off `PORT`, or splits real DTOs from `UniTensor`, `Bond`, `Symmetry`, `Accessor`, and `Scalar`. It replaces the four remaining `::apply` rows, and the leftover `::apply` rows on linalg and linop, with the symbols the impl defines. It replaces each bare `[[edges]]` table with 12-key spans, or with an empty `[[edges]] = []` where the site truly has no callee. It whitelists or removes the 25 includes. It registers the four arrange functions. It moves the 16 miss rows and the wrapped `Bond::init` row onto the call, and it puts a span on `matmul_owned` at line 36. Census and `.rg` stay ahead of `.trg`, and `.trg` stays ahead of `impl/`. `facade_unitensor_shell.cpp` and `facade_bond_space.cpp` are fractured before either crosses 800 lines. A fracture that leaves control flow on the hub does not satisfy that line.

Do not treat the tree as ready for Tier 0 freeze or `AUTHORIZED`. Every `human_audit` is still PENDING. The P1 rows in section 3 are open. `binding_py`, another Bond method, and any further facade behavior slice wait until those rows are closed.

This pass does not clear the record_019 or record_020 layout verdicts. A registered connector is not a statement that a kernel matches baseline storage order.

## 6. Handoff

Do not stamp AUTHORIZED. Leave the LOCAL bond ids, the whitelisted `facade_unitensor_state.hpp` rows, the `facade_cpp` directory name, the `reverse_noop` adapter, the technology-named vendor directories, the DUMMY-only sites, the parent/child kernel PORT split, and the unlinked MKL and cuBLAS skeletons as open P2 until a slice actually touches them. `array_svd_operate.rg` stays a pre-existing TOML defect and is not part of this slice. This record does not score tests and does not change numerical kernels.
