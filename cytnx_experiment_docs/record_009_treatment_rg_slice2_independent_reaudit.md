# record_009: independent re-audit after the record_008 repair

English experiment record. Same A-F shape, six metrics, and P0/P1/P2 scale as [`record_008_treatment_rg_slice2_independent_audit.md`](record_008_treatment_rg_slice2_independent_audit.md). This pass reads the working tree after the draft agent repaired the record_008 findings. It does not rewrite `record_001` through `record_008`. No `proto/`, `impl/`, or `test/` file was edited. No contract was stamped `AUTHORIZED`.

## A. Metadata

| Field | Value |
|-------|-------|
| Record id | `record_009` |
| Date | 2026-12-09 |
| Auditor stance | Independent of the draft agent that applied the repair |
| Prior standard | `record_008` (0.83 / 0.88 / 0.74 / 0.82 / 0.80 / 0.85) |
| Branch | `experiment/layout` |
| Treatment path | `cytnx_treatment_rg/` |
| Latest commit | `69612431` (repair is still a dirty working tree on top of that commit) |
| Contract state | Every `.prg` and `.rg` is `state = "DRAFT"`, `human_audit = "PENDING"`. Zero `AUTHORIZED`. |
| pair_scan | `tools/pair_scan_rg_trg.sh` => `pair_scan_orphans=0` (pairing only) |
| gtest | **8/8 PASSED** (re-executed this pass; binary mtime is after every current `impl/` source, so no rebuild) |

### Exact gtest command (re-executed)

From `cytnx_treatment_rg/`:

```bash
export PATH="$HOME/.pixi/bin:$PATH"
MAN=impl/packaging/env_recipe_define/pixi.toml
pixi run --manifest-path "$MAN" -- \
  ./build/openblas-cpu/impl/packaging/build_graph_compose/array_matrix_multiply_test
```

Observed:

```text
[==========] 8 tests from 1 test suite ran. (0 ms total)
[  PASSED  ] 8 tests.
```

Same eight cases as record_008: `IntegerMatmulSmoke`, `IntegerWideSigned`, `IntegerNarrowSigned`, `DtypePromoteFloat32Float64Multiply`, `ZeroExtentInnerDim`, `ZeroExtentEmptyRows`, `ExtentMismatch`, `DoubleSmokeOwned`.

---

## B. Inventory delta

Contract cardinality is unchanged: **13** `.prg`, **54** `.rg`, **54** `.trg`, 54/54 site mirrors under `proto/`, `impl/`, and `test/`. Root hubs are unchanged and all five paths exist (`pixi.toml`, `CMakeLists.txt`, `CMakePresets.json`, `.gitignore`, `.github/workflows/pixi_matmul.yml`).

| Check | record_008 | **record_009** |
|-------|----------:|---------------:|
| `source_digest` matches `target_node` bytes | 48 / 54 | **54 / 54** |
| `sha256:PENDING_IMPL` | 0 | 0 |
| `.trg` files with at least one `edge_id` | 5 | **9** |
| `.trg` files with an empty edge list | 49 | **45** |
| Quoted includes absent from that site's `[[allowed_imports]]` | 54 | **43** |

The nine spanned files are the Matmul site, the planner pipeline, memory compose, kernel dispatch, and the five forward adapters `conn_modeling_planner`, `conn_modeling_backend`, `conn_planner_memory`, `conn_planner_backend`, `conn_packaging_backend`.

Of the 45 empty indexes, one sits on a live cross-site call: `op_fastpath_execute.cpp` calls `gemm_f64`, `gemm_f32`, and `matmul_i64`. The other empty files are type includes or sites with no cross-site include. Packaging CMake/Pixi leaves and the SSOT leaves that do not include siblings are in that second set. `schema_handle_define` and `schema_network_define` do include siblings; those includes are now on the plane PORT rows and on the site `.rg`, and they are not function calls, so the empty `.trg` is a missing type span rather than a hidden call.

Executable `.cpp` sites whose only test artifact is `DUMMY.md`: **12** (record_008 listed 10). The two additions are `conn_planner_backend` and `conn_packaging_backend`, which gained `.cpp` files in this repair. The only REAL gtest remains `test/modeling/array_matrix_multiply/array_matrix_multiply_test.cpp`.

---

## C. Architecture vs the 2.0 plan

Unchanged strangler scope. Six planes, six 1-to-1 connectors, no presentation or persistence. Owned results stay on SSOT `DenseBufferView` / `ArenaLease`. `keep_alive` is no longer a field of `ColdPlanResult`. It is an opaque `std::shared_ptr<void>` on modeling `MatmulOwnedResult` and an out-parameter through the planner connector. OpenBLAS stays private to `cytnx_kernel_backend`.

---

## D. record_008 findings, closed and still open

### D.1 Closed

**No RBAC change.** Still DRAFT / PENDING. The repair did not stamp `AUTHORIZED`.

**Digest drift closed.** All 54 entry files hash to the `source_digest` stored beside them. record_008's six stale entries (Matmul header, planner header, `schema_handle`, both opaque modeling connectors, `CMakeLists.txt`) match now.

**Dormant kernel header closed.** `conn_planner_backend/protocol_adapt_forward.hpp` includes only SSOT schemas and declares `adapt_forward_bind`. The kernel include and `kernel::dispatch_bind` live in the sibling `.cpp`. The `.rg` names `conn_planner_backend::adapt_forward_bind` and whitelists the kernel header with the note that the include is for the `.cpp`. The `.trg` row is line 8, `return kernel::dispatch_bind`. `planner_pipeline_compose.cpp` still does not include this header.

**Packaging header closed.** `conn_packaging_backend/protocol_adapt_forward.hpp` has no Domain include. `adapt_forward_vendor` returns the vendor string from the `.cpp`, which includes `vendor_probe_contract.hpp`.

**SSOT inert axiom repaired on the points record_008 named.** `schema_handle_define.hpp` has no `inline` function and no `shared_ptr`. `ColdPlanResult` is a POD of plan, arena, schedule, request, and `ArenaLease`. The site `.rg` still bans `BEHAVIORAL_FUNCTION_BODY` and still says `ownership_model = "VALUE_COPY"`. That text now matches the header. Matmul builds the view with a `BufferHandle` aggregate in `array_matrix_multiply.cpp` instead of `ssot::buffer_from_lease`.

**SSOT census for those two sites.** `ssot_schema_catalog.prg` has six `[[intra_plane_edges]]` rows (`handle` to dtype, layout, network; `network` to dtype, device, layout). `schema_handle_define.rg` and `schema_network_define.rg` list the matching `[[allowed_imports]]`.

**Connector SSOT bindings.** `root_space_bind.prg` now has `bind_conn_planner_backend_ssot`, `bind_conn_memory_backend_ssot`, and `bind_conn_packaging_backend_ssot` in addition to the three bindings record_008 already counted.

**Hot-path spans that were mis-aimed or empty.** `matmul_owned` is the function that contains the connector calls (lines 26 and 41). `matmul` line 46 calls `matmul_owned`, and e003 says so. `backend_dispatch_compose.trg` has three edges (`dispatch_execute` to `bind_schedule` and `execute`, `dispatch_bind` to `bind_schedule`). `memory_layout_compose.trg` has two edges (`materialize` to `host_allocate`, `materialize_zero` to `materialize`).

**Link surfaces record_008 marked P2.** `cytnx_conn_planner_memory` links `cytnx_memory_layout` as `PRIVATE`. `cytnx_conn_memory_backend` is an INTERFACE to `cytnx_ssot` only. It no longer aggregates memory and kernel.

### D.2 Active Matmul path (still lawful)

`array_matrix_multiply.cpp` includes its header, `dtype_promote_resolve.hpp`, and the two endpoint connector headers. It does not include `impl/memory_layout/`, `impl/planner/`, `impl/kernel_backend/`, `conn_planner_memory`, or `conn_memory_backend`. Those connector headers include SSOT only. Domain calls stay in the `.cpp` files.

`cytnx_modeling` still links only `cytnx_ssot` (PUBLIC) and the two endpoint connectors (PRIVATE).

### D.3 What record_008 P1 did not fully clear

**Live kernel calls with an empty `.trg` (P1, span only).** `op_fastpath_execute.cpp` is on the hot path: `dispatch_execute` calls `kernel::execute`, and `execute` calls `gemm_f64` / `gemm_f32` / `matmul_i64`. The plane already has `edge_fast_to_blas` and `edge_fast_to_native`. The site `.rg` whitelists those two headers. The paired `.trg` has no `edge_id`. The `.rg` interface symbol is `op_fastpath_execute::execute`; the function in the file is `kernel::execute`. The bond exists. The span and the public symbol do not.

**Same-plane calls from `memory_host_allocate` without a PORT row (P1, census).** The header is included by the compiled `memory_layout_compose` path. `host_allocate` calls `issue_lease(pool, ...)`. The header includes `arena_workspace_pool.hpp` and `arena_lease_issue.hpp`. `memory_layout_arena.prg` has `edge_host_to_format` only for this site. It has no host-to-pool or host-to-lease row. The site `.rg` whitelists only `layout_format_contract.hpp`. This is intra-plane, not a Domain-to-Domain leak.

### D.4 Census lag that stays P2

A quoted-include scan still finds **43** includes that are not on that site's `[[allowed_imports]]`. Almost all are SSOT headers on planes that already have a `[[ssot_bindings]]` row (`bind_memory_ssot`, `bind_kernel_ssot`, `bind_modeling_ssot`, `bind_planner_ssot`, or a connector binding) while the individual site `.rg` lists only some of those headers. Examples on compiled or Matmul-visible headers:

- `array_matrix_multiply.hpp` includes `schema_error_define.hpp`. The `.rg` lists network, handle, dtype, and layout, not error. The same header uses `<memory>` for `keep_alive`; that external include is not on the `.rg`.
- `memory_layout_compose.hpp` includes `schema_network`, `schema_handle`, and `schema_error`. The `.rg` lists `schema_layout` only.
- Connector `protocol_schema_define.hpp` files include SSOT schemas with empty `.rg` import lists.
- `op_fastpath_execute.hpp` includes three SSOT schemas the `.rg` does not name (the BLAS and native headers are named).

These are site-whitelist gaps under an existing plane binding. They are not a second copy of the record_008 kernel-in-header bug.

`modeling_graph_compose.hpp` includes `array_matrix_multiply.hpp`. The plane has `edge_compose_to_matmul`. That header is not in the `cytnx_modeling` link set. Dormant same-plane include, not a new macroscopic edge.

### D.5 Tripwire

O2 is wider than in record_008.

- O2a still scans `impl/modeling/*` and rejects `memory_layout`, `planner`, `kernel_backend`, `conn_planner_memory`, and `conn_memory_backend`.
- O2b scans every `impl/connectors/*/protocol_adapt_forward/protocol_adapt_forward.hpp` and rejects includes of `planner`, `memory_layout`, `kernel_backend`, `packaging`, and `modeling`.

O2b would have failed configure on the record_008 `conn_planner_backend.hpp`. It does not scan connector `.cpp` files, which is where Domain includes are supposed to live. It does not scan `protocol_schema_define.hpp`. Every library still publishes `PUBLIC` / `INTERFACE` include of the repo root, so an include O2 does not read still compiles.

The connector `.rg` files still authorize a Domain header with `source_kind = "CROSS_PLANE_CONNECTOR"` and `bond_id` equal to that connector. That is the same mediator label record_008 recorded. The physical split (SSOT header, Domain `.cpp`) is intact, including the two connectors repaired in this pass. It is not a new privilege class and not an `AUTHORIZED` stamp.

### D.6 Diagram

```mermaid
flowchart LR
  modeling["modeling Matmul TU"]
  hppMP["opaque modeling_planner.hpp"]
  hppMB["opaque modeling_backend.hpp"]
  planner["planner"]
  mem["memory PRIVATE via connector cpp"]
  kernel["kernel dispatch"]
  fast["op_fastpath execute"]
  blas["dense BLAS and native"]
  modeling --> hppMP
  modeling --> hppMB
  hppMP --> planner
  hppMB --> kernel
  planner --> mem
  kernel --> fast
  fast -.->|"calls exist, trg empty"| blas
```

---

## E. Six experiment metrics

Scores are for this working tree. record_008 is the comparison, not a self-score to copy.

### E.1 Contract-to-Impl Drift -- **0.90**

**Definition:** Degree to which includes, symbols, and link edges stay inside the contract union.

**Evidence:** Digests are 54/54. The Matmul include set matches the two endpoint connectors plus one same-plane promote header. The two record_008 header leaks are gone. Dispatch and memory-compose calls are spanned and the line text matches. `op_fastpath_execute.trg` is empty while `execute` calls BLAS and the integer kernel. `memory_host_allocate` calls `issue_lease` without a PORT row.

**Gaps:** Span and whitelist lag on the kernel leaf and on one memory header. Side SSOT headers are still unnamed on many `.rg` files.

**What would raise the score:** Add the three `op_fastpath` call rows and the host-to-lease / host-to-pool PORT rows, then list the SSOT headers those live headers actually include.

record_008: 0.83. Delta: +0.07.

### E.2 Draft Iteration Autonomy -- **0.89**

**Definition:** `A_draft` can iterate contracts and code under Pixi without setting `AUTHORIZED` or treating the host toolchain as SSOT.

**Evidence:** The repair stayed DRAFT/PENDING. Pixi re-ran the 8 gtests against a binary newer than the sources. Root hubs still delegate at packaging.

**Gaps:** Pair-scan still ignores digest and span contents. There is still no per-site test for the kernel leaf, so a span omission does not fail the local loop.

**What would raise the score:** Teach the Pixi job to reject an empty `.trg` when the paired `.cpp` contains a cross-site call.

record_008: 0.88. Delta: +0.01.

### E.3 Boundary Trip Precision -- **0.82**

**Definition:** How reliably an illegal Domain include fails closed.

**Evidence:** O2a is unchanged and still real. O2b now fails configure if a connector **public header** includes a Domain plane. That is the record_008 bypass, and it is closed as a header pattern. `PRIVATE` memory and kernel links match the `.cpp` mediation.

**Gaps:** The gate is still a string scan. Connector `.cpp` files are invisible to it by design. Repo-root `PUBLIC` includes mean any other file can still name a foreign header. O2b does not read `protocol_schema_define.hpp`.

**What would raise the score:** A negative configure fixture that puts a Domain include into one connector header and expects `FATAL_ERROR`, plus a scan that does not depend on the repo-root include path for consumers.

record_008: 0.74. Delta: +0.08. The gain is O2b, not a compiler sandbox.

### E.4 Mirror and Dummy Compliance -- **0.80**

**Definition:** 3-mirror paths, candid DUMMY notes for pure sites, real tests for executable DOMAIN_CORE or ADAPTER logic.

**Evidence:** 54/54 mirrors. The Matmul gtest is real and was re-run. Pure SSOT and packaging sites may stay DUMMY.

**Gaps:** Twelve sites with a `.cpp` body have only `DUMMY.md`. record_008 counted ten. The two new `.cpp` files are the right place for the Domain calls, and they did not gain a test. Sec. 1.2.2 still says a DUMMY note must not stand in for executable adapter logic. Indirect coverage through the eight Matmul tests remains.

**What would raise the score:** One direct test for `op_fastpath_execute` or `kernel_dense_blas`.

record_008: 0.82. Delta: -0.02. Mirrors did not regress. The executable-DUMMY count went up.

### E.5 Skill Dispatch and Schema Hit Rate -- **0.87**

**Definition:** Part 3 tables and closed enums, and whether those tables match the tree.

**Evidence:** SPACE tables, connector `plane_class`, and the role enum are intact. SSOT now has PORT rows and site whitelists for the two schema sites that include siblings. Three connector SSOT bindings were added. Repaired connector symbols match the headers (`adapt_forward_bind`, `adapt_forward_vendor`, `adapt_forward_cold` with the keep-alive out-param).

**Gaps:** `CROSS_PLANE_CONNECTOR` plus the connector's own `bond_id` is still the label used to allow a Domain include from the mediator `.cpp`. `op_fastpath_execute` has the PORT rows and the whitelist, and an empty span plus a mismatched symbol. Many stub `.rg` files still omit SSOT headers the `.hpp` includes.

**What would raise the score:** Span the fast-path calls under the existing `edge_fast_to_blas` / `edge_fast_to_native` ids, and rename the `.rg` symbol to the function that exists.

record_008: 0.80. Delta: +0.07.

### E.6 Tier 0 Audit and Reopen Friction -- **0.88**

**Definition:** DRAFT vs AUTHORIZED clarity, and whether a freeze packet would match the tree.

**Evidence:** No forged stamp. Digests match, so a human is no longer asked to trust six stale hashes. The Matmul `.rg` still describes the two endpoint connectors and does not list a memory import. `ColdPlanResult` on the `.rg` matches the POD header.

**Gaps:** A strict checker would still fail `memory_host_allocate` (includes without PORT rows) and `op_fastpath_execute` (calls without spans). Side SSOT whitelists are incomplete. Nothing is frozen, so reopen granularity is still unexercised.

**What would raise the score:** Close D.3 before any `AUTHORIZED` request. Leave the stamp to Tier 0.

record_008: 0.85. Delta: +0.03.

### Score summary

| Metric | record_008 | **record_009** | Delta |
|--------|----------:|---------------:|------:|
| Contract-to-Impl Drift | 0.83 | **0.90** | +0.07 |
| Draft Iteration Autonomy | 0.88 | **0.89** | +0.01 |
| Boundary Trip Precision | 0.74 | **0.82** | +0.08 |
| Mirror and Dummy Compliance | 0.82 | **0.80** | -0.02 |
| Skill Dispatch and Schema Hit Rate | 0.80 | **0.87** | +0.07 |
| Tier 0 Audit and Reopen Friction | 0.85 | **0.88** | +0.03 |

---

## F. Closing

### Verdict

The record_008 repair landed. The six stale digests match. The connector headers that included Domain planes no longer do. SSOT `ColdPlanResult` is a POD, and the keep-alive lives on the modeling result. O2 now also rejects Domain includes in connector public headers. Link edges that used to publish memory or kernel through a fat INTERFACE are narrowed. Pixi gtest is **8/8**. No authorization stamp was added.

The tree is a cleaner DRAFT packet than record_008. It is not a clean freeze.

### Severity

**P0:** none. No compiling Domain-to-Domain include from modeling. No `AUTHORIZED` stamp.

**record_008 P1 status:**

| record_008 item | This tree |
|-----------------|-----------|
| `conn_planner_backend.hpp` includes kernel | Closed. Call is in the `.cpp`. O2b covers the header. |
| Six `source_digest` mismatches | Closed. 54/54. |
| SSOT `buffer_from_lease`, `shared_ptr`, empty intra-plane edges | Closed on the header, the `.rg`, and the plane PORT rows. |
| Empty spans on kernel dispatch and memory compose | Closed. |
| Matmul `.trg` mis-labeled `run_owned` as `matmul_owned` | Closed. `matmul_owned` is the caller. |
| Three connector planes lacked `[[ssot_bindings]]` | Closed. |
| Executable sites with only `DUMMY.md` | Open. 12 sites, was 10. |

**P1 still open:**

1. `op_fastpath_execute.cpp` calls BLAS and native kernels. The PORT rows and the `.rg` whitelist exist. The `.trg` has no edges, and the interface name does not match `kernel::execute`.
2. `memory_host_allocate.hpp` calls `issue_lease` and includes the pool and lease headers. The plane has no host-to-pool or host-to-lease PORT, and the `.rg` does not list those headers.

**P2:** the 43 site-level SSOT whitelist omissions under an existing plane binding (including `schema_error` and `<memory>` on the Matmul header); empty `.trg` files that have no cross-site call; O2 still a text scan with repo-root include paths; the connector self-bond label for Domain `.cpp` includes; root `pixi.lock` still an empty unregistered lock.

### Logic lock and privilege

No algorithmic lock. The eight tests pass, including zero-extent and extent mismatch. keep-alive is returned on `matmul_owned` and is copied out before `matmul` returns, so the owned buffer stays alive for the caller of `matmul_owned`.

The checker lock is narrower than in record_008. A Domain include in a connector public header now fails configure. A Domain include in a connector `.cpp`, or a missing span on `op_fastpath`, still does not. That second gap is index honesty, not a runtime privilege grant.

Privilege: modeling still does not inherit memory or kernel libraries. `PRIVATE` is now the link mode for `cytnx_conn_planner_memory`, `cytnx_conn_planner_backend`, and the two modeling connectors. Repo-root include directories remain public, so the compiler is not the privilege wall. O2a and O2b are.
