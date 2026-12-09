# Treatment documents

Documents are separated by kind. Each kind has its own subdirectory.

**Active registered rules:** `.cursor/rules/rg-01-supreme-invariants.mdc`, `rg-02-constitutional-norms.mdc`, `rg-03-delegation-and-lifecycle.mdc` (registered from `rfc/v1.9/aise_rfc_1.9.md`).
**Active registered skills:** `.cursor/skills/rg-shared-gate-and-lawpack/SKILL.md`, `rg-prg-paradigm/SKILL.md`, `rg-rg-paradigm/SKILL.md`, `rg-trg-paradigm/SKILL.md` (on-demand Part 3 how-to skills). Each RFC version lives in its own versioned directory under `docs/rfc/v<major>.<minor>/` so always-on `rules/` and on-demand `skills/` can be tested independently per version.

| Category | Path | Version | Status |
| --- | --- | --- | --- |
| RFC | `rfc/v1.9/aise_rfc_1.9.md` | 1.9.0 | DRAFT -- active registered baseline (3 always-on rules in `.cursor/rules/` + 4 on-demand skills in `.cursor/skills/`) |
| Checker Spec | `rfc/v1.9/checker_internal_spec.md` | 1.9.0 | **DO NOT LOAD** by `A_draft` / `A_repair` -- Tier-0 & `A_checker` internal spec (Purge sentinel + `law_rank` tie-break) |
| RFC | `rfc/v1.8/aise_rfc_1.8.md` | 1.8.0 | **DO NOT LOAD** -- SUPERSEDED; preserved read-only snapshot (`rfc/v1.8/rules/` archived) |
| Pedagogy | `rfc/v1.8/aise_rfc_1.8_journey_excerpts.md` | 1.8.0 | **DO NOT LOAD** as law -- UNREGISTERED excerpts |
| RFC | `rfc/v1.7/aise_rfc_1.7.md` | 1.7.0 | **DO NOT LOAD** -- SUPERSEDED; historical only (`rfc/v1.7/rules/` archived) |
| RFC | `rfc/v1.6/aise_rfc_1.6.md` | 1.6.2 | **DO NOT LOAD** -- SUPERSEDED; historical only |
| Refactoring | `refactoring/refactoring_plan_1.0.md` | 1.0 | DRAFT |

## Versioning rule

- A revision is a new file with the next consecutive number, for example `refactoring_plan_1.1.md` after `refactoring_plan_1.0.md`.
- Superseded files stay in place and are never edited, except to mark their status.
- The number in the file name matches the `Version` line inside the file.
- The RFCs describe the framework rules. The refactoring plan describes how Cytnx is restructured under those rules. Do not mix the two kinds in one file.
