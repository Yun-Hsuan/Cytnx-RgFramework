# Slice-2 Itemized Compliant Fix Playbook v1

English ASCII. Item-by-item RFC 1.9–compliant repair playbook for the Slice-2/2b strangler wedge.

**Classification source (read-only cite):** [`slice2_audit_remediation_v1.md`](slice2_audit_remediation_v1.md)  
**Frozen audit (read-only cite; do not rewrite):** [`cytnx_experiment_docs/record_001_treatment_rg_slice2_strangler_metric_audit.md`](../../../cytnx_experiment_docs/record_001_treatment_rg_slice2_strangler_metric_audit.md)  
**Handoff note (read-only cite):** [`cytnx_experiment_docs/record_002_treatment_rg_slice2_audit_remediation_handoff.md`](../../../cytnx_experiment_docs/record_002_treatment_rg_slice2_audit_remediation_handoff.md)

This playbook is a **treatment doc**. It does not change `impl/` / `proto/` by itself. Agents MUST NOT set `state = "AUTHORIZED"` or forge `human_audit`. Experiment `record_001` / `record_002` are immutable; later measurement = new `record_00N` only.

---

## JIT skill dispatch (mandatory format)

```text
[JIT] Load skills ...                         # gate, always first
[JIT: skill_a + skill_b] Do census/contract…  # when that step needs those skills
[JIT: none — …] Prose-only / no contract edit # explicit when skills N/A
```

| Alias | Skill path under `.cursor/skills/` |
|-------|--------------------------------------|
| `shared-gate` | `rg-shared-gate-and-lawpack/SKILL.md` (Ch 3.0 `valid_read`, pair-scan) |
| `prg` | `rg-prg-paradigm/SKILL.md` (Ch 3.1) |
| `rg` | `rg-rg-paradigm/SKILL.md` (Ch 3.2) |
| `trg` | `rg-trg-paradigm/SKILL.md` (Ch 3.3) |

**Sec. 2.1 order (never impl-first):**

```text
census / .rg  ->  .trg  ->  impl/  ->  test/
```

---

## Compliance locks (global)

1. JIT skill-first before any `.prg` / `.rg` / `.trg` prescription or edit.
2. Never whitelist `impl/memory_layout/**` on `proto/modeling/array_matrix_multiply/array_matrix_multiply.rg`.
3. Never forge `AUTHORIZED` / `human_audit`.
4. `conn_planner_memory` mediates only SPACE endpoints `@P_planner` and `@P_memory_layout` (+ SSOT bindings). No Domain business logic. No third Domain.
5. **Opaque public surface (locked):**
   - `impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp` — SSOT + `std::shared_ptr<void>` (+ std headers) only; **no** `memory_layout` includes.
   - New companion `protocol_adapt_forward.cpp` — owns `memory::WorkspacePool`, includes memory headers, implements opaque API.
   - `PLANE_PRG` `impl_file` / `.rg` `target_node` remain `protocol_adapt_forward.hpp` (Matmul `.hpp`+`.cpp` pattern).
6. Modeling uses only `CROSS_PLANE_CONNECTOR` / `SSOT_TYPE_REF` / same-plane PORT rows already (or newly) declared for **connector/SSOT/same-plane** targets — never memory Domain paths.
7. Numerical / dtype / zero-extent parity: Pixi gtest **8/8** must stay green.
8. Host `/usr` is not SSOT; build/test under Pixi `impl/packaging/env_recipe_define/pixi.toml`.

### Locked opaque API sketch (connector)

```text
std::shared_ptr<void> create_workspace();
ssot::ErrorCode adapt_forward_materialize(plan, keep_alive, &lease);
ssot::ErrorCode adapt_forward_materialize_zero(plan, keep_alive, &lease);
void* acquire_scratch(keep_alive, nbytes);
```

Symbols on `.rg` `[[interfaces]]` must match exports. Modeling never names `memory::WorkspacePool`.

### Connector → endpoint Domain imports (honesty)

Connector ADAPTER `.cpp` MAY include `@P_memory_layout` (and planner as needed) for protocol mediation (Sec. 1.1.2 / 1.1.3). Those includes MUST appear on connector `.rg` `[[allowed_imports]]`.

- Do **not** label Domain endpoint paths as `SAME_PLANE_PORT` (false plane).
- Lawful mediation rows: list endpoint public headers with `bond_id = "conn_planner_memory"` and reason stating SPACE-registered connector mediation into `@P_memory_layout` (closed `source_kind` for this mediation edge: use `CROSS_PLANE_CONNECTOR` with that `bond_id`, meaning the registered connector authorizes the endpoint reach — not a Domain↔Domain bypass).
- SSOT types: `SSOT_TYPE_REF` + registered `binding_id`.
- Intra-connector schema PORT: `SAME_PLANE_PORT` + `edge_fwd_to_schema` (already present).
- `banned_ast` on connector: keep `SHARED_MUTABLE_GLOBAL`; include `DOMAIN_BUSINESS_LOGIC`; interpret `CROSS_PLANE_DIRECT_IMPORT` as forbidding **unauthorized** Domain reach / non-endpoint Domains — not forbidding listed endpoint mediation.

---

## G0 — Gate (before any knife)

### G0.1 JIT load skills

| Field | Value |
|-------|-------|
| Cite | On-Demand Skill Dispatch; Sec. 1.1.8 / Sec. 2.1 |
| JIT | `[JIT] Load shared-gate + prg + rg + trg` |
| Files | `.cursor/skills/*/SKILL.md` |
| Steps | Read all four skills before any contract-shaped edit |
| Accept | Agent can cite Sec. 3.0.1 pair-scan, `.rg` Core tables, `.trg` 12 keys, `PLANE_PRG` census columns |
| Forbidden | Jumping to `impl/` first; inventing contract keys |

### G0.2 DRAFT / Pixi precondition

| Field | Value |
|-------|-------|
| Cite | Sec. 1.1.6–1.1.7; packaging Slice-1 gate |
| JIT | `[JIT: none — env check]` |
| Files | touched `.prg`/`.rg` `state`/`human_audit`; `impl/packaging/env_recipe_define/pixi.toml` |
| Steps | Confirm `DRAFT`+`PENDING`; `pixi run --manifest-path … verify_env` |
| Accept | Env OK; no AUTHORIZED stamps |
| Forbidden | Host toolchain as SSOT; forging AUTHORIZED |

---

## P0 — Severe violations (must close for compliance)

### V1 — Remove modeling Domain→memory includes

| Field | Value |
|-------|-------|
| Cite | Sec. 1.1.2 `ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION` |
| JIT | `[JIT: none after modeling .rg verified]` for `.cpp`; contracts via C1/V2 |
| Evidence | `impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp` L7–L8 |
| Files | `array_matrix_multiply.cpp` |
| Steps | Delete `#include` of `arena_workspace_pool.hpp` and `layout_format_contract.hpp` after opaque connector API exists |
| Accept | `rg 'memory_layout/' impl/modeling` empty |
| Forbidden | Replacing with other `impl/memory_layout/**` includes |

### V2 — Contract union: modeling includes ⊆ `.rg` whitelist

| Field | Value |
|-------|-------|
| Cite | Sec. 1.1.5 residual annihilation; Sec. 1.1.1 unauthorized import; `.rg` `banned_ast` includes `CROSS_PLANE_DIRECT_IMPORT` |
| JIT | `[JIT: rg]` |
| Files | `proto/modeling/array_matrix_multiply/array_matrix_multiply.rg` |
| Steps | After V1/C3, verify every remaining `#include` has a matching `[[allowed_imports]]` row; keep ban token |
| Accept | Manual include↔whitelist diff clean; no memory Domain rows added |
| Forbidden | Adding `impl/memory_layout/**` to modeling `[[allowed_imports]]` to “legalize” the leak |

### V3 — No `memory::WorkspacePool` on modeling surface

| Field | Value |
|-------|-------|
| Cite | Sec. 1.1.2 / 1.1.3; connector mediates; Domain must not name foreign Domain concrete types |
| JIT | `[JIT: rg]` for interfaces if needed; `[JIT: none]` for `.cpp` after `.rg` valid |
| Files | `array_matrix_multiply.{hpp,cpp}`; connector opaque API |
| Steps | Replace `std::make_shared<memory::WorkspacePool>()` / `pool.acquire` with `create_workspace` / `acquire_scratch`; keep `std::shared_ptr<void> keep_alive` |
| Accept | `rg 'WorkspacePool|memory::' impl/modeling` empty |
| Forbidden | Typed `WorkspacePool` in modeling via transitive connector header includes (hence opaque `.hpp`) |

### C1 — Connector `.rg` honesty + interfaces

| Field | Value |
|-------|-------|
| Cite | Sec. 3.2.0 `[[allowed_imports]]` / `[[interfaces]]`; Sec. 1.1.5 |
| JIT | `[JIT: rg]` (+ `[JIT: prg]` only if `[[sites]]` / edges change — prefer **no** census rename this pass) |
| Files | `proto/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.rg` |
| Steps | 1) Add `[[interfaces]]` for opaque API symbols. 2) Add `[[allowed_imports]]` for memory headers used by `.cpp` + existing schema PORT + SSOT as needed. 3) Keep `state=DRAFT`, `human_audit=PENDING`, `target_node=protocol_adapt_forward.hpp` |
| Accept | `valid_read` shape: Core tables present; every `.cpp` Domain include listed |
| Forbidden | Impl-first; inventing `source_kind`; `SAME_PLANE_PORT` for cross-plane Domain paths |

### C2 — Connector bans / mediation scope

| Field | Value |
|-------|-------|
| Cite | Sec. 1.1.2–1.1.3; connector `plane_law_pack` vocabulary `DOMAIN_BUSINESS_LOGIC` |
| JIT | `[JIT: rg + shared-gate]` (vocabulary lives on PLANE_PRG section 0) |
| Files | connector `.rg` `banned_ast`; read `conn_planner_memory.prg` section 0 (edit `.prg` only if vocabulary gap — then `[JIT: prg]`) |
| Steps | Ensure bans cover Domain business logic; document endpoint-only import allowlist in reasons |
| Accept | No import of `@P_modeling` / `@P_kernel_backend` from this connector |
| Forbidden | Turning connector into a multi-plane bus |

### C3 — Opaque `.hpp` + mediating `.cpp`

| Field | Value |
|-------|-------|
| Cite | Sec. 1.1.2; Sec. 1.1.8 (`.rg` validated before impl write); Sec. 1.2.2 mirror |
| JIT | `[JIT: none for pure cpp after C1 .rg valid]`; add CMake source only under packaging graph (no new `.rg` if leaf stays `.hpp`) |
| Files | `protocol_adapt_forward.hpp`, new `protocol_adapt_forward.cpp`, `impl/packaging/build_graph_compose/CMakeLists.txt` (list `.cpp` on the library that compiles connectors / modeling link path) |
| Steps | 1) Strip memory includes from `.hpp`; declare opaque API. 2) Implement in `.cpp` with `WorkspacePool`. 3) Wire `.cpp` into CMake so it links. 4) Mirror: no new proto site dir required if same site stem |
| Accept | Modeling TU can include connector `.hpp` without seeing `memory_layout` macros/types; build succeeds under Pixi |
| Forbidden | Leaving `WorkspacePool&` in the public `.hpp` signature |

### C4 — Rebuild `.trg` + pair-scan

| Field | Value |
|-------|-------|
| Cite | Sec. 3.3.0; Sec. 3.0.1 `ERR_ORPHAN_RG_TRG_PAIR`; Sec. 1.1.5 `caller_symbol` on `.rg` |
| JIT | `[JIT: trg + shared-gate]` |
| Files | `protocol_adapt_forward.trg`, `array_matrix_multiply.trg` (and any other touched pairs) |
| Steps | Rebuild `source_digest = sha256:…` of entry file; fill 12-key `[[edges]]` for registered symbols; pair-scan same-stem |
| Accept | No orphan pairs; digests match; no `bond_id = "UNDECLARED"` |
| Forbidden | Handoff claim with `sha256:PENDING_IMPL` while asserting real spans |

---

## P1 — Logic flaws (fold into P0 where identical)

### L1 — Dead `layout_format_contract` include

| Field | Value |
|-------|-------|
| Cite | Sec. 1.1.5 residual (unused import still drift) |
| JIT | Covered by **V1** |
| Accept | Include gone |
| Forbidden | Keeping unused include “for later” |

### L2 — Ownership inversion (modeling creates pool)

| Field | Value |
|-------|-------|
| Cite | Memory plane owns arenas; connector mediates |
| JIT | Covered by **V3 + C3** |
| Accept | Pool constructed only in connector `.cpp` |
| Forbidden | `make_shared<WorkspacePool>` in modeling |

### L3 — Promote scratch bytes in wrong plane

| Field | Value |
|-------|-------|
| Cite | Bytes = memory plane; dtype cast may stay in modeling |
| JIT | `[JIT: none after C1]` for modeling cast loops using `acquire_scratch` |
| Files | `array_matrix_multiply.cpp` |
| Steps | Keep `cast_copy` / promote logic; allocate via `acquire_scratch(keep_alive, nbytes)` |
| Accept | No `pool.acquire` in modeling |
| Forbidden | Modeling-local `new`/`vector` as secret second arena for promote (defeats ArenaLease story) |

### L4 — Connector `.rg` under-declares memory includes

| Field | Value |
|-------|-------|
| Cite | Sec. 1.1.5 |
| JIT | Covered by **C1** |
| Accept | Adapter AST includes ⊆ connector whitelist |
| Forbidden | Honest `.cpp` + silent `.rg` |

### L5 — Fat `cytnx_connectors` INTERFACE (enabler)

| Field | Value |
|-------|-------|
| Cite | Soft fail-closed vs Sec. 1.1.2 intent |
| JIT | `[JIT: none — defer]` |
| Fix | **O1** (must not block P0 close) |
| Accept | Documented; P0 can complete with opaque headers even before split |
| Forbidden | Blocking V1–C4 on CMake split |

---

## P2 — Optimizations (later passes; fully specified)

### O1 — Split `cytnx_connectors` INTERFACE

| Field | Value |
|-------|-------|
| Cite | Raise Boundary Trip / Drift; packaging `build_graph_compose` |
| JIT | `[JIT: none]` for CMake-only; `[JIT: rg]` if new connector import edges appear |
| Files | `impl/packaging/build_graph_compose/CMakeLists.txt` |
| Steps | Per-connector targets; `cytnx_modeling` PRIVATE-links only needed connectors |
| Accept | Modeling does not get blanket link of unused plane libs |
| Forbidden | Re-aggregating into one fat INTERFACE |

### O2 — Negative compile / include-graph gate

| Field | Value |
|-------|-------|
| Cite | Boundary Trip Precision |
| JIT | `[JIT: none]` for test harness; optional `[JIT: rg]` if documenting ban |
| Files | new negative test or script under `test/` or packaging |
| Steps | Fail if `impl/modeling/**` includes `impl/memory_layout/**` |
| Accept | Gate red on injected leak; green on post-P0 tree |
| Forbidden | Gate that only warns |

### O3 — Thin Pixi CI

| Field | Value |
|-------|-------|
| Cite | Draft Autonomy |
| JIT | `[JIT: none]` |
| Files | CI workflow only if registered on SPACE_PRG `[[root_entry_hubs]]` when added |
| Steps | configure/build + 8 gtests under Pixi |
| Accept | CI green on DRAFT wedge |
| Forbidden | Unregistered wild root CI file (Sec. 1.2.2) |

### O4 — Normalize DUMMY mirrors

| Field | Value |
|-------|-------|
| Cite | Sec. 1.2.2 DUMMY rights |
| JIT | `[JIT: none]` |
| Files | packaging / ssot `DUMMY.md` vs `test_*.md` |
| Steps | One candid DUMMY style per pure site |
| Accept | No contradictory dual narratives |
| Forbidden | Deleting mirrors |

### O5 — Thin `test/e2e/` Matmul trace

| Field | Value |
|-------|-------|
| Cite | Sec. 1.2.2 e2e lattice |
| JIT | `[JIT: none]` after P0 |
| Files | `test/e2e/…` |
| Steps | Cross-plane dynamic trace for Matmul path |
| Accept | Runs under Pixi |
| Forbidden | e2e before V1 closed (masks leak) |

### O6 — Pair-scan + real SHA before AUTHORIZED ask

| Field | Value |
|-------|-------|
| Cite | Sec. 3.0.1; Sec. 2.2 |
| JIT | `[JIT: shared-gate + trg]` |
| Steps | Full pair-scan; no PENDING_IMPL digests on handoff-claimed sites |
| Accept | Clean pair-scan report |
| Forbidden | Asking Tier-0 with dishonest `.trg` |

### O7 — Tier-0 freeze checklist (doc)

| Field | Value |
|-------|-------|
| Cite | Sec. 2.2 |
| JIT | `[JIT: none — doc]` |
| Files | new short checklist under `docs/refactoring/` |
| Steps | SPACE census + Matmul `.rg` + V1 closed + pair-scan |
| Accept | Checklist exists; still no agent AUTHORIZED |
| Forbidden | Agent stamping AUTHORIZED |

### O8 — New experiment re-score record

| Field | Value |
|-------|-------|
| Cite | Experiment docs immutability |
| JIT | `[JIT: none — new record only]` |
| Files | `cytnx_experiment_docs/record_00N_….md` + README index |
| Steps | After knives, re-score six metrics; cite `record_001` read-only |
| Accept | New id; `record_001` untouched |
| Forbidden | Rewriting `record_001` §F |

---

## Future CODE-PASS todos (execute only on separate request)

Same JIT format. Order is normative.

```text
1. [JIT] Load shared-gate + prg + rg + trg
2. [JIT: rg (+ prg if sites/edges change)] census-connector-rg          # C1, C2, L4
3. [JIT: trg] bootstrap/update connector .trg stub if interfaces change before impl  # Sec 2.1
4. [JIT: none for pure cpp after .rg valid_read] impl-connector-opaque-hpp-cpp       # C3
5. [JIT: rg] verify-modeling-rg-no-memory-whitelist                                   # V2
6. [JIT: none after .rg] impl-modeling-drop-memory-includes + acquire_scratch         # V1, V3, L1–L3
7. [JIT: trg + shared-gate] rebuild-trg-pair-scan                                     # C4
8. [JIT: none] gtest-8-of-8-pixi
9. Later: [JIT: …] O1, O2, O3, O4, O5, O6, O7, O8 each tagged
```

```mermaid
flowchart LR
  jit["JIT_load_skills"]
  connRg["census_connector_rg"]
  connTrg["connector_trg"]
  connImpl["connector_hpp_cpp"]
  modelRg["verify_modeling_rg"]
  modelImpl["rewrite_matmul_cpp"]
  modelTrg["rebuild_trg_pairscan"]
  gtest["pixi_gtest_8of8"]
  jit --> connRg --> connTrg --> connImpl --> modelRg --> modelImpl --> modelTrg --> gtest
```

---

## Success criteria (P0 closed)

- [ ] CODE-PASS started with `[JIT] Load` of four skills
- [ ] `rg 'memory_layout/' impl/modeling` empty
- [ ] `rg 'WorkspacePool|namespace memory' impl/modeling` empty (adjust pattern if false positives)
- [ ] Modeling `.rg` has **no** `memory_layout` whitelist rows
- [ ] Connector `.hpp` has **no** `memory_layout` includes
- [ ] Connector `.rg` lists endpoint mediation imports used by `.cpp`
- [ ] Paired `.trg` rebuilt; Sec. 3.0.1 pair-scan clean for touched sites
- [ ] Pixi `[  PASSED  ] 8 tests.`
- [ ] All touched contracts remain `DRAFT` / `PENDING`
- [ ] `record_001` / `record_002` not rewritten

---

## How to re-run gtest under Pixi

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
