# record_010: independent re-audit of the vendor-subplane expansion

English experiment record. Same A-F shape, six metrics, and P0/P1/P2 scale as [`record_009_treatment_rg_slice2_independent_reaudit.md`](record_009_treatment_rg_slice2_independent_reaudit.md). This pass reads the working tree after the draft agent moved kernel vendors into subplanes and added modeling operators. It does not rewrite `record_001` through `record_009`. No `proto/`, `impl/`, or `test/` file was edited by this audit. No contract was stamped `AUTHORIZED`.

## A. Metadata

| Field | Value |
|-------|-------|
| Record id | `record_010` |
| Date | 2026-12-09 |
| Auditor stance | Independent of the draft agent that wrote the expansion |
| Prior standard | `record_009` (0.90 / 0.89 / 0.82 / 0.80 / 0.87 / 0.88) |
| Branch | `experiment/layout` |
| Latest commit | `5365352f` (`feat(treatment): close Slice-2 connector header leaks under DRAFT`) |
| Tree measured | Dirty working tree on top of `5365352f` |
| Contract state | Every `.prg` and `.rg` is `state = "DRAFT"`, `human_audit = "PENDING"`. Zero `AUTHORIZED`. |
| pair_scan | `tools/pair_scan_rg_trg.sh` => `pair_scan_orphans=0` (file pairing only) |
| gtest | **15/15 PASSED** under Pixi (10 Matmul + 2 Gemm + 1 Det + 1 pair + 1 SV truncate) |

### Exact commands (re-executed)

From `cytnx_treatment_rg/`:

```bash
export PATH="$HOME/.pixi/bin:$PATH"
MAN=impl/packaging/env_recipe_define/pixi.toml
pixi run --manifest-path "$MAN" -- cmake --preset openblas-cpu
pixi run --manifest-path "$MAN" -- cmake --build --preset openblas-cpu
BIN=build/openblas-cpu/impl/packaging/build_graph_compose
pixi run --manifest-path "$MAN" -- ./$BIN/array_matrix_multiply_test
pixi run --manifest-path "$MAN" -- ./$BIN/array_gemm_operate_test
pixi run --manifest-path "$MAN" -- ./$BIN/array_det_operate_test
pixi run --manifest-path "$MAN" -- ./$BIN/array_pair_compose_test
pixi run --manifest-path "$MAN" -- ./$BIN/array_sv_truncate_test
```

Observed: each binary printed `[  PASSED  ]` with 10, 2, 1, 1, and 1 tests. The linked translation units are not newer than those binaries. The MKL and cuBLAS skeleton headers are newer and are not in the link.

New Matmul cases beyond the record_009 eight: `Complex64SmokeOwned`, `Complex128SmokeOwned`.

---

## B. Inventory delta

| Kind | record_009 | **record_010** |
|------|----------:|---------------:|
| `.prg` | 13 | **17** |
| `.rg` | 54 | **61** |
| `.trg` | 54 | **61** |
| pairs / orphans | 54 / 0 | **61 / 0** |
| `source_digest` matches entry bytes | 54 / 54 | **58 / 61** |
| `.trg` with at least one `edge_id` | 9 | **9** |
| `.trg` with an empty edge list | 45 | **52** |

The four new `.prg` files are child regions, not new SPACE planes:

| Child prg | `plane_id` | `parent_cka` |
|-----------|------------|--------------|
| `proto/kernel_backend/vendor_openblas/vendor_openblas.prg` | `@P_kernel_backend` | `kernel.backend.dispatch` |
| `proto/kernel_backend/vendor_host_native/vendor_host_native.prg` | `@P_kernel_backend` | `kernel.backend.dispatch` |
| `proto/kernel_backend/vendor_mkl/vendor_mkl.prg` | `@P_kernel_backend` | `kernel.backend.dispatch` |
| `proto/kernel_backend/vendor_cublas/vendor_cublas.prg` | `@P_kernel_backend` | `kernel.backend.dispatch` |

Parent `kernel_backend_dispatch.prg` registers all four under `[[subplanes]]`. Site mirrors: every `.rg` directory has an `impl/` and a `test/` counterpart. No extra site directory.

Digest mismatches (recorded prefix vs current entry bytes):

| Entry | Recorded | On disk |
|-------|----------|---------|
| `impl/packaging/build_graph_compose/CMakeLists.txt` | `268cdc7e` | `fe150baf` |
| `impl/packaging/vendor_blas_resolve/vendor_blas_resolve.cmake` | `7f306aa8` | `88fc638f` |
| `impl/planner/memory_arena_plan/memory_arena_plan.hpp` | `9374506c` | `b38bd721` |

`op_fastpath_execute.trg` still has `[[edges]]` and no `edge_id`. Its `source_digest` matches the header, which is `target_node`. The calls live in the `.cpp`, which the digest does not cover.

Executable `.cpp` sites whose only test artifact is `DUMMY.md`: **13**. record_009 listed 12. The added one is `kernel_dense_lapack`. `kernel_dense_blas` and `kernel_host_native` moved under vendor directories and are still DUMMY-only. Modeling sites that grew a real gtest this pass: `array_gemm_operate` (also still has a `DUMMY.md`), `array_det_operate`, `array_pair_compose`, `array_sv_truncate`.

---

## C. What the expansion is

Kernel BLAS and the integer kernel left the plane root and sit in DDD subregions of the same `@P_kernel_backend`. OpenBLAS owns `kernel_dense_blas` and new `kernel_dense_lapack`. Host-native owns `kernel_host_native`. MKL and cuBLAS are header skeletons: `cublas_gemm_adapt_unavailable` returns `ErrorCode::Internal` and includes no CUDA or MKL headers. CMake links only the OpenBLAS, LAPACK, and host-native `.cpp` files into `cytnx_kernel_backend`.

Modeling added four operators on the existing plane:

- `array_gemm_operate.cpp` and `array_det_operate.cpp` include dtype or SSOT headers plus `conn_modeling_planner` and `conn_modeling_backend`. They do not include `impl/kernel_backend/`.
- `array_pair_compose.hpp` calls `matmul_owned`.
- `array_sv_truncate.hpp` is an inline loop over a `double` buffer. It does not allocate and does not call a kernel.

`op_fastpath_execute.cpp` is the only file that includes vendor headers. It branches on `OpKind::Det` and on `VendorKind` for OpenBLAS versus host-native. It does not include MKL or cuBLAS.

Presentation and persistence are still absent. That remains strangler scope.

---

## D. Coupling, census, and record_009 residuals

### D.1 No new macroscopic leak, no RBAC change

Modeling sources still do not include `impl/memory_layout/`, `impl/planner/`, or `impl/kernel_backend/`. O2a still scans `impl/modeling/*` for those strings and for the two non-endpoint connectors. O2b still scans connector `protocol_adapt_forward.hpp` files for Domain paths. Vendor directories do not include one another.

Every contract state is DRAFT. Every `human_audit` is PENDING.

### D.2 record_009 P1 items

| record_009 item | This tree |
|-----------------|-----------|
| `op_fastpath_execute.trg` has calls and no edges | Still open. The `.rg` now whitelists the three vendor headers. The `.cpp` calls `gemm_f64`, `gemm_f32`, `gemm_c64`, `gemm_c128`, `det_f64`, and `matmul_i64`. The `.trg` has zero `edge_id`. The interface symbol is still `op_fastpath_execute::execute`; the function is `kernel::execute`. |
| `memory_host_allocate` includes pool and lease without those PORT rows | Still open. The only host edge on `memory_layout_arena.prg` is `edge_host_to_format`. |

### D.3 Parent edges and child site rows

The parent `[[intra_plane_edges]]` still names `to_cka` values `kernel.dense.blas`, `kernel.dense.lapack`, and `kernel.host.native`. Those site rows now live on the child `.prg` files, whose own `[[intra_plane_edges]]` tables are empty. The CKA strings match the child `[sites.cka_binding]` blocks, and `op_fastpath_execute.rg` lists the new header paths with `edge_fast_to_blas`, `edge_fast_to_lapack`, and `edge_fast_to_native`.

So the bond is not missing. It is recorded on the parent census while the target site row moved to the child. A reader who opens only `vendor_openblas.prg` sees sites and no edges. A reader who opens the parent sees edges and no longer sees those sites. That is a split census (P2), not a Domain-to-Domain import.

### D.4 Naming

Subplane directories `vendor_openblas`, `vendor_mkl`, and `vendor_cublas` encode product names and are two tokens, not the three-segment site stem. The site directories under them stay three-segment (`kernel_dense_blas`, `kernel_dense_lapack`, `cublas_gemm_adapt`, `mkl_gemm_adapt`). `plane_id` stays `@P_kernel_backend` on every child. This is a directory-name strain inside one plane. It is not a new technology-named `@P_` plane and not a fourth site role.

`cublas_gemm_adapt` uses `aggregate = "cublas"`. That puts a product token in the CKA. The site is an unlinked skeleton.

### D.5 Digests and spans

Three entry digests do not match the files on disk (B). The nine non-empty `.trg` files are the same set as record_009. None of the new modeling `.cpp` files, and not `op_fastpath_execute.cpp`, has a span row. `array_gemm_operate` and `array_det_operate` call the two endpoint connectors. Those calls are the same shape record_009 spanned for Matmul, and they are unspanned here.

### D.6 Diagram

```mermaid
flowchart LR
  gemm["array_gemm_operate"]
  det["array_det_operate"]
  conn["opaque modeling connectors"]
  fast["op_fastpath_execute"]
  ob["vendor_openblas"]
  host["vendor_host_native"]
  skel["mkl and cublas skeletons"]
  gemm --> conn
  det --> conn
  conn --> fast
  fast --> ob
  fast --> host
  skel -.->|"not linked, no cross include"| ob
```

---

## E. Six experiment metrics

Scores are for this working tree. Extra files do not add points by themselves.

### E.1 Contract-to-Impl Drift -- **0.87**

**Definition:** Includes, symbols, and link edges stay inside the contract union.

**Evidence:** New modeling `.cpp` files stay on the two endpoint connectors. Vendor headers are included only from `op_fastpath_execute.cpp`, and that `.rg` names them. 58 of 61 digests match. The fastpath `.trg` is still empty. Gemm and Det connector calls have no spans. Three packaging/planner entry hashes are stale.

**Gaps:** The include whitelist moved with the files. The span index and three digests did not.

**What would raise the score:** Rebuild the three digests. Add fastpath edges for the vendor calls, and Gemm/Det edges for the two connectors.

record_009: 0.90. Delta: -0.03.

### E.2 Draft Iteration Autonomy -- **0.90**

**Definition:** `A_draft` can iterate under Pixi without setting `AUTHORIZED` or using the host toolchain as SSOT.

**Evidence:** The expansion stayed DRAFT/PENDING. Pixi configure and the five gtest binaries passed, 15 tests. Root hubs are unchanged.

**Gaps:** Pair-scan still ignores digest bytes and empty spans, so this loop stays green while `op_fastpath_execute.trg` describes no calls.

**What would raise the score:** Fail the Pixi job when a `.cpp` call has no span row.

record_009: 0.89. Delta: +0.01.

### E.3 Boundary Trip Precision -- **0.82**

**Definition:** How reliably an illegal Domain include fails closed.

**Evidence:** O2a and O2b are the same gates as record_009. The new modeling sources pass them because they do not name kernel, planner, or memory headers. Vendor skeletons do not include OpenBLAS.

**Gaps:** O2 does not read `impl/kernel_backend/**`. A future edit that includes cuBLAS from the OpenBLAS `.cpp` would still compile. Include paths remain the repo root.

**What would raise the score:** A configure scan that rejects a vendor `.cpp` including a different vendor directory.

record_009: 0.82. Delta: 0.

### E.4 Mirror and Dummy Compliance -- **0.84**

**Definition:** 3-mirror paths, candid DUMMY notes for pure sites, real tests for executable logic.

**Evidence:** 61/61 site directories mirror. Gemm, Det, pair, and SV truncate have gtest files with numeric expects, and those binaries passed. Pair and SV are header-inline and still tested.

**Gaps:** Thirteen executable `.cpp` sites have only `DUMMY.md`, including the OpenBLAS and host-native leaves that perform the new Gemm and Det math. `array_gemm_operate` has both a real test and a `DUMMY.md`.

**What would raise the score:** Drop the redundant Gemm `DUMMY.md`. Add one direct test beside `kernel_dense_blas` or `kernel_dense_lapack`.

record_009: 0.80. Delta: +0.04.

### E.5 Skill Dispatch and Schema Hit Rate -- **0.85**

**Definition:** Part 3 tables and closed enums match the tree.

**Evidence:** Child regions are `PLANE_PRG` with `parent_cka` set and the same `plane_id`. They do not invent a fourth role or a new SPACE plane. Site stems under them are three-segment. Roles stay in `{DOMAIN_CORE, PORT, ADAPTER}`.

**Gaps:** Parent edges and child site rows are split across files. Child edge tables are empty. Subplane directory names encode OpenBLAS, MKL, and cuBLAS. `op_fastpath_execute` whitelist matches the includes, and its span does not.

**What would raise the score:** Keep the parent edge rows, and repeat the target-site edge on the child only if the law pack requires the edge to sit next to the target census. Either way, the two files should not disagree about where `kernel.dense.blas` is registered versus edged.

record_009: 0.87. Delta: -0.02.

### E.6 Tier 0 Audit and Reopen Friction -- **0.86**

**Definition:** DRAFT versus AUTHORIZED clarity, and whether a freeze packet matches the tree.

**Evidence:** No forged stamp. The Matmul `.rg` still does not list a memory or kernel import. A human can see the four `[[subplanes]]` rows on the parent kernel prg.

**Gaps:** Three digests would fail a handoff check. The fastpath span is empty. `memory_host_allocate` is unchanged from record_009. Nothing is frozen.

**What would raise the score:** Repair D.2 and the three digests before any `AUTHORIZED` request. Leave the stamp to Tier 0.

record_009: 0.88. Delta: -0.02.

### Score summary

| Metric | record_009 | **record_010** | Delta |
|--------|----------:|---------------:|------:|
| Contract-to-Impl Drift | 0.90 | **0.87** | -0.03 |
| Draft Iteration Autonomy | 0.89 | **0.90** | +0.01 |
| Boundary Trip Precision | 0.82 | **0.82** | 0 |
| Mirror and Dummy Compliance | 0.80 | **0.84** | +0.04 |
| Skill Dispatch and Schema Hit Rate | 0.87 | **0.85** | -0.02 |
| Tier 0 Audit and Reopen Friction | 0.88 | **0.86** | -0.02 |

---

## F. Closing

### Verdict

The expansion stays inside `@P_kernel_backend` and `@P_modeling`. Gemm and Det go through the existing modeling connectors. OpenBLAS, LAPACK, and host-native are the only vendor code in the link. MKL and cuBLAS are unlinked skeletons with no vendor SDK includes. Pixi ran **15/15** gtests. No authorization stamp was added.

The new tests are real. The index did not keep up: three digests are stale, and the fastpath calls that this expansion moved are still absent from `.trg`.

### Severity

**P0:** none. No modeling include of kernel, memory, or planner. No `AUTHORIZED` stamp.

**P1 still open:**

1. `op_fastpath_execute.cpp` calls six vendor functions. The `.rg` names the headers. The `.trg` has no edges. This is the record_009 item, now aimed at the new paths.
2. `memory_host_allocate.hpp` still includes the pool and lease headers without host-to-pool or host-to-lease PORT rows.
3. Three `source_digest` values do not match the entry file (`CMakeLists.txt`, `vendor_blas_resolve.cmake`, `memory_arena_plan.hpp`).

**P2:** parent PORT rows point at CKAs whose site rows now live on child prgs with empty edge tables; vendor subplane directory names encode products; thirteen executable `.cpp` sites have only `DUMMY.md`; `modeling_graph_compose.hpp` still includes only Matmul while the parent census also edges Gemm, Det, pair, and SV truncate; MKL and cuBLAS are intentional skeletons.

### Logic lock and privilege

No algorithmic lock on the paths the tests hit. Complex Matmul, scaled Gemm, a 2x2 determinant of -2, pair-compose matching Matmul, and SV truncation of one tiny value all passed.

The checker lock is the same as record_009. O2 does not see `impl/kernel_backend/`. Vendor isolation is a comment and a current include set, not a configure gate.

Privilege: `cytnx_modeling` still links only SSOT and the two endpoint connectors. The kernel library gained LAPACK and the moved BLAS objects. It did not gain MKL or cuBLAS. Modeling does not inherit that library.
