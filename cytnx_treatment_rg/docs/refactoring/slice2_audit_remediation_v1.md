# Slice-2 Audit Remediation v1 (classified)

English ASCII remediation plan derived from experiment record
[`cytnx_experiment_docs/record_001_treatment_rg_slice2_strangler_metric_audit.md`](../../../cytnx_experiment_docs/record_001_treatment_rg_slice2_strangler_metric_audit.md).

This document classifies audit findings into **P0 severe violations**, **P1 logic flaws**, and **P2 optimizations**, locks the P0 knife shape, and binds every future code pass to RFC 1.9 Part 3 skill dispatch + Sec. 2.1 census-first order.

**Itemized compliant playbook (per-ID checklists + JIT CODE-PASS todos):** [`slice2_itemized_compliant_fix_v1.md`](slice2_itemized_compliant_fix_v1.md).

**This file is a plan only.** It does not change `impl/` or `proto/`. Contracts remain `DRAFT` / `human_audit = PENDING`. Agents MUST NOT set `AUTHORIZED`.

---

## 0. Skill dispatch preamble (MANDATORY FIRST)

Any agent that authors, edits, or *prescribes* `.prg` / `.rg` / `.trg` changes for this remediation MUST read the matching Part 3 skills **before** writing contract-shaped text. Skipping this gate re-introduces the same contract drift that `record_001` scored as Boundary Trip Precision **0.40**.

| Skill | Path | Load when |
|-------|------|-----------|
| `rg-shared-gate-and-lawpack` | `.cursor/skills/rg-shared-gate-and-lawpack/SKILL.md` | Before pair-scan / `valid_read` / citing `plane_law_pack` or vocabulary (Ch 3.0) |
| `rg-prg-paradigm` | `.cursor/skills/rg-prg-paradigm/SKILL.md` | If connector or domain `PLANE_PRG` `[[sites]]` / `[[intra_plane_edges]]` change (Ch 3.1) |
| `rg-rg-paradigm` | `.cursor/skills/rg-rg-paradigm/SKILL.md` | Editing `conn_planner_memory` and/or `array_matrix_multiply` `.rg` (`allowed_imports`, `interfaces`) (Ch 3.2) |
| `rg-trg-paradigm` | `.cursor/skills/rg-trg-paradigm/SKILL.md` | Rebuilding `.trg` digests and 12-key spans after impl knife (Ch 3.3) |

**Sec. 2.1 order (never impl-first):**

```text
census / .rg  ->  .trg  ->  impl/  ->  test/
```

Process debt note: `record_001` caught Domain↔Domain drift by human/agent audit without an automated checker. Skill-first + pair-scan is the interim tripwire until P2 negative-compile / checker work lands.

```mermaid
flowchart TB
  skills["Load_Part3_skills"]
  subgraph p0 [P0_Severe]
    leak["Domain_Domain_include"]
    residual["allowed_imports_mismatch"]
    apiLeak["WorkspacePool_in_modeling_surface"]
  end
  subgraph p1 [P1_Logic]
    deadInc["dead_layout_format_include"]
    ownership["modeling_owns_pool"]
    connRg["connector_rg_incomplete"]
    promote["promote_scratch_wrong_plane"]
  end
  subgraph p2 [P2_Optimize]
    cmakeSplit["split_cytnx_connectors"]
    tripGate["negative_compile_or_checker"]
    hygiene["DUMMY_CI_e2e_trg_checklist"]
  end
  skills --> p0
  p0 --> p1
  p1 --> p2
```

---

## 1. Metadata

| Field | Value |
|-------|-------|
| Plan id | `slice2_audit_remediation_v1` |
| Source audit | `cytnx_experiment_docs/record_001_treatment_rg_slice2_strangler_metric_audit.md` |
| Treatment path | `cytnx_treatment_rg/` |
| Branch context | `experiment/layout` |
| Scope this doc | Classification + locked P0 API + skill-bound knife todos |
| Code changes in this doc pass | **None** |
| Locked P0 shape | Opaque workspace API on `conn_planner_memory`; **do not** legalize memory Domain paths onto modeling `.rg` |

---

## 2. Tier P0 — Severe violations (Tier-1 / FATAL if audited)

| ID | Finding | Evidence | FATAL class |
|----|---------|----------|-------------|
| V1 | `@P_modeling` → `@P_memory_layout` direct AST include | `impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp` L7–L8 (`arena_workspace_pool.hpp`, `layout_format_contract.hpp`) | `ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION` |
| V2 | Impl residual outside contract union | Same includes **absent** from `proto/modeling/array_matrix_multiply/array_matrix_multiply.rg` `[[allowed_imports]]`; `.rg` lists `banned_ast` including `CROSS_PLANE_DIRECT_IMPORT` | Sec. 1.1.5 residual / unauthorized import |
| V3 | Memory concrete type on modeling call surface | modeling constructs `memory::WorkspacePool` and calls `pool.acquire` (L70–L71, L39–L40); `conn_planner_memory` forward adapter still takes `WorkspacePool&` in `impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp` | Entanglement enabler (Domain names foreign Domain type) |

### Locked P0 knife (do not weaken)

**Forbidden “fix”:** adding `impl/memory_layout/**` rows to modeling `.rg` `[[allowed_imports]]` to make the leak look contractual.

**Required fix:** hide `memory::WorkspacePool` behind `conn_planner_memory` opaque keep-alive API so `@P_modeling` never names or includes `@P_memory_layout` types.

#### P0 API sketch (connector side)

On `conn_planner_memory::protocol_adapt_forward` (names illustrative; census symbols must match `.rg` `[[interfaces]]`):

```text
std::shared_ptr<void> create_workspace();
ErrorCode adapt_forward_materialize(plan, keep_alive, &lease);
ErrorCode adapt_forward_materialize_zero(plan, keep_alive, &lease);
void* acquire_scratch(keep_alive, nbytes);   // promote temps
```

- Modeling sees only SSOT DTOs/handles + `shared_ptr<void>` keep-alive + connector headers.
- Connector ADAPTER internals MAY `#include` `arena_workspace_pool` / `memory_layout_compose` (1-to-1 mediation into `@P_memory_layout` is lawful).
- Connector `.rg` MUST declare those Domain targets under `[[allowed_imports]]` with lawful `source_kind` / `bond_id` per `rg-rg-paradigm` (Ch 3.2). If `PLANE_PRG` `[[sites]]` / edges change, also load `rg-prg-paradigm` (Ch 3.1).

#### P0 census-first order (skill-tagged)

0. Load skills: shared-gate + rg + trg (+ prg if census changes).
1. Update `proto/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.rg` (`[[allowed_imports]]`, `[[interfaces]]`) — **`rg-rg-paradigm`**.
2. Implement opaque API in connector `impl/` (memory includes stay inside connector).
3. Verify modeling `.rg` still has **no** `memory_layout` whitelist; add connector-only import rows only if new connector symbols require them — **`rg-rg-paradigm`**.
4. Rewrite `array_matrix_multiply.cpp`: connector + SSOT only; delete both memory includes; cast loops may remain in modeling; bytes via `acquire_scratch`.
5. Rebuild paired `.trg` with real `sha256:` digests and 12-key spans — **`rg-trg-paradigm`**; pair-scan — **`rg-shared-gate-and-lawpack`** Sec. 3.0.1.
6. Pixi gtest **8/8**. Acceptance: `rg 'memory_layout/' impl/modeling` is empty.

---

## 3. Tier P1 — Logic flaws (ownership / honesty; not necessarily FATAL alone)

| ID | Finding | Why it matters | Fix (with or immediately after P0) |
|----|---------|----------------|-------------------------------------|
| L1 | Dead `#include layout_format_contract.hpp` in modeling | Unused; pure drift signal | Removed as part of V1 cleanup |
| L2 | Ownership inversion: modeling creates the pool | Header type-erases keep_alive; `.cpp` still owns `WorkspacePool` | Pool birth/death only inside connector/memory via P0 API |
| L3 | Promote-scratch allocation in modeling DOMAIN_CORE | Dtype cast logic may stay; **bytes** belong to memory plane | Cast loops stay; `acquire_scratch` via connector |
| L4 | `conn_planner_memory` `.rg` under-declares memory includes used by adapter | Connector contract dishonest vs adapter AST | Fixed in P0 step 1 under `rg-rg-paradigm` |
| L5 | Fat `cytnx_connectors` INTERFACE makes V1 compile | Fail-closed comments in `impl/packaging/build_graph_compose/CMakeLists.txt` contradicted by aggregated INTERFACE link | Documented enabler; structural split is **P2 O1** (must not block P0) |

**Not a logic bug:** intentional strangler gaps (`@P_presentation` / `@P_persistence` absent) — see `record_001` §C.

---

## 4. Tier P2 — Optimizations (raise metrics; no FATAL)

| ID | Item | Raises metric | Notes |
|----|------|---------------|-------|
| O1 | Split `cytnx_connectors` into per-connector INTERFACE/STATIC targets; modeling links only needed connectors | Boundary Trip, Drift | After P0 |
| O2 | Negative compile test or minimal include-graph gate forbidding `impl/modeling/**` → `impl/memory_layout/**` | Boundary Trip (0.40 → higher) | Prefer one focused negative test first |
| O3 | Pixi CI: configure/build + 8 gtests | Draft Autonomy | Thin job only |
| O4 | Normalize DUMMY vs packaging `test_*.md` duplication | Mirror Compliance | Cosmetic |
| O5 | Thin `test/e2e/` Matmul trace | Mirror / integration | After P0 |
| O6 | `.rg`/`.trg` pair-scan + real SHA before any AUTHORIZED ask | Skill / Tier0 | Uses shared-gate + trg skills |
| O7 | Short Tier-0 freeze checklist (SPACE census + Matmul `.rg` + V1 closed) | Tier0 Friction | Doc only |
| O8 | After knives: `record_002_...` re-score six metrics | Experiment continuity | `cytnx_experiment_docs/` |

Suggested sequence: **skills → P0 (+ L1–L4) → O1/O2 → O3/O6/O7 → O4/O5/O8**.

---

## 5. Future code-pass todos (skill-bound; execute only on separate request)

When Tier-0 / user says “execute P0 knife,” agent todos SHALL start as follows (do not skip skill load):

1. **`load-skills-gate`** — Read `rg-shared-gate-and-lawpack`, `rg-prg-paradigm`, `rg-rg-paradigm`, `rg-trg-paradigm`.
2. **`census-connector-rg`** — Update `conn_planner_memory` `protocol_adapt_forward.rg` (`allowed_imports` / `interfaces`) per `rg-rg-paradigm`; touch PLANE_PRG census only if sites/edges change (`rg-prg-paradigm`).
3. **`impl-connector-opaque-api`** — Implement `create_workspace` / materialize on keep_alive / `acquire_scratch` inside connector.
4. **`verify-modeling-rg-no-memory-whitelist`** — Confirm modeling `.rg` has no `memory_layout` paths; only connector/SSOT/same-plane rows (`rg-rg-paradigm`).
5. **`impl-modeling-drop-memory-includes`** — Rewrite Matmul `.cpp`; delete Domain↔Domain includes.
6. **`rebuild-trg-pair-scan`** — Real SHA-256 + 12-key spans (`rg-trg-paradigm`); same-stem pair scan (`rg-shared-gate-and-lawpack` Sec. 3.0.1).
7. **`gtest-8-of-8-pixi`** — Rebuild and run under Pixi; expect `[  PASSED  ] 8 tests.`
8. Only then schedule P2 items (O1…).

---

## 6. Non-goals (this edition)

- Minting `@P_presentation` or `@P_persistence` (strangler intentional gaps).
- Full RFC 1.9 checker product (P2 may add a *minimal* include gate only).
- Setting any contract `state = "AUTHORIZED"` or forging `human_audit`.
- Changing Matmul numerical / dtype / zero-extent parity behavior (gtest 8/8 must stay green).

---

## 7. Success criteria (P0 knife complete)

- [ ] Four Part 3 skills loaded at start of code pass.
- [ ] `rg 'memory_layout/' impl/modeling` returns empty.
- [ ] Modeling `.rg` still has no `memory_layout` `[[allowed_imports]]` rows.
- [ ] Connector `.rg` honestly lists memory Domain targets used by the adapter.
- [ ] Paired `.trg` rebuilt (no handoff-ready claim with `sha256:PENDING_IMPL` if spans are claimed real).
- [ ] Pair-scan: no orphan `.rg` / `.trg` for touched sites.
- [ ] Pixi gtest **8/8 PASSED**.
- [ ] All touched contracts remain `DRAFT` / `PENDING`.

---

## 8. How to re-run gtest under Pixi (unchanged from record_001)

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
