# Slice-2 Opaque Sibling Connectors Playbook v1

English ASCII. RFC 1.9-compliant repair for record_005 R1: Domain AST leak via `conn_modeling_planner` / `conn_modeling_backend` public headers.

**Prior (immutable):** `record_005` R1; endpoint bus closed in `record_006`. Do not rewrite `record_001`–`006`.  
**Pattern cite:** opaque `conn_planner_memory` (`.hpp` SSOT-only; `.cpp` owns Domain includes).

Agents MUST NOT set `state = "AUTHORIZED"` or forge `human_audit`.

---

## JIT skill dispatch

```text
[JIT] Load shared-gate + prg + rg + trg
[JIT: rg] contract edits
[JIT: trg] span index
[JIT: none — …] prose / impl / verify
```

Sec. 2.1 order: `.rg` -> `.trg` -> `impl/` -> `test/`

---

## Locks

1. Public connector `.hpp`: SSOT + std only; Domain includes only in `.cpp`.
2. Cold surface: `ssot::ColdPlanResult` (not `planner::ColdPlanResult`).
3. Modeling CROSS_PLANE stays `{conn_modeling_planner, conn_modeling_backend}` only.
4. CMake: static connector libs; `PUBLIC cytnx_ssot`, `PRIVATE` Domain lib.
5. O2: modeling must not include `impl/planner/` or `impl/kernel_backend/`.
6. Never AUTHORIZED; Pixi gtest 8/8.

## Knife summary

1. SSOT + planner `.rg` for ColdPlanResult
2. Honesty-fix both sibling forward `.rg`
3. Opaque `.hpp` + new `.cpp`; thin modeling
4. CMake + gates; rebuild `.trg`
5. `record_007` only
