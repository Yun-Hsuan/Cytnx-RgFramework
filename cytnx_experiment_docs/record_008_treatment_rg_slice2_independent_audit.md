# record_008: independent audit of treatment_rg Slice-2 working tree

English experiment record. Independent read of the current `cytnx_treatment_rg` working tree, using the same A-F shape and six metrics as [`record_001_treatment_rg_slice2_strangler_metric_audit.md`](record_001_treatment_rg_slice2_strangler_metric_audit.md).

This pass does not rewrite `record_001` through `record_007`. Those later records are draft-agent self-checks. Scores below are not seeded from [`record_007`](record_007_treatment_rg_slice2_opaque_sibling_connectors.md). No `proto/`, `impl/`, or `test/` file was edited. No contract was stamped `AUTHORIZED`.

## A. Metadata

| Field | Value |
|-------|-------|
| Record id | `record_008` |
| Date | 2026-12-09 |
| Auditor stance | Independent of the draft agent that wrote records 003-007 |
| Branch | `experiment/layout` |
| Treatment path | `cytnx_treatment_rg/` |
| Latest commit | `69612431` (`feat(treatment): bootstrap Slice-2 Matmul strangler with Pixi-isolated env`) |
| Tree measured | Dirty working tree on top of `69612431` (post-commit code passes are uncommitted) |
| Baseline role | Read-only numerical-parity intent for the eight Matmul gtests only |
| Contract state | 67 `state = "DRAFT"` and 67 `human_audit = "PENDING"` across `.prg` and `.rg`. Zero `AUTHORIZED`. Zero non-PENDING `human_audit`. |
| Env SSOT | Pixi `impl/packaging/env_recipe_define/pixi.toml` |
| pair_scan | `tools/pair_scan_rg_trg.sh` => `pair_scan_orphans=0` (file pairing only; it does not check digests or spans) |
| gtest | **8/8 PASSED** on the existing Pixi binary (re-executed this pass; binary mtime is after every current `impl/` source) |

### What is uncommitted relative to `69612431`

The commit message still describes the Slice-2 mint. The working tree adds the later knives: opaque `conn_modeling_planner` / `conn_modeling_backend` `.cpp` siblings, `conn_planner_memory` `.cpp`, modeling/planner/SSOT/CMake edits, SPACE `[[ssot_bindings]]` for three connectors, `.github/workflows/pixi_matmul.yml`, `tools/pair_scan_rg_trg.sh`, `test/e2e/matmul_pixi_trace.sh`, and the slice2 remediation docs. This record scores that working tree, not the commit snapshot.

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

Tests: `IntegerMatmulSmoke`, `IntegerWideSigned`, `IntegerNarrowSigned`, `DtypePromoteFloat32Float64Multiply`, `ZeroExtentInnerDim`, `ZeroExtentEmptyRows`, `ExtentMismatch`, `DoubleSmokeOwned`.

The binary `build/openblas-cpu/.../array_matrix_multiply_test` is newer than every current `impl/**/*.{hpp,cpp}` and newer than `CMakeLists.txt`. This pass did not reconfigure CMake. The 8/8 result matches the sources on disk.

### Pixi / host contrast

| Item | Host (NOT SSOT) | Pixi (project SSOT) |
|------|-----------------|---------------------|
| Toolchain path | `/usr/bin/...` | `impl/packaging/env_recipe_define/.pixi/envs/default/bin/...` |
| Authority manifest | (none) | `impl/packaging/env_recipe_define/pixi.toml` |
| Authority lock | (none) | `impl/packaging/env_recipe_define/pixi.lock` |
| Root trampoline | `cytnx_treatment_rg/pixi.toml` | Forwards tasks into the authority manifest |
| Root `pixi.lock` | Present, 250 bytes, `packages: []` | Not the authority lock; not on `[[root_entry_hubs]]` |

---

## B. Expanded directory inventory

### B.1 Contract counts (proto only, this pass)

| Kind | Count |
|------|------:|
| `.prg` | 13 |
| `.rg` | 54 |
| `.trg` | 54 |
| `.rg` / `.trg` pairs | 54 (1:1); orphans = 0 |
| `impl/` files excluding `.pixi` | 66 |
| `test/` files | 57 |

| Region | `.prg` | `.rg` | `.trg` |
|--------|-------:|------:|------:|
| SPACE root (`root_space_bind.prg`) | 1 | 0 | 0 |
| `@P_ssot` | 1 | 7 | 7 |
| `@P_packaging` | 1 | 6 | 6 |
| `@P_modeling` | 1 | 5 | 5 |
| `@P_planner` | 1 | 6 | 6 |
| `@P_memory_layout` | 1 | 6 | 6 |
| `@P_kernel_backend` | 1 | 6 | 6 |
| connectors (6 planes) | 6 | 18 | 18 |
| **Total** | **13** | **54** | **54** |

Site directory mirrors: 54 proto site dirs, 54 matching `impl/` dirs, 54 matching `test/` dirs. No missing mirror, no extra site dir.

### B.2 Top-level hubs registered on `proto/root_space_bind.prg`

| Hub file | hub_kind | target_plane |
|----------|----------|--------------|
| `pixi.toml` | DELEGATE_HUB | `@P_packaging` |
| `CMakeLists.txt` | DELEGATE_HUB | `@P_packaging` |
| `CMakePresets.json` | DELEGATE_HUB | `@P_packaging` |
| `.gitignore` | INERT_META | NONE |
| `.github/workflows/pixi_matmul.yml` | DELEGATE_HUB | `@P_packaging` |

Root `CMakeLists.txt` is still `project` + `enable_testing` + `add_subdirectory(impl/packaging/build_graph_compose)`. Root `pixi.toml` only forwards tasks.

Unregistered at the treatment root, not scored as competing code roots: `docs/` (experiment convention for treatment notes), `tools/` (pair-scan helper), `.cursor/` (IDE), and root `pixi.lock` (empty lock, P2). The workflow file exists and is registered. Its steps install Pixi and run the packaging preset; they are thicker than a one-line trampoline (P2 hub thickness, not domain logic).

### B.3 Explicit absences (strangler scope, not violations)

- No `@P_presentation`, no `@P_persistence`
- No UniTensor / Network / CUDA / cuTENSOR catalog
- No `conn_modeling_memory` (modeling does not own a direct memory connector)
- Deferred 2.0 presentation/persistence connectors

### B.4 Impl leaves that differ from the record_001 tree

Plane stems are unchanged. New or rewritten translation units on the working tree:

```text
impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.cpp
impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.cpp
impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.cpp
impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp   # no memory_layout includes
impl/planner/planner_pipeline_compose/planner_pipeline_compose.cpp
impl/ssot/schema_handle_define/schema_handle_define.hpp         # ColdPlanResult added
```

Census `impl_file` / `.rg` `target_node` for those connector sites remains `protocol_adapt_forward.hpp`. The `.cpp` files are extra leaves beside the digested entry. That matches the treatment playbook. It also means behavior can change without moving `source_digest`.

### B.5 Tests: REAL vs DUMMY

| Path | Kind |
|------|------|
| `test/modeling/array_matrix_multiply/array_matrix_multiply_test.cpp` | REAL gtest, 8 cases |
| `test/modeling/array_matrix_multiply/integer_matmul_fixtures.hpp` | fixture header |
| `test/e2e/matmul_pixi_trace.sh` | shell wrapper that re-runs the same gtest binary |
| `test/ssot/schema_build_define/test_schema_build_define.cpp` | DUMMY cpp stub |
| Every other site dir | `DUMMY.md` |

Executable `.cpp` sites whose only test artifact is `DUMMY.md` (10):

- `connectors/conn_modeling_planner/protocol_adapt_forward`
- `connectors/conn_modeling_backend/protocol_adapt_forward`
- `connectors/conn_planner_memory/protocol_adapt_forward`
- `planner/planner_pipeline_compose`
- `memory_layout/memory_layout_compose`
- `kernel_backend/backend_dispatch_compose`
- `kernel_backend/kernel_dense_blas`
- `kernel_backend/kernel_host_native`
- `kernel_backend/op_fastpath_execute`
- `kernel_backend/plan_schedule_bind`

`kernel_dense_blas/DUMMY.md` is one line and does not say why a BLAS translation unit has no direct test. The eight Matmul gtests do exercise this path indirectly.

### B.6 `.trg` span coverage

| Check | Result |
|-------|--------|
| `sha256:PENDING_IMPL` | 0 |
| Entry file missing | 0 |
| `source_digest` matches `target_node` bytes | **48 / 54** |
| `.trg` files with at least one `edge_id` | **5 / 54** |
| `.trg` files with an empty edge list | **49 / 54** |

The five non-empty indexes are `array_matrix_multiply`, `planner_pipeline_compose`, and the three forward adapters `conn_modeling_planner`, `conn_modeling_backend`, `conn_planner_memory`. Live kernel and memory `.cpp` files are not spanned.

Digest mismatches (recorded prefix vs current SHA-256 prefix of the entry file):

| Entry | Recorded | On disk |
|-------|----------|---------|
| `impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp` | `27a43c0b` | `e2c46be7` |
| `impl/planner/planner_pipeline_compose/planner_pipeline_compose.hpp` | `0a4d60c1` | `9970ccf0` |
| `impl/ssot/schema_handle_define/schema_handle_define.hpp` | `e514dbd6` | `473f15f7` |
| `impl/connectors/conn_modeling_planner/.../protocol_adapt_forward.hpp` | `0e2fe601` | `435ac882` |
| `impl/connectors/conn_modeling_backend/.../protocol_adapt_forward.hpp` | `f93220c4` | `d1320986` |
| `impl/packaging/build_graph_compose/CMakeLists.txt` | `0b8b5328` | `cf51590c` |

These six are the entry files edited after the digest was written. Line spans on the hot path still land on real source lines (Section D.6). The digest itself is stale, so a handoff check that trusts `source_digest` would discard those edges.

---

## C. Architecture vs `refactoring_plan_2.0`

Same strangler reading as record_001. Six planes plus six 1-to-1 connectors. Presentation and persistence are still intentional gaps. Owned Matmul results stay on SSOT `DenseBufferView` / `ArenaLease`, not a modeling `Tensor`. OpenBLAS stays private to `cytnx_kernel_backend`.

The working tree improves the Matmul call shape relative to record_001: cold path is modeling -> opaque `conn_modeling_planner` -> planner -> `conn_planner_memory` -> memory; hot path is modeling -> opaque `conn_modeling_backend` -> kernel. That matches the Slice-2 checklist. The remaining gaps in Section D are census honesty and dormant headers, not a second copy of the old modeling-to-memory include.

---

## D. Coupling, privilege, and lock-in

### D.1 Active Matmul edges (lawful)

`impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp` includes only:

- its own header
- `impl/modeling/dtype_promote_resolve/dtype_promote_resolve.hpp` (`SAME_PLANE_PORT`, `edge_matmul_to_dtype`)
- `impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp`
- `impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp`

Both connector headers include only SSOT schemas. Domain calls live in the sibling `.cpp` files (`planner::run_cold`, `kernel::dispatch_execute`). Modeling does not include `impl/memory_layout/`, `impl/planner/`, `impl/kernel_backend/`, `conn_planner_memory`, or `conn_memory_backend`.

CMake agrees for the link graph that modeling actually uses:

```text
cytnx_modeling
  PUBLIC  cytnx_ssot
  PRIVATE cytnx_conn_modeling_planner
  PRIVATE cytnx_conn_modeling_backend
cytnx_conn_modeling_planner   PUBLIC ssot, PRIVATE cytnx_planner
cytnx_conn_modeling_backend   PUBLIC ssot, PRIVATE cytnx_kernel_backend
cytnx_planner                 PUBLIC ssot, PRIVATE cytnx_conn_planner_memory
```

O2 in `impl/packaging/build_graph_compose/CMakeLists.txt` is a configure-time `file(READ)` scan of `impl/modeling/*`. It fails the configure if those sources mention `impl/memory_layout/`, `impl/planner/`, `impl/kernel_backend/`, `conn_planner_memory`, or `conn_memory_backend`.

record_001 P0 (modeling Domain includes `arena_workspace_pool.hpp` and `layout_format_contract.hpp`) is **closed on the current TU**.

### D.2 No RBAC escalation

Searched every `.prg` and `.rg`. Every `state` is `DRAFT`. Every `human_audit` is `PENDING`. The string `AUTHORIZED` appears only in docs that forbid an agent from setting it. This pass did not find a forged freeze, a forged `human_audit`, or a connector registered as a site role / `edge_kind`.

### D.3 Latent Domain AST in a connector header (P1, not on the Matmul TU)

`impl/connectors/conn_planner_backend/protocol_adapt_forward/protocol_adapt_forward.hpp` includes `impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.hpp` and defines:

```cpp
inline ssot::ErrorCode adapt_forward_bind(...) {
  return kernel::dispatch_bind(req, sched);
}
```

The paired `.rg` whitelists only the same-plane schema header. It does not list the kernel header. Its `banned_ast` includes `CROSS_PLANE_DIRECT_IMPORT`. Its interface symbol is still `protocol_adapt_forward::apply`, which is not the function in the header. The paired `.trg` has no edges. SPACE has no `[[ssot_bindings]]` row whose `from_plane` is `@P_conn_planner_backend`, while the header also includes SSOT schemas.

`planner_pipeline_compose.rg` **does** whitelist this header (`source_kind = "CROSS_PLANE_CONNECTOR"`, `bond_id = "conn_planner_backend"`). `planner_pipeline_compose.cpp` does **not** include it today. So the kernel AST is not in the planner translation unit that the gtest links. The include becomes a Domain leak the moment a later edit follows the planner whitelist.

Same class, lower heat, for `conn_packaging_backend/protocol_adapt_forward.hpp`: the header includes `impl/packaging/vendor_probe_contract/vendor_probe_contract.hpp` and returns `packaging::VendorLinkProps`. The `.rg` does not list that import. `backend_dispatch_compose.rg` whitelists the connector header; `backend_dispatch_compose.hpp` does not include it. Vendor linking is done from CMake (`cytnx_resolve_openblas`), not from this header. Dormant.

`conn_memory_backend/protocol_adapt_forward.hpp` includes only SSOT and returns an `ArenaLease` by value. It does not include kernel headers. Its symbol is `adapt_forward_lease`, not the `.rg` symbol `protocol_adapt_forward::apply`. `cytnx_conn_memory_backend` is an INTERFACE that links **both** `cytnx_memory_layout` and `cytnx_kernel_backend`, and nothing links that target. Dead widened link surface (P2).

### D.4 SSOT is not fully inert, and its internal edges are unregistered (P1)

`proto/ssot/ssot_schema_catalog.prg` ends `[[intra_plane_edges]]` with no rows. No SSOT `.rg` has `[[allowed_imports]]`. These headers still include sibling sites:

- `schema_handle_define.hpp` includes dtype, layout, and network
- `schema_network_define.hpp` includes dtype, device, and layout

That is a cross-site include inside one plane with no PORT row and no whitelist (Sec. 1.1.1). The types are inert DTOs, so this is census incompleteness, not a second domain runtime. It would still fail a strict checker.

`schema_handle_define.hpp` also breaks its own `.rg`:

- `banned_ast` lists `BEHAVIORAL_FUNCTION_BODY`, and the header defines `inline BufferHandle buffer_from_lease(...)`.
- `ownership_model = "VALUE_COPY"` and `memory_policy = "NONE"`, while `ColdPlanResult` carries `std::shared_ptr<void> keep_alive`.

`buffer_from_lease` is the call at `array_matrix_multiply.cpp` line 33. The function is tiny and pure. It is still executable behavior on the SSOT plane, which the plane law says has zero runtime behavior. The `shared_ptr` is the keep-alive that makes owned results safe. Putting it in SSOT is a contract/axiom mismatch, not a hidden global and not a privilege stamp.

Three connector planes include SSOT without their own binding row: `@P_conn_planner_backend`, `@P_conn_memory_backend`, `@P_conn_packaging_backend`. The three connectors on the live Matmul path (`conn_modeling_planner`, `conn_modeling_backend`, `conn_planner_memory`) do have bindings.

### D.5 Link privilege that is contained, not inherited by modeling

`cytnx_conn_planner_memory` does `PUBLIC` link `cytnx_memory_layout` and `PUBLIC` include `"${CYTNX_ROOT}"`. Planner links that connector `PRIVATE`, so `cytnx_modeling` does not inherit the memory library. The connector header itself includes only SSOT, so the public header does not publish memory AST. The `PUBLIC` link is still a wider surface than the `.cpp` needs: any future `PUBLIC` consumer of `cytnx_conn_planner_memory` would receive memory.

Every library uses `PUBLIC` / `INTERFACE` include of the repo root. An illegal `#include` of another plane compiles unless some other gate rejects the source text. O2 is that gate, and it scans only `impl/modeling/*`. It does not read connector headers, so D.3 is invisible to it.

This is the lock-in that matters. It is not a Matmul deadlock (the eight tests pass, cold and hot both return). It is a checker-shaped lock: a clean `impl/modeling/` directory can be reported as "R1 none" while `conn_planner_backend.hpp` still inlines a kernel call, and while SSOT still has a function body. record_007's residual line ("None for R1") is true for the two modeling sibling headers and false for the class of bug.

A second, milder lock is vocabulary. The modeling-side connector `.rg` files authorize `impl/planner/...` and `impl/kernel_backend/...` with `source_kind = "CROSS_PLANE_CONNECTOR"` and `bond_id` equal to the connector itself. That enum is the consumer-side bond, used here as the mediator's own license to include a Domain header from the `.cpp`. The split (SSOT header, Domain `.cpp`) is the right shape. The label is stretched. It is not an authorization bypass.

### D.6 Hot-path spans exist and two of them mis-name the caller

`array_matrix_multiply.trg` has three edges. The lines exist:

| edge | claimed caller | line text |
|------|----------------|-----------|
| e001 | `array_matrix_multiply::matmul_owned` at line 27 | `adapt_forward_cold` inside anonymous `run_owned`, not inside `matmul_owned` |
| e002 | `matmul_owned` at line 42 | `adapt_forward_hot` inside the same `run_owned` |
| e003 | `matmul` at line 49 calls `matmul_owned` | line 49 calls `run_owned`; `matmul_owned` at lines 59-61 also calls `run_owned` |

The calls are real. The caller symbol on e001/e002 is the public wrapper, not the function that contains the line. e003 names a callee the line does not call. `conn_modeling_planner.trg` line 8 and `conn_modeling_backend.trg` line 8 match `return planner::run_cold` and `return kernel::dispatch_execute`. Those two rows are honest. Their `source_digest` values are not (D, B.6).

`backend_dispatch_compose.trg` has a digest and **zero** edges. The `.cpp` calls `plan_schedule_bind` and `op_fastpath_execute`. `memory_layout_compose.trg` is likewise empty while `memory_layout_compose.cpp` calls host allocation. Interface names on those `.rg` files (`backend_dispatch_compose::dispatch`, `memory_layout_compose::materialize`) do not match `kernel::dispatch_execute` / `memory::materialize`.

A quoted-include scan against each site's `[[allowed_imports]]` found 54 includes that are not on that site's whitelist. Most are SSOT headers on planes that already have a plane-level `[[ssot_bindings]]` row, or same-plane headers on stub sites whose `.rg` was never filled in. They are one family of census lag, not 54 separate macroscopic leaks. The one include in that set that crosses Domain AST in a public header is the kernel include in D.3, plus the packaging include beside it.

### D.7 Diagram

```mermaid
flowchart LR
  modeling["modeling Matmul TU"]
  hppMP["opaque modeling_planner.hpp"]
  hppMB["opaque modeling_backend.hpp"]
  planner["planner"]
  mem["memory via planner PRIVATE"]
  kernel["kernel"]
  poisoned["planner_backend.hpp includes kernel"]
  modeling --> hppMP
  modeling --> hppMB
  hppMP --> planner
  hppMB --> kernel
  planner --> mem
  planner -.->|"whitelisted, not included"| poisoned
  poisoned --> kernel
```

---

## E. Six experiment metrics

Scores are 0.0-1.0 for this working tree. record_007 numbers are quoted only as the self-check being reviewed. They are not the baseline for the arithmetic.

### E.1 Contract-to-Impl Drift -- **0.83**

**Definition:** Degree to which `impl/` includes, symbols, and link edges stay inside the contract union (PLANE_PRG `[[sites]]` + `.rg` + `.trg`).

**Evidence:**

- 54/54 site trinities exist. Matmul public symbols `matmul` / `matmul_owned` are on the `.rg`.
- The record_001 memory includes are gone. The two modeling connector headers match the "SSOT only" claim.
- 6/54 entry digests do not match the file named by `target_node`, including the Matmul header, both opaque connector headers, the planner header, `schema_handle`, and the build graph.
- 49/54 `.trg` files have no edges, including live kernel and memory translation units.
- Matmul e001/e002 attribute `run_owned` lines to `matmul_owned`.
- `conn_planner_backend.hpp` includes a kernel header the `.rg` does not allow.

**Gaps:** The hot path's include set is in better shape than the indexes that claim to describe it. Drift is now mostly stale digests, empty spans, and dormant headers, not a compiling Domain-to-Domain include from modeling.

**What would raise the score:** Rebuild the six digests from the current entry bytes; point e001/e002 at `run_owned` or move those calls into `matmul_owned`; span kernel and memory calls; either delete the kernel include from `conn_planner_backend.hpp` or whitelist it and stop publishing it to planner.

record_001: 0.70. record_007 self-score: 0.94. Independent delta vs record_001: +0.13. Delta vs the self-score: -0.11, because "sibling `.rg` honesty" does not cover digest drift or the untouched connector.

### E.2 Draft Iteration Autonomy -- **0.88**

**Definition:** Ability of `A_draft` to iterate census, `.rg`, `.trg`, `impl/`, and `test/` under Pixi without setting `AUTHORIZED` or using the host toolchain as SSOT.

**Evidence:**

- The whole wedge is still DRAFT/PENDING after several code passes.
- Pixi `pixi run` executed the 8 gtests from the treatment root.
- Root Pixi and CMake hubs still delegate at the packaging plane.
- Later passes added a workflow and a pair-scan script without forging a freeze.

**Gaps:** The workflow is uncommitted. Pair-scan does not see digest drift, so the local loop can stay green while handoff indexes rot. There is no negative compile test in the loop.

**What would raise the score:** Make pair-scan compare `source_digest` to the entry file, and fail the Pixi job on mismatch.

record_001: 0.85. record_007 self-score: 0.90. Independent: 0.88. The iteration loop is real; the self-score's last two hundredths assumed the indexes were already handoff-clean.

### E.3 Boundary Trip Precision -- **0.74**

**Definition:** How reliably an illegal Domain-to-Domain include, a missing connector, or an SSOT misuse fails closed instead of compiling.

**Evidence:**

- O2 is a real `FATAL_ERROR` for the five modeling patterns that record_001 and record_006 cared about. That is a large step up from "comments only".
- Include directories are the repo root on every target, so the compiler accepts any quoted include that O2 does not read.
- O2 does not scan `impl/connectors/**`. The D.3 header is invisible to it.
- `cytnx_conn_memory_backend` still aggregates memory and kernel. It is unused, so it does not fail a build and it does not protect one.

**Gaps:** The tripwire is a string search over one directory. A connector header can re-introduce Domain AST without failing configure.

**What would raise the score:** Scan connector headers for `impl/<other-domain>/`, or give connector targets `PRIVATE` include paths that do not publish the repo root to consumers. A one-file negative configure test that includes `conn_planner_backend.hpp` from a modeling source would lock the current rule in.

record_001: 0.40. record_007 self-score: 0.90. Independent: 0.74. O2 is worth most of the gain. It is not a compiler-closed wall, so 0.90 overstates it.

### E.4 Mirror and Dummy Compliance -- **0.82**

**Definition:** 3-mirror path isomorphism, candid DUMMY notes for pure sites, and real tests where executable DOMAIN_CORE or ADAPTER logic exists.

**Evidence:**

- 54/54 site dirs exist under `proto/`, `impl/`, and `test/`.
- The Matmul gtest is real and was re-run.
- `test/e2e/matmul_pixi_trace.sh` is a thin re-invocation of that same binary, not a separate cross-plane oracle.
- Pure SSOT and packaging sites have DUMMY mirrors, which the law allows.

**Gaps:** Ten sites with a `.cpp` body have only `DUMMY.md`. Sec. 1.2.2 says a DUMMY note must not stand in for executable DOMAIN_CORE or ADAPTER logic. Indirect coverage through Matmul is real behavior coverage and is not a per-site test. Several DUMMY files are a single unlabeled line.

**What would raise the score:** One direct test for `kernel_dense_blas` or `memory_layout_compose`, and a DUMMY note that states why the remaining pure PORT sites stay DUMMY.

record_001: 0.80. record_007 self-score: 0.88. Independent: 0.82. Mirrors are complete. The self-score treats DUMMY-on-executable as unchanged and fine.

### E.5 Skill Dispatch and Schema Hit Rate -- **0.80**

**Definition:** Whether contracts use the Part 3 tables and closed enums without unregistered keys, and whether those tables match the tree.

**Evidence:**

- `root_space_bind.prg` is a SPACE_PRG with `[[planes]]`, `[[cross_plane_connectors]]`, `[[ssot_bindings]]`, and `[[root_entry_hubs]]`. Six connector planes use `plane_class = "CONNECTOR"` and `plane_id = "@P_conn_..."`.
- Site roles stay inside `{DOMAIN_CORE, PORT, ADAPTER}`.
- Pair-scan orphans are 0. No `PENDING_IMPL` remains.
- Live connector `.rg` files do list the Domain header the `.cpp` includes, the SSOT headers, and the public symbol (`adapt_forward_cold`, `adapt_forward_hot`).

**Gaps:**

- SSOT `[[intra_plane_edges]]` is empty while headers cross-include.
- Stub connector and several domain `.rg` interface names (`apply`, `dispatch`) do not match the headers.
- `CROSS_PLANE_CONNECTOR` plus the connector's own `bond_id` is used to bless a Domain include from inside the connector.
- Six digests and the Matmul caller symbols fail the `.trg` "entry bytes and line spans" rule. Empty `[[edges]]` on a live `.cpp` is still the bootstrap shape, not a finished index.

**What would raise the score:** Fill SSOT PORT rows for the schema includes, add the three missing connector SSOT bindings, and rebuild spans only where a call exists.

record_001: 0.75. record_007 self-score: 0.94. Independent: 0.80. The schema shape is right. Hit rate on the live non-modeling planes is still the old mint.

### E.6 Tier 0 Audit and Reopen Friction -- **0.85**

**Definition:** Clarity of DRAFT vs AUTHORIZED, whether a human can review `.prg` / `.rg` without trusting `.trg`, and whether a freeze now would be honest.

**Evidence:**

- No forged `AUTHORIZED` and no non-PENDING `human_audit`.
- `docs/refactoring/slice2_tier0_freeze_checklist_v1.md` exists and still says the human sets the stamp.
- Experiment records 001-007 were left untouched.
- A human reading the Matmul `.rg` sees the two connector bonds and does not see a memory import. That part of the surface is reviewable.

**Gaps:** A freeze today would stamp digests that do not match the six edited entries, an SSOT plane whose edges do not match its includes, and a planner whitelist that points at a kernel-including header. Reopen granularity has not been exercised because nothing is frozen. Self-check record_007 stating "None for R1" makes the human's job harder, not easier: the dormant header is easy to miss if the previous record is treated as the residual list.

**What would raise the score:** Rebuild digests and either fix or explicitly list D.3 before any `AUTHORIZED` request. Keep that request for Tier 0.

record_001: 0.80. record_007 self-score: 0.90. Independent: 0.85. The RBAC wall held. The freeze packet is not clean enough to score 0.90.

### Score summary

| Metric | record_001 | record_007 self | **record_008** |
|--------|----------:|----------------:|---------------:|
| Contract-to-Impl Drift | 0.70 | 0.94 | **0.83** |
| Draft Iteration Autonomy | 0.85 | 0.90 | **0.88** |
| Boundary Trip Precision | 0.40 | 0.90 | **0.74** |
| Mirror and Dummy Compliance | 0.80 | 0.88 | **0.82** |
| Skill Dispatch and Schema Hit Rate | 0.75 | 0.94 | **0.80** |
| Tier 0 Audit and Reopen Friction | 0.80 | 0.90 | **0.85** |

---

## F. Closing

### Verdict

The Slice-2 wedge is a viable DRAFT Matmul path. Packaging stays on Pixi. Modeling no longer includes `memory_layout`. The two connectors modeling actually includes are opaque at the header. The Pixi gtest binary for this tree passed **8/8**. No agent authorization stamp is present.

It is not a clean freeze packet, and it is not "R1 none" for the whole tree.

### Severity

**P0 (active macroscopic Domain-to-Domain include, or RBAC escalation):** none on this tree. The record_001 modeling-to-memory include is closed. `AUTHORIZED` was not forged.

**P1 (contract dishonesty or a latent transmit of Domain AST):**

1. `conn_planner_backend/protocol_adapt_forward.hpp` includes and calls kernel Domain code. The `.rg` bans that import and does not list it. Planner's `.rg` whitelists the header; planner's `.cpp` does not include it yet.
2. Six `source_digest` values do not match the entry file, including the Matmul header and both opaque connector headers.
3. SSOT has no intra-plane edges, hosts `buffer_from_lease`, and stores `shared_ptr` keep-alive under a VALUE_COPY / no-function-body contract.
4. Live kernel and memory `.cpp` files have empty `.trg` edge lists, and the Matmul index mis-labels `run_owned` lines as `matmul_owned`.
5. `@P_conn_planner_backend`, `@P_conn_memory_backend`, and `@P_conn_packaging_backend` include SSOT with no connector-level `[[ssot_bindings]]` row.
6. Ten executable sites have only `DUMMY.md`.

**P2 (dead surface, naming lag, thin process residue):**

- Unused `cytnx_conn_memory_backend` INTERFACE linking memory and kernel together.
- `cytnx_conn_planner_memory` PUBLIC-links memory; planner's PRIVATE edge contains it today.
- `conn_packaging_backend` header includes a packaging type the `.rg` does not name. CMake, not that header, performs the vendor link.
- Stub interface names (`apply`, `dispatch`) on sites the Matmul TU does not call.
- Root `pixi.lock` is an empty unregistered lock. `docs/` and `tools/` sit outside `proto|impl|test` by experiment convention.
- The CI workflow is registered and Pixi-scoped, and it contains install/build/test steps rather than a one-line delegate.
- O2 cannot see D.3.

### Logic lock vs privilege

There is no algorithmic lock. Cold plan, zero-extent return, and hot execute are reachable; the eight tests cover them.

The lock that does exist is procedural. O2 plus a self-check that only restates O2 can certify `impl/modeling/` and leave a kernel call inside another connector header. SSOT's written law (inert, no function body, value copy) cannot be satisfied by the current `ColdPlanResult` without a contract edit. That blocks an honest `AUTHORIZED` stamp. It does not block DRAFT iteration.

Privilege: link and include surfaces are wider than the Matmul TU uses (`PUBLIC` repo-root includes, `PUBLIC` memory on `cytnx_conn_planner_memory`, the unused memory+kernel INTERFACE, the planner whitelist of a poisoned header). None of those currently give modeling a memory or kernel AST include. None of them change `state` or `human_audit`.

### Not done in this record

No repair. A later knife, if Tier 0 wants one, is still DRAFT work: fix or quarantine `conn_planner_backend.hpp`, rebuild the six digests and the mis-aimed Matmul spans, and register SSOT internal edges before anyone asks for `AUTHORIZED`.
