# Slice-2 Endpoint Consumer Fix Playbook v1

English ASCII. RFC 1.9-compliant repair playbook for non-endpoint connector consumption on the Matmul cold path.

**Audit cite:** partner claim TRUE under Sec. 1.1.2 / Sec. 1.2.8 (`ERR_SPACE_ADMISSION_VIOLATION`).  
**Prior records (immutable):** `record_001`–`record_005` in `cytnx_experiment_docs/`. Do not rewrite.  
**CODE-PASS opaque memory API:** keep `conn_planner_memory` opaque `.hpp`; this playbook fixes **consumer topology**, not Domain AST leak.

Agents MUST NOT set `state = "AUTHORIZED"` or forge `human_audit`.

---

## JIT skill dispatch

```text
[JIT] Load skills ...                         # gate, always first
[JIT: skill_a + skill_b] Do census/contract…  # when that step needs those skills
[JIT: none — …] Prose-only / no contract edit # explicit when skills N/A
```

| Alias | Skill path under `.cursor/skills/` |
|-------|--------------------------------------|
| `shared-gate` | `rg-shared-gate-and-lawpack/SKILL.md` |
| `prg` | `rg-prg-paradigm/SKILL.md` |
| `rg` | `rg-rg-paradigm/SKILL.md` |
| `trg` | `rg-trg-paradigm/SKILL.md` |

**Sec. 2.1 order:** `census / .rg` -> `.trg` -> `impl/` -> `test/`

---

## Architecture locks

SPACE endpoints (unchanged):

- `conn_planner_memory`: `@P_planner` <-> `@P_memory_layout`
- `conn_memory_backend`: `@P_memory_layout` <-> `@P_kernel_backend`
- `conn_modeling_planner`: `@P_modeling` <-> `@P_planner`
- `conn_modeling_backend`: `@P_modeling` <-> `@P_kernel_backend`

Lawful Matmul call ownership:

| Symbol | Who may call | Who must NOT |
|--------|--------------|--------------|
| `conn_planner_memory::*` | `@P_planner` endpoint sites | `@P_modeling`, `@P_conn_modeling_planner` |
| `conn_memory_backend::*` | memory/kernel endpoints | `@P_modeling` (Slice-2 no-op: **delete** call; do not move to planner) |
| `conn_modeling_planner::adapt_forward_cold` | `@P_modeling` | — |
| `conn_modeling_backend::adapt_forward_hot` | `@P_modeling` | — |

`ColdPlanResult` must carry `keep_alive` + `ArenaLease`; promote/scratch runs inside `planner::run_cold`.

**Forbidden:** mint `conn_modeling_memory`; change SPACE `from_plane`/`to_plane`; whitelist `impl/memory_layout/**` on modeling; opaque-refactor sibling connectors in this pass; forge AUTHORIZED.

---

## G0 Gate

1. `[JIT] Load shared-gate + prg + rg + trg`
2. This playbook exists (anti-drift artifact)
3. Pixi env SSOT; contracts remain DRAFT/PENDING

## P0 Knife

1. `[JIT: rg]` Honesty-fix `planner_pipeline_compose.rg` (`run_cold` surface; keep `conn_planner_memory` import)
2. `[JIT: rg]` Strip modeling `.rg` rows for `conn_planner_memory` and `conn_memory_backend`
3. `[JIT: trg]` Rebuild edges; pair-scan orphans = 0
4. Planner impl owns create_workspace / materialize / promote
5. Thin modeling to endpoint connectors only
6. CMake: planner PRIVATE-links `cytnx_conn_planner_memory`; modeling drops non-endpoint links; gate bans those includes under `impl/modeling`

## P1 Verify

- Pixi gtest 8/8
- `tools/pair_scan_rg_trg.sh` => `pair_scan_orphans=0`
- New `record_006` only; residual record_005 R1 (opaque sibling connectors) stays open

## Out of scope

- Opaque `conn_modeling_planner` / `conn_modeling_backend` headers
- Presentation / persistence planes
- Relocating `adapt_forward_lease` onto planner
