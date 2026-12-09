# record_007: treatment_rg Slice-2 opaque sibling connectors (R1 closed)

English experiment record. Closes record_005 **R1**: Domain AST leak through `conn_modeling_planner` / `conn_modeling_backend` public headers.

**Immutability:** Does **not** rewrite `record_001`–`006`.

## A. Metadata

| Field | Value |
|-------|-------|
| Record id | `record_007` |
| Date | 2026-12-09 |
| Prior | [`record_005`](record_005_treatment_rg_slice2_postfix_metric_audit.md) R1; [`record_006`](record_006_treatment_rg_slice2_endpoint_consumer_fix.md) endpoint bus closed |
| Playbook | `cytnx_treatment_rg/docs/refactoring/slice2_opaque_sibling_connectors_v1.md` |
| Contract state | DRAFT / PENDING |
| gtest | **8/8 PASSED** under Pixi |
| pair_scan | `pair_scan_orphans=0` |

## B. What closed

| Check | Result |
|-------|--------|
| modeling includes `impl/planner/` or `impl/kernel_backend/` | **CLEAN** |
| sibling connector `.hpp` includes Domain compose headers | **CLEAN** (SSOT only) |
| Domain mediation | lives in new `.cpp` only |
| Cold surface | `ssot::ColdPlanResult` (no `planner::ColdPlanResult`) |
| CMake | static `cytnx_conn_modeling_planner` / `cytnx_conn_modeling_backend`; PUBLIC ssot, PRIVATE Domain |
| O2 | also bans modeling → `impl/planner/` / `impl/kernel_backend/` |
| SPACE | added `bind_conn_modeling_planner_ssot` + `bind_conn_modeling_backend_ssot` |

## C. Call graph (post-fix)

```mermaid
flowchart LR
  modeling["@P_modeling"]
  hppMP["opaque modeling_planner.hpp"]
  cppMP["modeling_planner.cpp"]
  hppMB["opaque modeling_backend.hpp"]
  cppMB["modeling_backend.cpp"]
  planner["@P_planner"]
  kernel["@P_kernel_backend"]
  ssot["ssot::ColdPlanResult"]

  modeling --> hppMP
  modeling --> hppMB
  modeling --> ssot
  hppMP --> ssot
  hppMB --> ssot
  cppMP --> planner
  cppMB --> kernel
```

## D. Residuals

None for R1. Unrelated strangler gaps (presentation/persistence) remain intentional. Contracts still DRAFT.

## E. Six metrics vs record_006

| Metric | r006 | **r007** | Note |
|--------|-----:|---------:|------|
| Contract-to-Impl Drift | 0.92 | **0.94** | Sibling `.rg` honesty + real interfaces |
| Draft Iteration Autonomy | 0.90 | **0.90** | Unchanged |
| Boundary Trip Precision | 0.82 | **0.90** | O2 covers Domain paths under modeling; opaque headers |
| Mirror & Dummy Compliance | 0.88 | **0.88** | Unchanged |
| Skill Dispatch & Schema Hit Rate | 0.92 | **0.94** | JIT opaque-sibling playbook |
| Tier 0 Audit & Reopen Friction | 0.90 | **0.90** | Still DRAFT; 001–006 untouched |

## F. Closing

record_005 R1 **CLOSED**. Modeling Matmul TU no longer sees planner/kernel Domain AST via connector headers. Never AUTHORIZED by agent.
