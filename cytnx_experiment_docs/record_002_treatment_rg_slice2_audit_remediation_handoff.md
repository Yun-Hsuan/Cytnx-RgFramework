# record_002: treatment_rg Slice-2 audit remediation handoff

English experiment handoff / review note. This is a **new** consecutive record. It does not rewrite [`record_001_treatment_rg_slice2_strangler_metric_audit.md`](record_001_treatment_rg_slice2_strangler_metric_audit.md) (closed audit snapshot stays immutable).

## Metadata

| Field | Value |
|-------|-------|
| Record id | `record_002` |
| Date | 2026-12-09 |
| Prior measurement | [`record_001`](record_001_treatment_rg_slice2_strangler_metric_audit.md) |
| Treatment remediation plan | [`cytnx_treatment_rg/docs/refactoring/slice2_audit_remediation_v1.md`](../cytnx_treatment_rg/docs/refactoring/slice2_audit_remediation_v1.md) |
| Code knife in this record | **Not executed** |
| Contract state | Remains `DRAFT` / `human_audit = PENDING` |

## Why a new record

`record_001` measured Slice-2/2b topology, coupling (modeling→memory include leak), and six metrics (gtest 8/8). Follow-up classification and knife binding belong in a later note, not as a post-hoc edit of the closed audit.

Lawful citation direction:

```text
record_002  ->  record_001          (prior measurement)
record_002  ->  treatment remedi.   (plan home under docs/)
treatment   ->  record_001          (OK one-way)
record_001  <-  rewrite with links   (FORBIDDEN)
```

## Classification summary (from remediation v1)

| Tier | Meaning | Headline |
|------|---------|----------|
| P0 severe | Tier-1 FATAL if audited | Domain↔Domain include + contract residual + `WorkspacePool` on modeling surface |
| P1 logic | Ownership / honesty | Dead include; modeling owns pool; promote scratch bytes; connector `.rg` under-declares; fat CMake INTERFACE enabler |
| P2 optimize | Metric raise | Split connectors; negative include gate; Pixi CI; DUMMY hygiene; e2e; pair-scan; Tier-0 checklist; later `record_00N` re-score |

### Locked P0 decision

Hide `memory::WorkspacePool` behind `conn_planner_memory` opaque keep-alive API (`create_workspace` / materialize on keep_alive / `acquire_scratch`). **Do not** legalize the leak by whitelisting `impl/memory_layout/**` on modeling `.rg`.

## Skill-first note for the future code knife

Before any `.prg` / `.rg` / `.trg` edit for P0, load Part 3 skills (paths under `cytnx_treatment_rg/.cursor/skills/`):

1. `rg-shared-gate-and-lawpack`
2. `rg-prg-paradigm` (if PLANE_PRG census changes)
3. `rg-rg-paradigm`
4. `rg-trg-paradigm`

Then Sec. 2.1 order: census / `.rg` → `.trg` → `impl/` → `test/`. Full knife todo list lives in the treatment remediation plan §5, not duplicated here.

## Outcome of this handoff

- Treatment remediation plan authored and skill-bound.
- `record_001` left as the frozen audit (any mistaken forward-link edit reverted).
- No `impl/` / `proto/` changes in this record.
