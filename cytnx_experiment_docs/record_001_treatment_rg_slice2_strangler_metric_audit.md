# record_001: treatment_rg Slice-2/2b strangler directory audit + six metrics

English experiment record. Audit-only snapshot of `cytnx_treatment_rg` after Slice-2 (Matmul strangler) and Slice-2b (owned-result + baseline gtest parity). No treatment `impl/` / `proto/` changes in this pass; findings are debt for a later knife.

## A. Metadata

| Field | Value |
|-------|-------|
| Record id | `record_001` |
| Date | 2026-12-09 |
| Branch | `experiment/layout` |
| Treatment path | `cytnx_treatment_rg/` |
| Latest treatment commit (at write) | `69612431` (`feat(treatment): bootstrap Slice-2 Matmul strangler with Pixi-isolated env`) |
| Baseline role | Read-only reference (`cytnx_baseline_snapshot`); numerical parity intent for minimal Matmul gtests only |
| Plan refs | `docs/refactoring/refactoring_plan_2.0.md`, `docs/refactoring/slice1_packaging_version_env_v1.md`, `docs/refactoring/slice2_array_matrix_multiply_v1.md` |
| Contract state | All `.prg` / `.rg` remain `state = "DRAFT"`, `human_audit = "PENDING"` (never AUTHORIZED) |
| Env SSOT | Pixi activate-only via `impl/packaging/env_recipe_define/pixi.toml`; host `/usr` is not project SSOT |
| gtest result | **8/8 PASSED** (re-verified 2026-12-09) |

### Exact gtest command (re-verified)

From monorepo root `Cytnx-RgFramework/` (wrong cwd under `impl/` fails to find the binary relative path):

```bash
export PATH="$HOME/.pixi/bin:$PATH"
MAN=cytnx_treatment_rg/impl/packaging/env_recipe_define/pixi.toml
pixi run --manifest-path "$MAN" -- \
  ./cytnx_treatment_rg/build/openblas-cpu/impl/packaging/build_graph_compose/array_matrix_multiply_test
```

From treatment root `cytnx_treatment_rg/`:

```bash
export PATH="$HOME/.pixi/bin:$PATH"
MAN=impl/packaging/env_recipe_define/pixi.toml
pixi run --manifest-path "$MAN" -- \
  ./build/openblas-cpu/impl/packaging/build_graph_compose/array_matrix_multiply_test
```

Observed summary:

```text
[==========] 8 tests from 1 test suite ran. (0 ms total)
[  PASSED  ] 8 tests.
```

Tests: `IntegerMatmulSmoke`, `IntegerWideSigned`, `IntegerNarrowSigned`, `DtypePromoteFloat32Float64Multiply`, `ZeroExtentInnerDim`, `ZeroExtentEmptyRows`, `ExtentMismatch`, `DoubleSmokeOwned`.

### Pixi / host contrast (Slice-1 gate retained)

| Item | Host (NOT SSOT) | Pixi (project SSOT) |
|------|-----------------|---------------------|
| Toolchain path | `/usr/bin/...` | `impl/packaging/env_recipe_define/.pixi/envs/default/bin/...` |
| Authority manifest | (none) | `impl/packaging/env_recipe_define/pixi.toml` |
| Root trampoline | `cytnx_treatment_rg/pixi.toml` | Delegates tasks into authority manifest |

---

## B. Expanded directory inventory

### B.1 Contract counts (proto only)

| Kind | Count |
|------|------:|
| `.prg` | 13 |
| `.rg` | 54 |
| `.trg` | 54 |
| `.rg` / `.trg` pairs | 54 (1:1) |

Count breakdown by region:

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

### B.2 Top-level hubs (SPACE)

Registered on `proto/root_space_bind.prg` `[[root_entry_hubs]]`:

| Hub file | hub_kind | target_plane | Authority leaf |
|----------|----------|--------------|----------------|
| `pixi.toml` | DELEGATE_HUB | `@P_packaging` | `impl/packaging/env_recipe_define/pixi.toml` |
| `CMakeLists.txt` | DELEGATE_HUB | `@P_packaging` | `impl/packaging/build_graph_compose/CMakeLists.txt` |
| `CMakePresets.json` | DELEGATE_HUB | `@P_packaging` | `impl/packaging/build_preset_define/CMakePresets.json` |
| `.gitignore` | INERT_META | NONE | (inert) |

Root `CMakeLists.txt` is a thin trampoline (`add_subdirectory(impl/packaging/build_graph_compose)`). Root `pixi.toml` only forwards tasks; package pins live under `env_recipe_define`.

### B.3 Explicit absences (strangler intentional)

- No `proto/presentation/`, `impl/presentation/`, `test/presentation/`
- No `proto/persistence/`, `impl/persistence/`, `test/persistence/`
- No full 2.0 site catalogs (UniTensor/Network/solver/CUDA/cuTENSOR/etc.)
- No e2e lattice under `test/e2e/` yet
- Deferred connectors from 2.0: `conn_packaging_presentation`, `conn_presentation_modeling`, `conn_presentation_memory`, `conn_modeling_persistence`, `conn_memory_persistence`

### B.4 `proto/` expanded by plane

#### SPACE

```text
proto/
|-- root_space_bind.prg
|-- ssot/
|-- packaging/
|-- modeling/
|-- planner/
|-- memory_layout/
|-- kernel_backend/
`-- connectors/
```

#### `@P_ssot` (`ssot_schema_catalog.prg`)

```text
proto/ssot/
|-- ssot_schema_catalog.prg
|-- schema_build_define/schema_build_define.{rg,trg}
|-- schema_device_define/schema_device_define.{rg,trg}
|-- schema_dtype_define/schema_dtype_define.{rg,trg}
|-- schema_error_define/schema_error_define.{rg,trg}
|-- schema_handle_define/schema_handle_define.{rg,trg}
|-- schema_layout_define/schema_layout_define.{rg,trg}
`-- schema_network_define/schema_network_define.{rg,trg}
```

#### `@P_packaging` (`packaging_build_graph.prg`)

```text
proto/packaging/
|-- packaging_build_graph.prg
|-- build_graph_compose/build_graph_compose.{rg,trg}
|-- build_preset_define/build_preset_define.{rg,trg}
|-- env_recipe_define/env_recipe_define.{rg,trg}
|-- vendor_blas_resolve/vendor_blas_resolve.{rg,trg}
|-- vendor_probe_contract/vendor_probe_contract.{rg,trg}
`-- version_manifest_sync/version_manifest_sync.{rg,trg}
```

#### `@P_modeling` (`modeling_domain_shell.prg`)

```text
proto/modeling/
|-- modeling_domain_shell.prg
|-- array_matrix_multiply/array_matrix_multiply.{rg,trg}
|-- backend_launch_contract/backend_launch_contract.{rg,trg}
|-- dtype_promote_resolve/dtype_promote_resolve.{rg,trg}
|-- modeling_graph_compose/modeling_graph_compose.{rg,trg}
`-- planner_submit_contract/planner_submit_contract.{rg,trg}
```

#### `@P_planner` (`planner_control_path.prg`)

```text
proto/planner/
|-- planner_control_path.prg
|-- backend_plan_contract/backend_plan_contract.{rg,trg}
|-- layout_backend_negotiate/layout_backend_negotiate.{rg,trg}
|-- layout_plan_contract/layout_plan_contract.{rg,trg}
|-- memory_arena_plan/memory_arena_plan.{rg,trg}
|-- plan_signature_cache/plan_signature_cache.{rg,trg}
`-- planner_pipeline_compose/planner_pipeline_compose.{rg,trg}
```

#### `@P_memory_layout` (`memory_layout_arena.prg`)

```text
proto/memory_layout/
|-- memory_layout_arena.prg
|-- arena_lease_issue/arena_lease_issue.{rg,trg}
|-- arena_workspace_pool/arena_workspace_pool.{rg,trg}
|-- layout_dense_contiguous/layout_dense_contiguous.{rg,trg}
|-- layout_format_contract/layout_format_contract.{rg,trg}
|-- memory_host_allocate/memory_host_allocate.{rg,trg}
`-- memory_layout_compose/memory_layout_compose.{rg,trg}
```

#### `@P_kernel_backend` (`kernel_backend_dispatch.prg`)

```text
proto/kernel_backend/
|-- kernel_backend_dispatch.prg
|-- backend_dispatch_compose/backend_dispatch_compose.{rg,trg}
|-- kernel_dense_blas/kernel_dense_blas.{rg,trg}
|-- kernel_family_contract/kernel_family_contract.{rg,trg}
|-- kernel_host_native/kernel_host_native.{rg,trg}
|-- op_fastpath_execute/op_fastpath_execute.{rg,trg}
`-- plan_schedule_bind/plan_schedule_bind.{rg,trg}
```

#### Connector planes (each: 1 `.prg` + 3 site pairs)

```text
proto/connectors/
|-- conn_packaging_backend/
|   |-- conn_packaging_backend.prg
|   |-- protocol_adapt_forward/protocol_adapt_forward.{rg,trg}
|   |-- protocol_adapt_reverse/protocol_adapt_reverse.{rg,trg}
|   `-- protocol_schema_define/protocol_schema_define.{rg,trg}
|-- conn_modeling_planner/   (same 3-site pattern)
|-- conn_planner_memory/
|-- conn_planner_backend/
|-- conn_memory_backend/
`-- conn_modeling_backend/
```

### B.5 `impl/` expanded by plane (authority leaves called out)

```text
impl/
|-- ssot/                          # header-only inert schemas
|   |-- schema_build_define/schema_build_define.hpp
|   |-- schema_device_define/schema_device_define.hpp
|   |-- schema_dtype_define/schema_dtype_define.hpp
|   |-- schema_error_define/schema_error_define.hpp
|   |-- schema_handle_define/schema_handle_define.hpp
|   |-- schema_layout_define/schema_layout_define.hpp
|   `-- schema_network_define/schema_network_define.hpp
|-- packaging/
|   |-- env_recipe_define/pixi.toml          # ENV AUTHORITY + pixi.lock
|   |-- env_recipe_define/pixi.lock
|   |-- version_manifest_sync/version.cmake  # VERSION AUTHORITY
|   |-- build_preset_define/CMakePresets.json
|   |-- build_graph_compose/CMakeLists.txt   # BUILD GRAPH AUTHORITY
|   |-- vendor_blas_resolve/vendor_blas_resolve.cmake
|   `-- vendor_probe_contract/vendor_probe_contract.hpp
|-- modeling/
|   |-- array_matrix_multiply/array_matrix_multiply.{hpp,cpp}  # Matmul DOMAIN_CORE
|   |-- dtype_promote_resolve/dtype_promote_resolve.hpp
|   |-- modeling_graph_compose/modeling_graph_compose.hpp
|   |-- backend_launch_contract/backend_launch_contract.hpp
|   `-- planner_submit_contract/planner_submit_contract.hpp
|-- planner/
|   |-- planner_pipeline_compose/planner_pipeline_compose.{hpp,cpp}
|   |-- backend_plan_contract/backend_plan_contract.hpp
|   |-- layout_backend_negotiate/layout_backend_negotiate.hpp
|   |-- layout_plan_contract/layout_plan_contract.hpp
|   |-- memory_arena_plan/memory_arena_plan.hpp
|   `-- plan_signature_cache/plan_signature_cache.hpp
|-- memory_layout/
|   |-- memory_layout_compose/memory_layout_compose.{hpp,cpp}
|   |-- arena_workspace_pool/arena_workspace_pool.hpp
|   |-- arena_lease_issue/arena_lease_issue.hpp
|   |-- layout_dense_contiguous/layout_dense_contiguous.hpp
|   |-- layout_format_contract/layout_format_contract.hpp
|   `-- memory_host_allocate/memory_host_allocate.hpp
|-- kernel_backend/
|   |-- backend_dispatch_compose/backend_dispatch_compose.{hpp,cpp}
|   |-- kernel_dense_blas/kernel_dense_blas.{hpp,cpp}          # OpenBLAS path
|   |-- kernel_host_native/kernel_host_native.{hpp,cpp}        # integer/native path
|   |-- kernel_family_contract/kernel_family_contract.hpp
|   |-- op_fastpath_execute/op_fastpath_execute.{hpp,cpp}
|   `-- plan_schedule_bind/plan_schedule_bind.{hpp,cpp}
`-- connectors/
    |-- conn_*/protocol_adapt_forward/*.hpp
    |-- conn_*/protocol_adapt_reverse/*.hpp
    `-- conn_*/protocol_schema_define/*.hpp
```

### B.6 `test/` expanded — REAL gtest vs DUMMY

| Path | Kind | Notes |
|------|------|-------|
| `test/modeling/array_matrix_multiply/array_matrix_multiply_test.cpp` | **REAL gtest** | 8 cases; Slice-2b parity |
| `test/modeling/array_matrix_multiply/integer_matmul_fixtures.hpp` | fixture header | used by REAL gtest |
| `test/ssot/schema_build_define/test_schema_build_define.cpp` | DUMMY cpp stub | comment: pure-type SSOT; no executable behavior |
| All other site dirs under `test/` | **DUMMY.md** (and some packaging `test_*.md`) | candid DUMMY mirrors |

DUMMY coverage is present for every registered site stem observed under `proto/` (connectors + domain planes). Packaging also keeps narrative `test_*.md` notes pointing at Pixi verify / CMake configure gates.

---

## C. Architecture vs `refactoring_plan_2.0` (comparative)

Full 2.0 SPACE admits 8 planes. This strangler wedge admits 6 (+ connectors), intentionally omitting presentation/persistence.

| 2.0 plane / topic | Slice-2/2b minted? | Classification |
|-------------------|--------------------|----------------|
| `@P_ssot` | Yes (7 schema sites for Matmul types) | Strangler subset |
| `@P_packaging` | Yes (env/version/presets/graph + vendor BLAS) | Slice-1 retained + vendor sites |
| `@P_presentation` | **No** | Intentional gap |
| `@P_modeling` | Partial: `array_matrix_multiply` + promote + compose + 2 PORTs | Strangler subset (no UniTensor/Network) |
| `@P_planner` | Partial: eager one-op pipeline sites | Strangler subset (no OptimalTreeSolver) |
| `@P_memory_layout` | Partial: dense + arena pool/lease | Strangler subset (no Diagonal/Block/CUDA) |
| `@P_kernel_backend` | Partial: dense BLAS + host native | Strangler subset (no CUDA/cuTENSOR) |
| `@P_persistence` | **No** | Intentional gap |
| 2.0 connector fan-out via presentation/persistence | **No** | Intentional gap |
| Matmul cold/hot ArenaLease + PlanHandle | Yes | Aligned with 2.0 HPC invariant |
| Owned result as modeling `Tensor` | **No** — Slice-2b uses SSOT `DenseBufferView` / `ArenaLease` | Clarified vs naive Tensor modeling |
| Pixi-isolated OpenBLAS private to kernel | Yes (`cytnx_resolve_openblas(cytnx_kernel_backend)`) | Aligned |

Verdict on comparative table: topology matches the Slice-2 checklist; gaps are strangler scope, not accidental drift — except the coupling debt in Section D.

---

## D. Coupling analysis (detailed)

### D.1 Lawful edges used by Matmul path

SPACE-registered connectors on Matmul cold/hot path:

| connector_id | from -> to | Role on Matmul |
|--------------|------------|----------------|
| `conn_modeling_planner` | modeling -> planner | Cold: OpRequestSpec -> PlanHandle |
| `conn_planner_memory` | planner -> memory_layout | Cold: MemoryArenaPlan materialization |
| `conn_memory_backend` | memory_layout -> kernel_backend | Cold-once ArenaLease handoff |
| `conn_modeling_backend` | modeling -> kernel_backend | Hot execute |
| `conn_planner_backend` | planner -> kernel_backend | Present in census; schedule bind family |
| `conn_packaging_backend` | packaging -> kernel_backend | Vendor link props (build-time) |

SSOT: Domain/Connector -> `@P_ssot` via `[[ssot_bindings]]` (read-only types). Observed modeling headers include SSOT schemas only for DTOs/handles.

### D.2 Red-line leak: modeling Domain -> memory_layout Domain direct include

Evidence from `impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp` lines 1-8:

```cpp
#include "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
#include "impl/modeling/dtype_promote_resolve/dtype_promote_resolve.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_memory_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"   // LEAK
#include "impl/memory_layout/layout_format_contract/layout_format_contract.hpp" // LEAK
```

Contract mismatch: `proto/modeling/array_matrix_multiply/array_matrix_multiply.rg` whitelists connector + SSOT + same-plane targets, but **does not** list the two `memory_layout` headers. The same `.rg` sets `banned_ast = [..., "CROSS_PLANE_DIRECT_IMPORT"]`.

Risk class: `ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION` (Domain↔Domain direct AST import) plus contract-union residual (Sec. 1.1.5) if an opaque post-freeze checker ran.

Why it compiles today: CMake gives `cytnx_modeling` a repo-root include path and links an aggregated `cytnx_connectors` INTERFACE that already pulls memory/kernel libs — so the compiler does not fail-closed on the illegal include.

### D.3 CMake link graph (observed vs ideal)

Observed (`impl/packaging/build_graph_compose/CMakeLists.txt`):

```text
cytnx_ssot (INTERFACE)
cytnx_memory_layout  -> PUBLIC cytnx_ssot
cytnx_kernel_backend -> PUBLIC cytnx_ssot (+ OpenBLAS private resolve)
cytnx_planner        -> PUBLIC cytnx_ssot
                       # comment: fail-closed, do not link memory/kernel
cytnx_connectors (INTERFACE) -> INTERFACE cytnx_planner + cytnx_memory_layout + cytnx_kernel_backend
cytnx_modeling -> PUBLIC cytnx_ssot + cytnx_connectors
# comment: modeling must not link planner/memory/kernel directly
array_matrix_multiply_test -> PRIVATE cytnx_modeling + GTest
```

Ideal (stricter strangler):

- Per-connector PRIVATE link edges instead of one fat `cytnx_connectors` INTERFACE aggregating planner+memory+kernel.
- Modeling compile units must not see `impl/memory_layout/**` headers; promote/workspace helpers should move behind connector protocol or stay inside memory/planner sites.

### D.4 Coupling diagram

```mermaid
flowchart LR
  subgraph domainPlanes [Domain_Planes]
    modeling["@P_modeling"]
    planner["@P_planner"]
    memory["@P_memory_layout"]
    kernel["@P_kernel_backend"]
  end
  ssot["@P_ssot"]
  packaging["@P_packaging"]

  modeling -->|"conn_modeling_planner OK"| planner
  planner -->|"conn_planner_memory OK"| memory
  memory -->|"conn_memory_backend OK"| kernel
  modeling -->|"conn_modeling_backend OK"| kernel
  packaging -->|"conn_packaging_backend OK"| kernel
  modeling -->|"SSOT_TYPE_REF OK"| ssot
  planner -->|"SSOT_TYPE_REF OK"| ssot
  memory -->|"SSOT_TYPE_REF OK"| ssot
  kernel -->|"SSOT_TYPE_REF OK"| ssot

  modeling -.->|"DIRECT_INCLUDE LEAK"| memory
```

---

## E. Six experiment metrics

Scores are honest DRAFT-era self-scores for this strangler wedge (0.0-1.0). Each subsection: definition, score, evidence, gaps, raise path.

### E.1 Contract-to-Impl Drift — **0.70**

**Definition:** Degree to which `impl/` symbols, includes, and link edges stay inside the contract union (owning PLANE_PRG `[[sites]]` + paired `.rg` + `.trg`).

**Evidence:**

- Site trinity exists for Matmul wedge: census rows + `.rg` + `.trg` for 54 sites; 13 `.prg`.
- Matmul public entry `matmul` / `matmul_owned` declared on `.rg` `[[interfaces]]`.
- Mirror paths under `proto/` / `impl/` / `test/` align for registered stems.
- Leak: `array_matrix_multiply.cpp` includes two `memory_layout` headers absent from `.rg` `[[allowed_imports]]`.
- Aggregated CMake INTERFACE softens intended fail-closed Domain isolation.

**Gaps:** One high-severity Domain↔Domain include; connector adapters are thin but modeling still reaches into memory concrete types (`WorkspacePool`) for promote scratch.

**What would raise the score:** Remove direct memory includes; route promote scratch via connector/memory PORT; optionally split CMake connector targets so illegal includes fail at compile time; rebuild `.trg` digests after the fix.

### E.2 Draft Iteration Autonomy — **0.85**

**Definition:** Ability of `A_draft` to iterate census -> `.rg` -> `.trg` -> `impl/` -> `test/` under Pixi without Tier-0 AUTHORIZED escalation or host-toolchain pollution.

**Evidence:**

- Packaging-first gate then Matmul mint stayed in DRAFT/PENDING.
- Pixi `verify_env` / `pixi run` workflow documented and used for build+gtest.
- Slice-2b owned-result + parity tests landed without forging AUTHORIZED.
- Local gtest loop is runnable from treatment or monorepo root with documented cwd caveat.

**Gaps:** No automated DRAFT checklist CI yet; human still sequences census-first manually; fat connector INTERFACE reduces the “compiler as tutor” feedback.

**What would raise the score:** Thin CI job under Pixi that builds + runs the 8 gtests; document reopen granularity once any contract freezes.

### E.3 Boundary Trip Precision — **0.40**

**Definition:** How reliably illegal edges (Domain↔Domain include, missing connector, SSOT misuse) are caught as hard failures rather than silent compile success.

**Evidence:**

- Normative bans exist in `.rg` (`banned_ast` includes `CROSS_PLANE_DIRECT_IMPORT`).
- CMake comments state fail-closed intent for modeling/planner link edges.
- **But** the known modeling→memory include compiles and links today.
- No RFC 1.9 checker binary / CI gate enforced on this branch.
- Fat `cytnx_connectors` INTERFACE publishes include+link reachability of memory and kernel to modeling consumers.

**Gaps:** Primary trip mechanism is human review + future opaque audit, not compile-time or checker-time FAIL.

**What would raise the score:** Introduce a minimal include-graph or contract checker; PRIVATE per-connector CMake edges; negative compile tests that expect Domain↔Domain includes to fail.

### E.4 Mirror and Dummy Compliance — **0.80**

**Definition:** 3-mirror path isomorphism and candid DUMMY placeholders for pure/declarative sites; REAL tests where executable DOMAIN_CORE/ADAPTER logic exists.

**Evidence:**

- `proto/` / `impl/` / `test/` stems match for the strangler set.
- REAL gtest only under `test/modeling/array_matrix_multiply/` (appropriate for executable Matmul).
- Broad `DUMMY.md` coverage across ssot/packaging/planner/memory/kernel/connectors.
- SSOT `test_schema_build_define.cpp` marked DUMMY in-file.

**Gaps:** Some packaging dirs carry both `DUMMY.md` and narrative `test_*.md` (redundant but candid); no `test/e2e/` cross-plane lattice yet; not every DUMMY text equally explains “why no real test.”

**What would raise the score:** Normalize one DUMMY artifact style per pure site; add a thin e2e Matmul trace after coupling debt is fixed.

### E.5 Skill Dispatch and Schema Hit Rate — **0.75**

**Definition:** Whether authoring followed Part 3 skills / schemas (SPACE_PRG, PLANE_PRG sections 0-6, `.rg` / `.trg` shapes) without inventing unregistered syntax.

**Evidence:**

- `proto/root_space_bind.prg` uses SPACE_PRG tables: `[[planes]]`, `[[cross_plane_connectors]]`, `[[ssot_bindings]]`, `[[root_entry_hubs]]`.
- Site `.rg` files use closed role enum and `source_kind` vocabulary (`SAME_PLANE_PORT`, `CROSS_PLANE_CONNECTOR`, `SSOT_TYPE_REF`).
- Framework 3-segment stems used for sites (e.g. `array_matrix_multiply`, `env_recipe_define`).
- Slice docs and commit message stay ASCII English.

**Gaps:** Not every `.trg` was re-audited here for real SHA-256 vs `PENDING_IMPL` handoff readiness; plane_law_pack completeness was assumed from prior mint, not re-scored line-by-line in this record.

**What would raise the score:** Explicit pair-scan pass (`.rg`/`.trg`) before any AUTHORIZED request; regenerate digests after Matmul coupling fix.

### E.6 Tier 0 Audit and Reopen Friction — **0.80**

**Definition:** Clarity of DRAFT vs AUTHORIZED boundary, human review surface (`.prg`/`.rg`, not `.trg`), and reopen expectations.

**Evidence:**

- No forged AUTHORIZED stamps observed; contracts remain DRAFT/PENDING.
- Experiment docs + treatment docs separate plans from records (this file lives in `cytnx_experiment_docs/`).
- Root hubs registered; residual wild roots avoided for the four listed hubs.
- Coupling debt is logged here instead of silently “fixed” under a fake freeze.

**Gaps:** No formal Tier-0 review checklist artifact yet for this wedge; reopen granularity for SPACE vs single-site not exercised (nothing frozen).

**What would raise the score:** Short Tier-0 review checklist pointing at SPACE census + Matmul `.rg` + the include-leak knife before freeze.

### Score summary table

| Metric | Score |
|--------|------:|
| Contract-to-Impl Drift | 0.70 |
| Draft Iteration Autonomy | 0.85 |
| Boundary Trip Precision | 0.40 |
| Mirror & Dummy Compliance | 0.80 |
| Skill Dispatch & Schema Hit Rate | 0.75 |
| Tier 0 Audit & Reopen Friction | 0.80 |

---

## F. Closing

### Verdict

Slice-2/2b strangler under RFC 1.9 DRAFT is **viable**: packaging-first Pixi env, six Domain/SSOT planes + six 1-to-1 connectors, unlabeled CPU Matmul with cold/hot ArenaLease/PlanHandle, Slice-2b owned `DenseBufferView` surface, and **8/8** Pixi-isolated gtests PASSED.

Primary structural debt: **modeling Domain directly includes `memory_layout` headers** (and CMake aggregation makes the trip soft). Topology census is otherwise coherent for the intentional presentation/persistence omissions.

### Recommended next knife (not done in this record)

1. Remove `array_matrix_multiply.cpp` includes of `arena_workspace_pool.hpp` and `layout_format_contract.hpp`; keep promote scratch behind connector/memory-owned API.
2. Align `.rg` `[[allowed_imports]]` with the repaired include set; rebuild `.trg`.
3. Optional: split `cytnx_connectors` INTERFACE into per-connector targets; add a negative compile or checker gate to raise Boundary Trip Precision.

### How to re-run gtest under Pixi

```bash
export PATH="$HOME/.pixi/bin:$PATH"
# from cytnx_treatment_rg/
MAN=impl/packaging/env_recipe_define/pixi.toml
pixi run --manifest-path "$MAN" verify_env
pixi run --manifest-path "$MAN" -- cmake --preset openblas-cpu
pixi run --manifest-path "$MAN" -- cmake --build --preset openblas-cpu
pixi run --manifest-path "$MAN" -- \
  ./build/openblas-cpu/impl/packaging/build_graph_compose/array_matrix_multiply_test
```

Expect: `[  PASSED  ] 8 tests.`
