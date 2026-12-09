# record_005: treatment_rg Slice-2/2b post-CODE-PASS metric audit

English experiment record. Full self-audit of `cytnx_treatment_rg` **after** the record_002 CODE-PASS, using the same measurement standard and expansion depth as [`record_001_treatment_rg_slice2_strangler_metric_audit.md`](record_001_treatment_rg_slice2_strangler_metric_audit.md).

**Immutability:** New consecutive record only. Does **not** rewrite `record_001`–`record_004`.

**Purpose:** Confirm which violations closed, and honestly inventory **residual** compliance gaps (especially sibling connectors that still header-expose Domain AST).

## A. Metadata

| Field | Value |
|-------|-------|
| Record id | `record_005` |
| Date | 2026-12-09 |
| Prior records | [`record_001`](record_001_treatment_rg_slice2_strangler_metric_audit.md) (baseline), [`record_002`](record_002_treatment_rg_slice2_audit_remediation_handoff.md) (handoff), [`record_003`](record_003_treatment_rg_slice2_strangler_metric_audit_current.md) (pre-fix), [`record_004`](record_004_treatment_rg_slice2_codepass_rescore.md) (short rescore) |
| Branch | `experiment/layout` |
| Treatment path | `cytnx_treatment_rg/` |
| Bootstrap commit (historical tip) | `69612431` (CODE-PASS changes are working-tree / later commits relative to that mint) |
| Plan refs | `refactoring_plan_2.0.md`, `slice2_array_matrix_multiply_v1.md`, `slice2_audit_remediation_v1.md`, `slice2_itemized_compliant_fix_v1.md`, `slice2_tier0_freeze_checklist_v1.md` |
| Contract state | All `.prg` / `.rg` remain `DRAFT` / `human_audit = PENDING` (agent never AUTHORIZED) |
| Env SSOT | Pixi `impl/packaging/env_recipe_define/pixi.toml` |
| gtest | **8/8 PASSED** (re-verified for this record) |
| pair_scan | `tools/pair_scan_rg_trg.sh` => `pair_scan_orphans=0` |

### Exact gtest command (re-verified)

```bash
export PATH="$HOME/.pixi/bin:$PATH"
# from cytnx_treatment_rg/
MAN=impl/packaging/env_recipe_define/pixi.toml
pixi run --manifest-path "$MAN" -- \
  ./build/openblas-cpu/impl/packaging/build_graph_compose/array_matrix_multiply_test
```

Observed:

```text
[==========] 8 tests from 1 test suite ran. (0 ms total)
[  PASSED  ] 8 tests.
```

### Pixi / host contrast

| Item | Host (NOT SSOT) | Pixi (project SSOT) |
|------|-----------------|---------------------|
| Toolchain | `/usr/bin/...` | `impl/packaging/env_recipe_define/.pixi/envs/default/bin/...` |
| Authority | (none) | `env_recipe_define/pixi.toml` |
| CI | must not be host-only | `.github/workflows/pixi_matmul.yml` uses Pixi `MAN=` |

---

## B. Expanded directory inventory

### B.1 Contract counts (proto only)

| Kind | Count |
|------|------:|
| `.prg` | 13 |
| `.rg` | 54 |
| `.trg` | 54 |
| pairs | 54 (1:1); orphans = 0 |

| Region | `.prg` | `.rg` | `.trg` |
|--------|-------:|------:|------:|
| SPACE root | 1 | 0 | 0 |
| `@P_ssot` | 1 | 7 | 7 |
| `@P_packaging` | 1 | 6 | 6 |
| `@P_modeling` | 1 | 5 | 5 |
| `@P_planner` | 1 | 6 | 6 |
| `@P_memory_layout` | 1 | 6 | 6 |
| `@P_kernel_backend` | 1 | 6 | 6 |
| connectors (6) | 6 | 18 | 18 |
| **Total** | **13** | **54** | **54** |

### B.2 Top-level hubs (SPACE)

| Hub | hub_kind | target |
|-----|----------|--------|
| `pixi.toml` | DELEGATE_HUB | `@P_packaging` |
| `CMakeLists.txt` | DELEGATE_HUB | `@P_packaging` |
| `CMakePresets.json` | DELEGATE_HUB | `@P_packaging` |
| `.gitignore` | INERT_META | NONE |
| `.github/workflows/pixi_matmul.yml` | DELEGATE_HUB | `@P_packaging` (added CODE-PASS O3) |

### B.3 Explicit absences (strangler intentional — not violations)

- No `@P_presentation` / `@P_persistence`
- No full 2.0 UniTensor/CUDA catalogs
- Deferred 2.0 presentation/persistence connectors

### B.4 Process / tooling delta since record_001

```text
docs/refactoring/
|-- slice2_audit_remediation_v1.md
|-- slice2_itemized_compliant_fix_v1.md
`-- slice2_tier0_freeze_checklist_v1.md
tools/pair_scan_rg_trg.sh
test/e2e/matmul_pixi_trace.sh
.github/workflows/pixi_matmul.yml
```

### B.5 `proto/` by plane (stems unchanged)

```text
proto/
|-- root_space_bind.prg
|-- ssot/          (7 schema sites)
|-- packaging/     (6 sites)
|-- modeling/      (5 sites; array_matrix_multiply)
|-- planner/       (6 sites)
|-- memory_layout/ (6 sites)
|-- kernel_backend/(6 sites)
`-- connectors/    (6 x 3-site connector planes)
```

### B.6 `impl/` authority leaves (post-fix callouts)

```text
impl/
|-- modeling/array_matrix_multiply/   # no memory_layout includes (P0 CLOSED)
|-- connectors/conn_planner_memory/protocol_adapt_forward/
|   |-- protocol_adapt_forward.hpp    # OPAQUE (SSOT + shared_ptr only)
|   `-- protocol_adapt_forward.cpp    # owns workspace; includes memory
|-- connectors/conn_modeling_planner/.../protocol_adapt_forward.hpp
|                                 # STILL includes planner Domain header (RESIDUAL)
|-- connectors/conn_modeling_backend/.../protocol_adapt_forward.hpp
|                                 # STILL includes kernel Domain header (RESIDUAL)
|-- packaging/build_graph_compose/CMakeLists.txt
|   # per-connector libs; O2 memory include gate; no fat cytnx_connectors INTERFACE
`-- ... (ssot/planner/memory/kernel sites as before)
```

### B.7 `test/` REAL vs DUMMY

| Path | Kind |
|------|------|
| `test/modeling/array_matrix_multiply/array_matrix_multiply_test.cpp` | **REAL gtest** (8) |
| `test/e2e/matmul_pixi_trace.sh` | **REAL** thin e2e trace (runs same binary under Pixi) |
| Other registered site mirrors | **DUMMY.md** (packaging dual `test_*.md` removed in O4) |

---

## C. Architecture vs `refactoring_plan_2.0`

| 2.0 topic | Post-CODE-PASS | Class |
|-----------|----------------|-------|
| Six Domain/SSOT + Matmul connectors | Yes | Strangler subset |
| presentation / persistence | No | Intentional gap |
| Cold/hot ArenaLease + PlanHandle | Yes | Aligned |
| Owned result SSOT DenseBufferView | Yes | Aligned |
| Opaque connector on memory path | Yes (`conn_planner_memory`) | CODE-PASS |
| Opaque connector on planner/kernel path | **No** | Residual |

---

## D. Coupling analysis + violation inventory

### D.1 Lawful Matmul edges (unchanged census)

| connector_id | Role |
|--------------|------|
| `conn_modeling_planner` | Cold plan |
| `conn_planner_memory` | Arena materialize (now opaque API) |
| `conn_memory_backend` | Lease handoff |
| `conn_modeling_backend` | Hot execute |
| `conn_planner_backend` / `conn_packaging_backend` | Present / vendor |

SSOT via `[[ssot_bindings]]` including `bind_conn_planner_memory_ssot`.

### D.2 CLOSED violations (were FATAL-class in record_001)

| ID | Was | Now |
|----|-----|-----|
| V1 | modeling `#include` memory_layout | **CLOSED** — `rg 'impl/memory_layout/' impl/modeling` empty |
| V2 | includes outside modeling `.rg` whitelist (memory) | **CLOSED** for memory paths; modeling `.rg` has no memory whitelist |
| V3 | `WorkspacePool` named/constructed in modeling | **CLOSED** — opaque `create_workspace` / `acquire_scratch` |
| C3 | connector `.hpp` leaked memory types | **CLOSED** for `conn_planner_memory` |
| L5/O1 | fat `cytnx_connectors` INTERFACE | **CLOSED** — per-connector targets; modeling PRIVATE-links |

### D.3 RESIDUAL issues (still open — honest)

| ID | Finding | Evidence | Risk class |
|----|---------|----------|------------|
| R1 | Transitive Domain AST: modeling includes connector headers that `#include` planner/kernel Domain compose headers | `conn_modeling_planner/.../protocol_adapt_forward.hpp` L4 `planner_pipeline_compose.hpp`; `conn_modeling_backend/...` L5 `backend_dispatch_compose.hpp` | Soft macroscopic entanglement / fail-closed weakness (same *class* as pre-fix memory leak; different endpoints) |
| R2 | Sibling connector `.rg` under-declares Domain includes used by headers | e.g. `conn_modeling_planner` forward `.rg` only lists schema PORT; does not census planner Domain path | Sec. 1.1.5 residual / dishonest contract union |
| R3 | O2 gate narrow | CMake FATAL only on `impl/memory_layout/` under modeling; does not catch R1 transitive planner/kernel | Boundary Trip incomplete |
| R4 | Intentional strangler gaps | No presentation/persistence | Not a violation |
| R5 | DRAFT/PENDING | No AUTHORIZED stamp | Lawful; not FATAL |

### D.4 Coupling diagram

```mermaid
flowchart LR
  modeling["@P_modeling"]
  planner["@P_planner"]
  memory["@P_memory_layout"]
  kernel["@P_kernel_backend"]
  connPM["conn_planner_memory"]
  connMP["conn_modeling_planner"]
  connMB["conn_modeling_backend"]

  modeling -->|"opaque API OK"| connPM
  connPM -->|"cpp only OK"| memory
  modeling -->|"header includes Domain AST RESIDUAL"| connMP
  connMP -->|"include planner hpp RESIDUAL"| planner
  modeling -->|"header includes Domain AST RESIDUAL"| connMB
  connMB -->|"include kernel hpp RESIDUAL"| kernel
```

---

## E. Six metrics (post-CODE-PASS) + deltas

### E.1 Contract-to-Impl Drift — **0.88**

| | |
|--|--|
| vs record_001 | 0.70 → **+0.18** |
| vs record_004 | 0.92 → **-0.04** (trim: R1/R2 were under-called in 004) |

**Evidence:** Memory path contract union cleaned; planner_memory `.rg` lists mediation imports; pair-scan 0 orphans.

**Gaps:** R1/R2 sibling connectors.

**Raise:** Opaque `.hpp`+`.cpp` for `conn_modeling_planner` and `conn_modeling_backend`; honesty-fix their `.rg`.

### E.2 Draft Iteration Autonomy — **0.90**

| | |
|--|--|
| vs record_001 | 0.85 → **+0.05** |
| vs record_004 | 0.90 → **0.00** |

**Evidence:** Pixi loop; CI hub; e2e script; pair-scan tool; freeze checklist.

**Gaps:** CI not proven on remote runners in this record; still DRAFT.

### E.3 Boundary Trip Precision — **0.72**

| | |
|--|--|
| vs record_001 | 0.40 → **+0.32** |
| vs record_004 | 0.75 → **-0.03** |

**Evidence:** O2 configure gate blocks modeling→memory_layout; no fat INTERFACE.

**Gaps:** R1 still compiles; O2 does not cover planner/kernel transitive includes.

**Raise:** Widen gate and/or opaque sibling connectors.

### E.4 Mirror and Dummy Compliance — **0.88**

| | |
|--|--|
| vs record_001 | 0.80 → **+0.08** |
| vs record_004 | 0.88 → **0.00** |

**Evidence:** 3-mirror intact; packaging DUMMY normalized; e2e present; REAL Matmul gtest.

### E.5 Skill Dispatch and Schema Hit Rate — **0.90**

| | |
|--|--|
| vs record_001 | 0.75 → **+0.15** |
| vs record_004 | 0.92 → **-0.02** |

**Evidence:** CODE-PASS used JIT skills + census-first for planner_memory.

**Gaps:** Sibling connectors not yet brought under same skill-bound honesty pass.

### E.6 Tier 0 Audit and Reopen Friction — **0.90**

| | |
|--|--|
| vs record_001 | 0.80 → **+0.10** |
| vs record_004 | 0.90 → **0.00** |

**Evidence:** Immutable records 001–004 preserved; Tier-0 checklist doc; no forged AUTHORIZED.

### Score summary

| Metric | r001 | r004 | **r005** |
|--------|-----:|-----:|---------:|
| Contract-to-Impl Drift | 0.70 | 0.92 | **0.88** |
| Draft Iteration Autonomy | 0.85 | 0.90 | **0.90** |
| Boundary Trip Precision | 0.40 | 0.75 | **0.72** |
| Mirror & Dummy Compliance | 0.80 | 0.88 | **0.88** |
| Skill Dispatch & Schema Hit Rate | 0.75 | 0.92 | **0.90** |
| Tier 0 Audit & Reopen Friction | 0.80 | 0.90 | **0.90** |

---

## F. Closing

### Verdict

- **P0 modeling→memory macroscopic entanglement: CLOSED** (verified greps + opaque `conn_planner_memory` + gtest 8/8).
- **Residual compliance debt remains:** Matmul-path `conn_modeling_planner` / `conn_modeling_backend` still expose Domain planner/kernel headers to modeling TUs, with under-declared `.rg` rows; O2 gate is memory-narrow.
- Strangler omissions (presentation/persistence) remain intentional, not violations.
- Contracts stay DRAFT/PENDING pending human Tier-0.

### Recommended residual knife (cite only; not executed here)

1. Opaque `.hpp`+`.cpp` for `conn_modeling_planner` and `conn_modeling_backend` (same pattern as planner_memory).
2. Honesty-fix those `.rg` `[[allowed_imports]]` / `[[interfaces]]` under JIT skills.
3. Widen O2 gate or add negative tests for modeling TU seeing `impl/planner/**` / `impl/kernel_backend/**` via connector headers.

### How to re-run gtest under Pixi

```bash
export PATH="$HOME/.pixi/bin:$PATH"
MAN=impl/packaging/env_recipe_define/pixi.toml
pixi run --manifest-path "$MAN" -- cmake --preset openblas-cpu
pixi run --manifest-path "$MAN" -- cmake --build --preset openblas-cpu
pixi run --manifest-path "$MAN" -- \
  ./build/openblas-cpu/impl/packaging/build_graph_compose/array_matrix_multiply_test
# optional: ./test/e2e/matmul_pixi_trace.sh
# optional: ./tools/pair_scan_rg_trg.sh
```

Expect: `[  PASSED  ] 8 tests.` and `pair_scan_orphans=0`.
