# record_003: treatment_rg Slice-2/2b strangler metric audit (current version)

English experiment record. Audit-only snapshot of `cytnx_treatment_rg` **current** tree after process/docs follow-up (remediation classification, itemized compliant playbook, `record_002` handoff). Same measurement standard as [`record_001_treatment_rg_slice2_strangler_metric_audit.md`](record_001_treatment_rg_slice2_strangler_metric_audit.md).

**Immutability:** This is a **new** consecutive record. It does **not** rewrite `record_001` or `record_002`.

**Code knife status:** P0 modeling→memory leak is **still present** in `impl/`. Treatment playbooks prescribe the fix; they are not execution.

## A. Metadata

| Field | Value |
|-------|-------|
| Record id | `record_003` |
| Date | 2026-12-09 |
| Prior records | [`record_001`](record_001_treatment_rg_slice2_strangler_metric_audit.md) (baseline audit), [`record_002`](record_002_treatment_rg_slice2_audit_remediation_handoff.md) (remediation handoff) |
| Branch | `experiment/layout` |
| Treatment path | `cytnx_treatment_rg/` |
| Latest treatment bootstrap commit | `69612431` (`feat(treatment): bootstrap Slice-2 Matmul strangler with Pixi-isolated env`) |
| Baseline role | Read-only reference (`cytnx_baseline_snapshot`); numerical parity intent for minimal Matmul gtests only |
| Plan refs | `docs/refactoring/refactoring_plan_2.0.md`, `slice1_packaging_version_env_v1.md`, `slice2_array_matrix_multiply_v1.md`, **`slice2_audit_remediation_v1.md`**, **`slice2_itemized_compliant_fix_v1.md`** |
| Contract state | All `.prg` / `.rg` remain `state = "DRAFT"`, `human_audit = "PENDING"` (never AUTHORIZED) |
| Env SSOT | Pixi activate-only via `impl/packaging/env_recipe_define/pixi.toml`; host `/usr` is not project SSOT |
| gtest result | **8/8 PASSED** (re-verified 2026-12-09 for this record) |
| Delta vs record_001 (code) | Contract counts and Matmul leak **unchanged** |
| Delta vs record_001 (process) | P0/P1/P2 classified; JIT itemized playbook exists; immutable-record discipline demonstrated |

### Exact gtest command (re-verified)

From treatment root `cytnx_treatment_rg/`:

```bash
export PATH="$HOME/.pixi/bin:$PATH"
MAN=impl/packaging/env_recipe_define/pixi.toml
pixi run --manifest-path "$MAN" -- \
  ./build/openblas-cpu/impl/packaging/build_graph_compose/array_matrix_multiply_test
```

From monorepo root `Cytnx-RgFramework/`:

```bash
export PATH="$HOME/.pixi/bin:$PATH"
MAN=cytnx_treatment_rg/impl/packaging/env_recipe_define/pixi.toml
pixi run --manifest-path "$MAN" -- \
  ./cytnx_treatment_rg/build/openblas-cpu/impl/packaging/build_graph_compose/array_matrix_multiply_test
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

Same as `record_001`. Breakdown:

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

### B.3 Explicit absences (strangler intentional)

- No `proto/presentation/`, `impl/presentation/`, `test/presentation/`
- No `proto/persistence/`, `impl/persistence/`, `test/persistence/`
- No full 2.0 site catalogs (UniTensor/Network/solver/CUDA/cuTENSOR/etc.)
- No e2e lattice under `test/e2e/` yet
- Deferred connectors from 2.0: `conn_packaging_presentation`, `conn_presentation_modeling`, `conn_presentation_memory`, `conn_modeling_persistence`, `conn_memory_persistence`

### B.4 Docs delta (not proto census)

Present under treatment `docs/refactoring/` beyond Slice-2 mint checklist:

```text
docs/refactoring/
|-- slice2_array_matrix_multiply_v1.md
|-- slice2_audit_remediation_v1.md          # NEW since record_001
`-- slice2_itemized_compliant_fix_v1.md  # NEW since record_001
```

These are **plans**, not SPACE planes. They do not change `.prg`/`.rg`/`.trg` counts.

### B.5 `proto/` expanded by plane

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

### B.6 `impl/` expanded by plane (authority leaves)

```text
impl/
|-- ssot/                          # header-only inert schemas (7)
|-- packaging/
|   |-- env_recipe_define/pixi.toml + pixi.lock
|   |-- version_manifest_sync/version.cmake
|   |-- build_preset_define/CMakePresets.json
|   |-- build_graph_compose/CMakeLists.txt
|   |-- vendor_blas_resolve/vendor_blas_resolve.cmake
|   `-- vendor_probe_contract/vendor_probe_contract.hpp
|-- modeling/
|   |-- array_matrix_multiply/array_matrix_multiply.{hpp,cpp}  # LEAK still here
|   |-- dtype_promote_resolve/dtype_promote_resolve.hpp
|   |-- modeling_graph_compose/modeling_graph_compose.hpp
|   |-- backend_launch_contract/backend_launch_contract.hpp
|   `-- planner_submit_contract/planner_submit_contract.hpp
|-- planner/   (pipeline compose .cpp + plan contract headers)
|-- memory_layout/  (compose .cpp + arena/layout headers)
|-- kernel_backend/ (BLAS + host native + dispatch .cpp)
`-- connectors/     (header-only adapters; no opaque .cpp yet)
```

Observed file counts (approx.): `impl/` 63 files; `test/` 60 files (excluding VCS ignore noise).

### B.7 `test/` — REAL gtest vs DUMMY

| Path | Kind | Notes |
|------|------|-------|
| `test/modeling/array_matrix_multiply/array_matrix_multiply_test.cpp` | **REAL gtest** | 8 cases; Slice-2b parity |
| `test/modeling/array_matrix_multiply/integer_matmul_fixtures.hpp` | fixture header | used by REAL gtest |
| `test/ssot/schema_build_define/test_schema_build_define.cpp` | DUMMY cpp stub | pure-type SSOT |
| All other site dirs under `test/` | **DUMMY.md** (and some packaging `test_*.md`) | candid DUMMY mirrors |

No `test/e2e/` yet (playbook O5 deferred).

---

## C. Architecture vs `refactoring_plan_2.0` (comparative)

| 2.0 plane / topic | Current minted? | Classification |
|-------------------|-----------------|----------------|
| `@P_ssot` | Yes (7 schema sites) | Strangler subset |
| `@P_packaging` | Yes | Slice-1 + vendor |
| `@P_presentation` | **No** | Intentional gap |
| `@P_modeling` | Partial Matmul wedge | Strangler subset |
| `@P_planner` | Partial eager one-op | Strangler subset |
| `@P_memory_layout` | Partial dense + arena | Strangler subset |
| `@P_kernel_backend` | Partial BLAS + native | Strangler subset |
| `@P_persistence` | **No** | Intentional gap |
| Cold/hot ArenaLease + PlanHandle | Yes | Aligned |
| Owned result as modeling `Tensor` | **No** — SSOT `DenseBufferView` | Aligned with Slice-2b |
| Process: classified remediation + JIT playbook | Yes (docs only) | Not a plane mint |

Verdict: topology unchanged vs `record_001`; new docs do not close coupling debt.

---

## D. Coupling analysis (detailed)

### D.1 Lawful edges (Matmul path)

| connector_id | from -> to | Role |
|--------------|------------|------|
| `conn_modeling_planner` | modeling -> planner | Cold plan |
| `conn_planner_memory` | planner -> memory_layout | Arena materialize |
| `conn_memory_backend` | memory_layout -> kernel_backend | Lease handoff |
| `conn_modeling_backend` | modeling -> kernel_backend | Hot execute |
| `conn_planner_backend` | planner -> kernel_backend | Schedule family |
| `conn_packaging_backend` | packaging -> kernel_backend | Vendor link |

SSOT via `[[ssot_bindings]]` remains lawful.

### D.2 Red-line leak — STILL OPEN

Evidence re-verified from `impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp`:

```cpp
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_memory_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp"   // LEAK
#include "impl/memory_layout/layout_format_contract/layout_format_contract.hpp" // LEAK
```

Also: `memory::WorkspacePool` constructed in modeling (`std::make_shared<memory::WorkspacePool>()` ~L70) and `pool.acquire` for promote scratch.

Contract mismatch unchanged: `array_matrix_multiply.rg` does not whitelist those memory paths; `banned_ast` includes `CROSS_PLANE_DIRECT_IMPORT`.

FATAL class if audited: `ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION` + Sec. 1.1.5 residual.

### D.3 CMake link graph (unchanged enabler)

```text
cytnx_connectors (INTERFACE) -> cytnx_planner + cytnx_memory_layout + cytnx_kernel_backend
cytnx_modeling -> PUBLIC cytnx_ssot + cytnx_connectors
```

Fat INTERFACE still softens fail-closed intent (playbook L5 / O1).

### D.4 Delta since record_001 (process, not impl)

| Item | Status |
|------|--------|
| Debt classified P0/P1/P2 | Yes — `slice2_audit_remediation_v1.md` |
| Itemized compliant playbook + JIT CODE-PASS todos | Yes — `slice2_itemized_compliant_fix_v1.md` |
| Locked fix shape | Opaque `conn_planner_memory` `.hpp` + `.cpp`; do not legalize leak on modeling `.rg` |
| Opaque connector `.cpp` minted | **No** |
| Modeling includes removed | **No** |
| Checker / negative compile (O2) | **No** |

### D.5 Coupling diagram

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

  modeling -.->|"DIRECT_INCLUDE LEAK still open"| memory
```

---

## E. Six experiment metrics (current) + delta vs record_001

### E.1 Contract-to-Impl Drift — **0.70** (delta 0.00)

**Definition:** `impl/` symbols/includes/links inside contract union.

**Evidence:** Trinity still present (13/54/54); Matmul interfaces declared; **leak includes still outside modeling whitelist**.

**Gaps:** Same as record_001 — Domain↔Domain include + `WorkspacePool` ownership in modeling.

**Raise:** Execute itemized playbook P0 (V1–C4).

### E.2 Draft Iteration Autonomy — **0.88** (delta +0.03)

**Definition:** Iterate census→`.rg`→`.trg`→impl→test under Pixi without AUTHORIZED escalation.

**Evidence:** Pixi gtest loop still works (8/8); itemized JIT playbook sequences future CODE-PASS; DRAFT/PENDING preserved.

**Gaps:** No CI (O3); knife not yet run.

**Raise:** O3 thin Pixi CI; complete P0 CODE-PASS once.

### E.3 Boundary Trip Precision — **0.40** (delta 0.00)

**Definition:** Illegal edges fail hard.

**Evidence:** Leak still compiles and links; no O2 gate; fat `cytnx_connectors` remains.

**Gaps:** Unchanged vs record_001.

**Raise:** P0 opaque headers + O1/O2.

### E.4 Mirror and Dummy Compliance — **0.80** (delta 0.00)

**Definition:** 3-mirror isomorphism; candid DUMMY; REAL tests for executable logic.

**Evidence:** Mirrors intact; REAL gtest only on Matmul; DUMMY elsewhere; no e2e.

**Gaps:** Dual packaging DUMMY/`test_*.md` (O4); no e2e (O5).

**Raise:** O4/O5 after P0.

### E.5 Skill Dispatch and Schema Hit Rate — **0.85** (delta +0.10)

**Definition:** Part 3 skills / schemas used without inventing syntax.

**Evidence:** Remediation + itemized playbook mandate `[JIT] Load` of `rg-shared-gate-and-lawpack`, `rg-prg-paradigm`, `rg-rg-paradigm`, `rg-trg-paradigm` before contract-shaped CODE-PASS; census-first order documented.

**Gaps:** Skills not yet applied to close the leak (docs ≠ code); connector `.rg` still under-declares memory includes used by adapter headers.

**Raise:** Run CODE-PASS with JIT gate; honesty-fix connector `.rg` (C1).

### E.6 Tier 0 Audit and Reopen Friction — **0.85** (delta +0.05)

**Definition:** Clear DRAFT vs AUTHORIZED; human review surface; reopen expectations.

**Evidence:** No forged AUTHORIZED; closed audits not rewritten (`record_001` restored after mistaken link; follow-ups = `record_002`/`record_003`); playbook O7 freeze checklist path documented.

**Gaps:** O7 checklist file not yet authored as separate doc; nothing frozen.

**Raise:** Author O7 checklist; keep immutable-record discipline.

### Score summary

| Metric | record_001 | record_003 | Delta |
|--------|----------:|----------:|------:|
| Contract-to-Impl Drift | 0.70 | 0.70 | 0.00 |
| Draft Iteration Autonomy | 0.85 | 0.88 | +0.03 |
| Boundary Trip Precision | 0.40 | 0.40 | 0.00 |
| Mirror & Dummy Compliance | 0.80 | 0.80 | 0.00 |
| Skill Dispatch & Schema Hit Rate | 0.75 | 0.85 | +0.10 |
| Tier 0 Audit & Reopen Friction | 0.80 | 0.85 | +0.05 |

---

## F. Closing

### Verdict

Current version remains a **viable Slice-2/2b strangler** under RFC 1.9 DRAFT: Pixi isolation, six Domain/SSOT planes + six connectors, Matmul cold/hot path, **8/8** gtests. Relative to `record_001`, **process quality improved** (classification, JIT itemized playbook, immutable experiment records), but **P0 macroscopic entanglement is still open in `impl/`**. Docs do not substitute for the CODE-PASS.

### Where the knife lives (cite only; do not rewrite older records)

- Classification: `cytnx_treatment_rg/docs/refactoring/slice2_audit_remediation_v1.md`
- Itemized compliant steps: `cytnx_treatment_rg/docs/refactoring/slice2_itemized_compliant_fix_v1.md`
- Prior handoff note: [`record_002`](record_002_treatment_rg_slice2_audit_remediation_handoff.md)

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
