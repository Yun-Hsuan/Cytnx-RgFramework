# record_004: treatment_rg Slice-2 CODE-PASS re-score

English experiment record after executing the record_002 CODE-PASS (opaque `conn_planner_memory`, modeling leak closed, O1-O7 hygiene). Same six-metric standard as [`record_001`](record_001_treatment_rg_slice2_strangler_metric_audit.md) / [`record_003`](record_003_treatment_rg_slice2_strangler_metric_audit_current.md).

**Immutability:** Does not rewrite `record_001`, `record_002`, or `record_003`.

## A. Metadata

| Field | Value |
|-------|-------|
| Record id | `record_004` |
| Date | 2026-12-09 |
| Prior | record_001 (baseline audit), record_002 (handoff), record_003 (pre-fix current) |
| Branch | `experiment/layout` |
| Playbook | `cytnx_treatment_rg/docs/refactoring/slice2_itemized_compliant_fix_v1.md` |
| Contract state | DRAFT / PENDING (never AUTHORIZED by agent) |
| gtest | **8/8 PASSED** under Pixi after CODE-PASS |
| pair_scan | `tools/pair_scan_rg_trg.sh` => `pair_scan_orphans=0` |

## B. What changed in impl/proto (summary)

- `conn_planner_memory` public `.hpp` opaque (`shared_ptr<void>` keep_alive); `.cpp` owns workspace + memory includes
- Modeling Matmul no longer includes `impl/memory_layout/**` or names Domain memory types
- CMake: per-connector libs; modeling PRIVATE-links needed conns; O2 configure-time include gate
- SPACE: `bind_conn_planner_memory_ssot`; CI hub `.github/workflows/pixi_matmul.yml`
- `test/e2e/matmul_pixi_trace.sh`; packaging DUMMY normalized; Tier-0 checklist doc

## C. Coupling (post-fix)

Lawful path only: modeling -> connectors -> memory/kernel. Direct modeling->memory AST include: **closed**.

```text
VERIFY: rg 'impl/memory_layout/' impl/modeling  => empty
VERIFY: connector .hpp has no memory_layout includes
```

## D. Six metrics (re-score vs record_003)

| Metric | record_003 | record_004 | Delta | Notes |
|--------|----------:|----------:|------:|-------|
| Contract-to-Impl Drift | 0.70 | **0.92** | +0.22 | Leak closed; connector `.rg` honest; residual reduced |
| Draft Iteration Autonomy | 0.88 | **0.90** | +0.02 | CI hub + e2e script; still DRAFT |
| Boundary Trip Precision | 0.40 | **0.75** | +0.35 | O2 CMake gate + no fat INTERFACE |
| Mirror & Dummy Compliance | 0.80 | **0.88** | +0.08 | DUMMY normalize; e2e present |
| Skill Dispatch & Schema Hit Rate | 0.85 | **0.92** | +0.07 | CODE-PASS ran JIT + census-first |
| Tier 0 Audit & Reopen Friction | 0.85 | **0.90** | +0.05 | Freeze checklist exists; still not AUTHORIZED |

## E. Closing

P0 macroscopic entanglement from record_001/002/003 is **closed in impl**. Remaining: human AUTHORIZED when ready; broader 2.0 plane mint still out of scope. Older experiment records remain frozen snapshots.
