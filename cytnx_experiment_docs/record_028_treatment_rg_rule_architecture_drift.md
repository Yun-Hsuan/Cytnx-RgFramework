# Record 028: Treatment RG Rule-Architecture Drift

## 0. Scope

Independent architecture audit of the working tree after record_027. record_027 is not rewritten. Records 019 and 020 are layout verdicts. Their MATCH and FAIL rows are not findings here and are not the score baseline. Comparison baseline is record_027 (0.78 / 0.90 / 0.68 / 0.88 / 0.74 / 0.85).

Standards are the record_001 A-F axes and the six 0.0-1.0 metrics. Living law is the three `.cursor/rules` files. This pass did not load `docs/rfc/` as law, did not edit `proto/`, `impl/`, or `test/`, and did not stamp AUTHORIZED.

Two layers, same intensity as record_027. The census layer counts every `.prg`, `.rg`, and `.trg` under `proto/`: roles, states, `human_audit`, digests, spans, directory mirrors, and AUTHORIZED. The deep layer reads the changed surface: the presentation move from `facade_cpp` to `facade_public_surface`, the kernel vendor directory rename, the SSOT dtype and layout headers, the three modeling intent lines, and the `conn_modeling_backend` include-path edit. `@P_modeling` is in the census. It is not the only plane read.

Test oracles were not scored. No gtest was run. Test bodies were not read. Cross-port fixtures, reconstruct checks, private vectors, and LAPACK row versus column calls do not move Autonomy, Trip, or Drift. A missing `test/` directory is scored only as the Sec. 1.2.2 mirror. None is missing in this tree.

Branch at audit time: `experiment/layout`. HEAD: `5369b3a9`. The expansion is uncommitted.

Recounted here: 20 `.prg`, 129 `.rg`, 129 `.trg`. `prg_kind` is SPACE_PRG on `proto/root_space_bind.prg` and PLANE_PRG on the other 19. Roles are DOMAIN_CORE 43, PORT 22, ADAPTER 64. No contract sits outside `proto/`. States are DRAFT on 114 contracts and FRACTURE_VERIFY on 15 leaves. Every `human_audit` is PENDING. Census `[[sites]]` stays 114. The 15 fracture leaves sit outside `[[sites]]` and their stems match `cka_binding`. No `edge_id` is duplicated. The pre-presentation callee scan is 145 exact, 0 wrapped, and 0 miss, out of 145. The presentation and `conn_presentation_modeling` edges that parse and name a callee are 426 exact, 5 wrapped, and 0 miss, out of 431. Seven `.trg` files do not parse, so their digests and spans were not confirmed. One parsed digest mismatches.

## 1. What moved since record 027

| Area | record_027 | This tree |
|---|---|---|
| Planes | 7 domain/SSOT plus 7 connectors | same seven plus seven |
| `.prg` | 20 | 20 |
| Site pairs | 123 | 129 |
| Census `[[sites]]` rows | 114 plus 9 fracture leaves | 114 plus 15 fracture leaves |
| Roles | 43 / 24 / 56 | 43 / 22 / 64 |
| Digests | 123/123 | 121 confirmed match, 1 mismatch, 7 unparsed |
| Span scan | old 144 exact; new named 190 exact, 1 wrapped, 16 miss of 207 | old 145 exact; new parsed 426 exact, 5 wrapped, 0 miss of 431 |
| Facade includes unlisted | 25 | 0 |
| Bare `[[edges]]` tables | 9 | 0 among files that parse |
| Apply-only facade rows | 4, plus leftover `::apply` on linalg and linop | 0 |
| Authorization | 114 DRAFT, 9 FRACTURE_VERIFY | 114 DRAFT, 15 FRACTURE_VERIFY, none AUTHORIZED |

No plane id and no connector id was added. The planes remain `@P_ssot`, `@P_packaging`, `@P_modeling`, `@P_planner`, `@P_memory_layout`, `@P_kernel_backend`, and `@P_presentation`. The connectors remain the record_023 six plus `conn_presentation_modeling`. The ssot rows remain `bind_presentation_ssot` and `bind_conn_presentation_modeling_ssot`, plus the older bindings.

The presentation subplane directory is now `facade_public_surface`. `proto/presentation/presentation_surface_admit.prg` is the plane-root PLANE_PRG. Its `[[sites]]` and `[[intra_plane_edges]]` are empty. Sites live on the child `facade_public_surface_region.prg`. The admit intent string still says "C++ facade subplane". `plane_id` stays `@P_presentation`. No source file still contains `facade_cpp`, `vendor_openblas`, `vendor_cublas`, or `vendor_mkl`.

`facade_unitensor_shell` and `facade_bond_space` are `role = "ADAPTER"` on both the `.rg` and the region census. Six new fracture leaves sit under those parents and outside `[[sites]]`: `unitensor_core_init`, `unitensor_state_read`, `unitensor_state_write`, `bond_value_apply`, `scalar_value_apply`, and `symmetry_rule_apply`. Each is `FRACTURE_VERIFY`, `role = "ADAPTER"`, and the stem matches `cka_binding`. Hub cpp files are delegate or include only. `facade_linalg_ops.cpp` is 55 lines of `linalg_hub::` calls. `facade_network_launch.cpp` is 3 include lines. `facade_unitensor_shell.cpp` is 2 include lines. `facade_bond_space.cpp` is 1 include line. Those four cpp files contain no `if`, `for`, or `while`.

`@P_kernel_backend` dropped the directories `vendor_cublas`, `vendor_mkl`, and `vendor_openblas`. The replacements are `vendor_device_matrix`, `vendor_host_matrix`, and `vendor_dense_host`. `kernel_dense_blas` and `kernel_dense_lapack` now live under `vendor_dense_host`. The site stems `cublas_gemm_adapt` and `mkl_gemm_adapt` remain, and the cublas `cka_binding` aggregate is still `cublas`. `array_det_operate.rg` and `array_invm_operate.rg` changed one intent string each, from `vendor_openblas` to `vendor_dense_host`. `array_svd_operate.rg` added the missing `[[interfaces]]` header before `array_svd_operate::svd_owned`. A strict TOML reader now accepts that file. `conn_modeling_backend` `protocol_adapt_forward.cpp` includes `impl/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.hpp`. The paired `.rg` does not list that header. `fastpath_op_handlers.trg` was rebuilt. That is the extra exact row in the old span scan.

`linalg_expm_free.cpp` is 768 lines. `unitensor_core_init.cpp` is 660. Nothing exceeds 800. `build_graph_compose.trg` matches the current `CMakeLists.txt`. The SSOT dtype and layout digests still match. `Uint64`, `Uint32`, `Int16`, and `Uint16` stay on the PORT enum.

Closed since record_027:

- The two concrete PORT classes are ADAPTER. Sec. 1.1.4 no longer applies to `UniTensor`, `Bond`, `Symmetry`, `Accessor`, or `Scalar`.
- Facade include gaps fell from 25 to 0. The four arrange functions are `[[interfaces]]` symbols.
- Bare keyless `[[edges]]` tables fell from 9 to 0 among files that parse. No facade `.rg` still registers `::apply`.
- Named presentation spans that parse are 426 exact, 5 wrapped, and 0 miss. The record_027 list of 16 misses is gone from the parsed set.
- The two network fracture leaves have `test/` mirrors. `layout_dense_contiguous` and `kernel_host_native` no longer hold `DUMMY.md`.
- `array_svd_operate.rg` parses.
- Hub cpp control flow on linalg, network, shell, and bond is gone. The linalg hub delegates.

## 2. A-F

### A. Macroscopic orthogonality

The plane set did not grow. No file under `impl/presentation` includes `impl/modeling`, `impl/kernel_backend`, `impl/planner`, `impl/memory_layout`, or `impl/packaging`. Presentation includes that leave the plane go to `impl/ssot/` or to `impl/connectors/conn_presentation_modeling/`.

The connector `.cpp` under `conn_presentation_modeling` remains the modeling include site for the facade. The header does not publish modeling types. The new Network, ncon, gncon, and storage sites stay inside `@P_presentation`.

`conn_modeling_backend` is a different connector. Its forward `.cpp` now includes `kernel_dense_lapack.hpp` under `vendor_dense_host`. That path replaced `vendor_openblas`. The paired `.rg` whitelists the connector schema, `backend_dispatch_compose.hpp` as `CROSS_PLANE_CONNECTOR` on `conn_modeling_backend`, and three SSOT headers. It does not whitelist the lapack header.

### B. Contract honesty

One hundred twenty-one `source_digest` values match the `target_node` bytes. `facade_unitensor_block.trg` parses and does not match `facade_unitensor_block.hpp`. Seven `.trg` files fail a strict TOML read at line 10, column 11, on the statement `[[edges]] = []`:

- `proto/connectors/conn_presentation_modeling/protocol_schema_define/protocol_schema_define.trg`
- `proto/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.trg`
- `proto/presentation/facade_public_surface/facade_bond_space/_topo_scalar_value_apply/scalar_value_apply.trg`
- `proto/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.trg`
- `proto/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init.trg`
- `proto/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_state_read/unitensor_state_read.trg`
- `proto/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_state_write/unitensor_state_write.trg`

Those seven digests were not confirmed. The leaf bodies behind the six fracture files are real: `unitensor_core_init.cpp` is 660 lines, `bond_value_apply.cpp` is 415, `symmetry_rule_apply.cpp` is 256, `unitensor_state_write.cpp` is 182, `unitensor_state_read.cpp` is 53, and `scalar_value_apply.cpp` is 42. A file that does not parse has no span index.

The pre-presentation callee scan is 145 exact, 0 wrapped, 0 miss. The extra exact row is `fastpath_op_handlers.trg`. The scan rule is the record_021 rule. A row is exact when the callee token sits on `caller_line`. It is wrapped when the token sits on the next line or the line after that. Otherwise it is a miss.

The 431 named rows under presentation and `conn_presentation_modeling` that parse are 426 exact, 5 wrapped, and 0 miss. Record_027 was 190 exact, 1 wrapped, and 16 miss, out of 207.

- Wrapped: `facade_unitensor_arith.trg` records `cytnx::UniTensor::append` at line 357. `facade_unitensor_layout.trg` records `cytnx::UniTensor::contiguous_` at line 123 and `cytnx::UniTensor::require_init` at line 46. `facade_unitensor_wrap.trg` records `cytnx::UniTensor::conj` at line 168 and `cytnx::UniTensor::trace_` at line 262. Each token sits on the next line or the line after that.

No parsed `.trg` under the new trees is a bare `[[edges]]` table with zero of the 12 required keys. No `.rg` under presentation or `conn_presentation_modeling` still registers a `::apply` symbol. Every `#include "..."` under `impl/presentation` and `impl/connectors/conn_presentation_modeling` is either the site's own header or a target on the paired `.rg`. The four functions `adapt_forward_sort`, `adapt_forward_concatenate`, `adapt_forward_vstack`, and `adapt_forward_hstack` are `[[interfaces]]` symbols.

`bond_id = "LOCAL"` remains common on the parsed span rows. Large counts: `facade_unitensor_access` 73, `facade_unitensor_convert` 46, `facade_storage_bytes` 34, `facade_unitensor_label` 29, `facade_bond_space` 25, `protocol_adapt_forward` 24, `facade_unitensor_wrap` 21, `facade_network_launch` 20, `facade_array_factory` 17, `facade_unitensor_arith` 16, `facade_random_fill` 15, `facade_linalg_ops` 14, `facade_algo_arrange` 14, `facade_gncon_launch` 14, `facade_physics_array` 13, `facade_linop_apply` 12, `facade_unitensor_store` 11. `LOCAL` is not a census PORT id.

### C. Census and fracture shape

Registered `SAME_PLANE_PORT`, `SSOT_TYPE_REF`, and `CROSS_PLANE_CONNECTOR` bond ids on the parsed presentation `.rg` files still match census `edge_id` values, the ssot binding ids, and `conn_presentation_modeling`. The 15 fracture leaves are outside `[[sites]]`. Their `target_node` values equal the leaf filenames. Parent `topo_subdir` stays `NONE`, which is the same shape as the fastpath leaves.

The four hub cpp files listed in section 1 hold declarations, includes, or delegate calls. `facade_unitensor_shell.hpp` still contains one loop, at line 88:

```text
for (const char* label : labels) named.emplace_back(label);
```

That loop sits in `permute_(initializer_list<const char*>)` on the public hub header. The shell fracture is active. Sec. 1.2.6: hub `for` is `ERR_HUB_AST_VIOLATION`. The network, bond, and linalg headers do not contain `if`, `for`, `while`, or `switch`.

`facade_unitensor_shell` and `facade_bond_space` are ADAPTER. An ADAPTER may import a concrete public symbol when the edge and the whitelist exist. The record_027 PORT-to-concrete-class finding is closed for those two sites. `facade_network_launch` remains ADAPTER, so `class Network` stays inside the closed role set.

Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still sit on `kernel_backend_dispatch.prg`. Vendor site rows sit on the child `.prg` files `vendor_dense_host.prg`, `vendor_host_matrix.prg`, `vendor_device_matrix.prg`, and `vendor_host_native.prg`. The directory names no longer encode OpenBLAS, MKL, or cuBLAS. The site stems `cublas_gemm_adapt` and `mkl_gemm_adapt` still do, and the cublas aggregate is still `cublas`.

### D. Executable surface

Not scored. This pass did not run gtest and did not read test bodies.

The presentation connector forward `.cpp` projects modeling results into wire structs. `conn_modeling_backend` `protocol_adapt_forward.cpp` includes the dense-host lapack header in addition to `backend_dispatch_compose.hpp`. MKL and cuBLAS remain the unlinked skeletons, now under `vendor_host_matrix` and `vendor_device_matrix`. The cublas `.rg` symbol is `kernel::cublas_gemm_adapt_unavailable`.

### E. Mirror and dummy

Every site directory in the 129-pair set has an `impl/` counterpart and a `test/` counterpart. That includes the two network fracture leaves that record_027 found missing, and the six new shell and bond leaves. `layout_dense_contiguous` and `kernel_host_native` no longer hold `DUMMY.md`. `conn_presentation_modeling` is no longer in the DUMMY set. The moved stubs `cublas_gemm_adapt` and `mkl_gemm_adapt` each have `DUMMY.md`. The older DUMMY directories under ssot, packaging, planner, memory_layout, modeling, and the other connectors remain. Those bodies were not read.

### F. RBAC

No `AUTHORIZED` stamp on any `.prg` or `.rg`. The fifteen `FRACTURE_VERIFY` leaves are the fracture state. Every `human_audit` is PENDING. No proto write from this audit.

## 3. Findings

P0: none. No presentation file includes another Domain directory. The presentation connector header does not include `impl/modeling`. No forged AUTHORIZED. The SSOT dtype widening stays an inert PORT enum plus a pure width function, and both digests match.

P1:

1. Seven `.trg` files do not parse. The list is in section B. Each line 10 is `[[edges]] = []`. A strict reader stops at column 11. The six fracture leaves behind those files hold real bodies, and `protocol_schema_define` lost the span row it had in record_027. Digests for these seven were not confirmed.
2. `facade_unitensor_block.trg` parses and its `source_digest` does not match `facade_unitensor_block.hpp`.
3. `facade_unitensor_shell.hpp` line 88 is a `for` loop on the fractured hub header. Sec. 1.2.6. The hub cpp is include-only.
4. `conn_modeling_backend` `protocol_adapt_forward.cpp` includes `impl/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.hpp`. The paired `.rg` does not list that header. The previous path was `vendor_openblas`. The whitelist did not gain the new path.

P2:

1. `bond_id = "LOCAL"` is still not a census PORT id. The large files are in section B. Filling the old bare tables moved many calls onto `LOCAL`.
2. Five parsed span rows are wrapped. The symbols and lines are in section B.
3. `cublas_gemm_adapt` and `mkl_gemm_adapt` still encode product names. The cublas `cka_binding` aggregate is `cublas`. The directories `vendor_cublas`, `vendor_mkl`, and `vendor_openblas` are gone.
4. `presentation_surface_admit.prg` intent still says "C++ facade subplane". The directory is `facade_public_surface`. `plane_id` stays `@P_presentation`.
5. DUMMY files remain on the moved cublas and mkl stubs, on `op_fastpath_execute`, and on the older ssot, packaging, planner, memory_layout, modeling, and connector directories. `layout_dense_contiguous` and `kernel_host_native` left that set.
6. Parent kernel PORT rows `edge_fast_to_blas` and `edge_lapack_to_family` still do not sit on the child `.prg` that owns the vendor site. MKL and cuBLAS remain unlinked skeletons.
7. `linalg_expm_free.cpp` is 768 lines. `unitensor_core_init.cpp` is 660 lines. Both are under `L_max` of 800.

Test oracles, Cross-port labels, and the record_019 / record_020 layout rows are not findings in this record.

## 4. Scores

| Metric | record_027 | This pass | Why it moved |
|---|---|---|---|
| Contract-to-Impl Drift | 0.78 | 0.86 | Parsed presentation spans are 426 exact, 5 wrapped, 0 miss of 431, up from 190 exact, 1 wrapped, 16 miss of 207. Facade include gaps fell from 25 to 0. One block digest mismatches, and seven `.trg` files do not parse, so the score stops at 0.86. |
| Draft Iteration Autonomy | 0.90 | 0.93 | The slice stayed DRAFT and did the record_027 repair: ADAPTER retarget, span fill, include whitelist, arrange symbols, the two missing mirrors, and hub delegation. The unparsed empty-edge spelling and the shell header loop keep it under a full repair. Test oracle strength was not scored. |
| Boundary Trip Precision | 0.68 | 0.82 | The macro trip held. Shell and bond are ADAPTER, so the concrete PORT include is closed. Facade includes are on the paired `.rg`. One `for` remains on the shell hub header, and the modeling-backend lapack include is still unlisted. |
| Mirror and Dummy Compliance | 0.88 | 0.93 | Every site directory has `proto/`, `impl/`, and `test/`, including the two network leaves and the six new shell and bond leaves. `layout_dense_contiguous` and `kernel_host_native` are no longer DUMMY-only. The moved cublas and mkl stubs are still DUMMY. Test bodies were not read. |
| Skill Dispatch and Schema Hit Rate | 0.74 | 0.84 | Roles stay in the closed set. Fracture stems match. No `::apply` row remains. `array_svd_operate.rg` parses. Seven files spelled `[[edges]] = []` and fail `valid_read`. |
| Tier 0 Audit and Reopen Friction | 0.85 | 0.88 | Authorization stays open: 114 DRAFT, 15 FRACTURE_VERIFY, none AUTHORIZED, every `human_audit` PENDING. Shell and bond `.rg` files are readable method lists. Seven `.trg` files are not readable by a strict TOML reader. |

## 5. Readiness

The plane set, the connectors, the ssot bindings, the ADAPTER retarget of shell and bond, the facade include whitelist, and the inert dtype widening can stay. Further DRAFT work on other planes may proceed when that work does not depend on the seven unparsed `.trg` files. Sec. 2.1 still allows an incremental census-first slice while `state` stays DRAFT. A slice that edits a `target_node` file rebuilds that digest in the same pass.

The facade repair is real. It is not a base for `binding_py` or another facade behavior slice. The next facade slice makes the seven `.trg` files parse, rebuilds the `facade_unitensor_block` digest, moves the shell header `for` into a leaf, and whitelists or removes the `kernel_dense_lapack.hpp` include on `conn_modeling_backend`. It also moves the five wrapped rows onto the call. Census and `.rg` stay ahead of `.trg`, and `.trg` stays ahead of `impl/`. `linalg_expm_free.cpp` and `unitensor_core_init.cpp` are watched before either crosses 800 lines.

Do not treat the tree as ready for Tier 0 freeze or `AUTHORIZED`. Every `human_audit` is still PENDING. The P1 rows in section 3 are open.

This pass does not clear the record_019 or record_020 layout verdicts. A registered connector is not a statement that a kernel matches baseline storage order.

## 6. Handoff

Do not stamp AUTHORIZED. Leave the LOCAL bond ids, the `cublas_gemm_adapt` and `mkl_gemm_adapt` stems, the admit intent string that still says "C++", the remaining DUMMY files, the parent/child kernel PORT split, and the unlinked MKL and cuBLAS skeletons as open P2 until a slice actually touches them. This record does not score tests and does not change numerical kernels.
