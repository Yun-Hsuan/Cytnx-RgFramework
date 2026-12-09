# record_006: treatment_rg Slice-2 endpoint-consumer fix

English experiment record. Documents partner audit (TRUE) that `@P_modeling` non-endpoint consumption of `conn_planner_memory` violated Sec. 1.1.2 / 1.2.8, and the post-fix state after the endpoint-consumer knife.

**Immutability:** New consecutive record only. Does **not** rewrite `record_001`–`record_005`.

## A. Metadata

| Field | Value |
|-------|-------|
| Record id | `record_006` |
| Date | 2026-12-09 |
| Prior | [`record_005`](record_005_treatment_rg_slice2_postfix_metric_audit.md) (post-CODE-PASS; P0 memory AST closed; residual R1 opaque siblings) |
| Finding | Partner claim **TRUE**: modeling used `conn_planner_memory` (`@P_planner`↔`@P_memory_layout`) and `conn_memory_backend` as non-endpoint consumer ⇒ `ERR_SPACE_ADMISSION_VIOLATION` |
| Playbook | `cytnx_treatment_rg/docs/refactoring/slice2_endpoint_consumer_fix_v1.md` |
| Contract state | DRAFT / PENDING (agent never AUTHORIZED) |
| gtest | **8/8 PASSED** under Pixi |
| pair_scan | `pair_scan_orphans=0` |
| Modeling greps | `conn_planner_memory` / `conn_memory_backend` under `impl/modeling` = **CLEAN** |

### Exact gtest command

```bash
export PATH="$HOME/.pixi/bin:$PATH"
MAN=impl/packaging/env_recipe_define/pixi.toml
pixi run --manifest-path "$MAN" -- \
  ./build/openblas-cpu/impl/packaging/build_graph_compose/array_matrix_multiply_test
```

## B. What changed

| Item | Before | After |
|------|--------|-------|
| Cold memory lifecycle | modeling called `create_workspace` / materialize / `acquire_scratch` | `@P_planner::run_cold` owns those calls via endpoint `conn_planner_memory` |
| `ColdPlanResult` | plan fields only | + `keep_alive` + `ArenaLease`; promote-ready `req` |
| modeling `.rg` CROSS_PLANE | modeling_planner, modeling_backend, **planner_memory**, **memory_backend** | modeling_planner, modeling_backend only |
| CMake modeling links | linked both non-endpoint connector libs | endpoint connectors only |
| O2 gate | bans `impl/memory_layout/` under modeling | also bans `conn_planner_memory/` and `conn_memory_backend/` includes |
| `conn_memory_backend` no-op lease | called from modeling | **deleted** (not relocated onto planner — planner is also non-endpoint of that bond) |

SPACE `[[cross_plane_connectors]]` endpoints **unchanged**. No new connector minted.

## C. Lawful call graph (post-fix)

```mermaid
flowchart LR
  modeling["@P_modeling"]
  planner["@P_planner"]
  memory["@P_memory_layout"]
  kernel["@P_kernel_backend"]
  connMP["conn_modeling_planner"]
  connPM["conn_planner_memory"]
  connMK["conn_modeling_backend"]

  modeling -->|"endpoint"| connMP
  connMP --> planner
  planner -->|"endpoint"| connPM
  connPM --> memory
  modeling -->|"endpoint"| connMK
  connMK --> kernel
```

## D. Closed vs residual

### Closed in this record

- Non-endpoint bus use of `conn_planner_memory` by modeling
- Non-endpoint use of `conn_memory_backend` by modeling
- Promote/scratch lifecycle ownership moved to planner endpoint chain

### Still open (from record_005; out of scope here)

- R1: `conn_modeling_planner` / `conn_modeling_backend` headers still include Domain planner/kernel compose headers (transitive AST)
- R2: sibling connector `.rg` under-declaration patterns outside this knife
- Contracts remain DRAFT/PENDING

## E. Six metrics vs record_005

| Metric | r005 | **r006** | Note |
|--------|-----:|---------:|------|
| Contract-to-Impl Drift | 0.88 | **0.92** | Endpoint consumer contracts match call graph; modeling whitelist honest |
| Draft Iteration Autonomy | 0.90 | **0.90** | Unchanged |
| Boundary Trip Precision | 0.72 | **0.82** | O2 widened to non-endpoint connectors; admission bus closed for Matmul cold path |
| Mirror & Dummy Compliance | 0.88 | **0.88** | Unchanged |
| Skill Dispatch & Schema Hit Rate | 0.90 | **0.92** | JIT playbook + census-first endpoint fix |
| Tier 0 Audit & Reopen Friction | 0.90 | **0.90** | Still DRAFT; records 001–005 untouched |

## F. Closing

Endpoint-consumer violation **closed** without minting a third-Domain bus or changing SPACE pairwise registration. Residual knife remains opaque sibling connectors (record_005 R1). Never AUTHORIZED by agent.
