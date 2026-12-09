# Architecture Skeleton v2 (Discussion Gate)

Status: DRAFT for human discussion before full `refactoring_plan_2.0.md`.
Governing law: RFC 1.9 (`.cursor/rules/rg-01|02|03`, Part 3 skills on demand).
HPC north star: preserve cold/hot split, ArenaLease, zero-DTO hot path, layout x backend elasticity, packaging plane.
Evidence: `docs/refactoring/baseline_scan_evidence_v2.md`.
Source plan: `docs/refactoring/refactoring_plan_1.0.md`.

---

## 1. Dual acceptance criteria

1. **HPC**: zero per-op DTO / alloc on leased Arena hot path; thin abstractions on hot path; add layout or kernel family without rewriting modeling physics; numerical/ABI red lines unchanged.
2. **RFC 1.9**: SPACE-root `proto/|impl/|test/`; `proto/root_space_bind.prg`; sites = `.rg`+`.trg` only; roles in `{DOMAIN_CORE, PORT, ADAPTER}`; `plane_law_pack` 0-6 in top `PLANE_PRG`; SSOT via `[[ssot_bindings]]`.

---

## 2. Spirit + RFC gap ledger (1.0 scored)

| Axis | 1.0 | Verdict | v2 action |
|------|-----|---------|-----------|
| Hot-path zero-DTO / Arena | Strong | KEEP | Preserve connectors and sequences |
| Abstraction cold vs hot | Strong | KEEP | Ban hot-path PORT chatter |
| Topo elasticity (layout x backend) | Strong | KEEP | Keep Sec.15 scenarios; legal roles |
| Topo completeness | Partial | REWRITE | Fix SSOT binding model; add `test/`; legal roles; connector sites |
| Packaging / SDK install | Present | STRENGTHEN | Re-root under 3-mirror + `[[root_entry_hubs]]`; scan-backed |
| Dev-env Pixi/Conda | Present | KEEP | Do not shrink `env_recipe_define` |
| Version / release authority | Present | KEEP | Single-source `BuildManifest`; kill tmp flags |
| RFC 1.9 mount syntax | Non-compliant | REWRITE | See violation list below |

### RFC 1.9 violations to cut/rewrite (from 1.0)

1. Per-plane `{impl,proto}/` roots -> SPACE 3-mirror.
2. `cytnx_treatment_rg.prg` / `GLOBAL_PRG` -> `proto/root_space_bind.prg` (`SPACE_PRG`).
3. Site `.prg` trinity -> site `.rg`+`.trg` only; `PLANE_PRG` per plane/subplane.
4. Illegal roles: `COMPOSITION_ROOT`, `DATA_SCHEMA`, `UI_SHELL` -> `{DOMAIN_CORE, PORT, ADAPTER}`.
5. `conn_packaging_ssot` as behavioral connector -> `[[ssot_bindings]]` (no physical connector for SSOT type refs).
6. `law_*/SKILL.md` as plane laws -> embed sections 0-6 in top `PLANE_PRG`.
7. `#[space_registry]` / `#[connector_registry]` / old `A.*`/`B.*` cites -> TOML + Sec.1.1/1.2/Part 2.
8. Missing `test/` mirror narrative and DRAFT test rights.

---

## 3. SPACE 3-mirror layout (target)

```text
cytnx_treatment_rg/
|-- proto/
|   |-- root_space_bind.prg                    # sole SPACE_PRG
|   |-- ssot/ssot_schema_catalog.prg + sites/
|   |-- packaging/packaging_build_graph.prg + sites/
|   |-- presentation/presentation_api_surface.prg + sites/
|   |-- modeling/modeling_domain_shell.prg + sites/
|   |-- planner/planner_control_path.prg + sites/
|   |-- memory_layout/memory_layout_arena.prg + sites/
|   |-- kernel_backend/kernel_backend_dispatch.prg + sites/
|   |-- persistence/persistence_codec_plane.prg + sites/
|   `-- connectors/<conn_id>/<conn_id>.prg + sites/
|-- impl/                            # 1:1 mirror of proto regions
|-- test/                            # 1:1 site mirrors + test/e2e/
|-- CMakeLists.txt                   # root_entry_hub -> impl/packaging/...
|-- CMakePresets.json
|-- pyproject.toml
|-- pixi.toml
|-- .cursor/rules|skills             # RFC 1.9 rules + Part 3 paradigm skills
`-- docs/refactoring/
```

### Proposed `[[root_entry_hubs]]` (DELEGATE_HUB unless noted)

| Hub | target_plane |
|-----|--------------|
| `CMakeLists.txt` | packaging |
| `CMakePresets.json` | packaging |
| `pyproject.toml` | packaging |
| `pixi.toml` | packaging |
| `.github/workflows/*` | packaging |
| `README.md` / `LICENSE` / `.gitignore` | NONE (INERT_META) |

---

## 4. Plane set (admission one-liners)

| Plane | Class | Admission |
|-------|-------|-----------|
| `@P_ssot` | SSOT | Inert pure DTO/handle/IR schemas; default site role PORT |
| `@P_packaging` | DOMAIN | Configure/build/install/package substrate; version + env authority |
| `@P_presentation` | DOMAIN | C++ facade + Python bindings + NumPy/diagram surfaces |
| `@P_modeling` | DOMAIN | Physics/math state: Bond, Symmetry, UniTensor, Network, LinOp |
| `@P_planner` | DOMAIN | Cold IR lowering, order, layout x backend negotiate, Arena plan |
| `@P_memory_layout` | DOMAIN | Sole owner of physical buffers, layouts, ArenaLease |
| `@P_kernel_backend` | DOMAIN | PlanExecutor + pluggable vendor kernel families |
| `@P_persistence` | DOMAIN | On-disk codecs `.cytnx/.cytn/.cyst/.cybd/.cysym/.net` |

No empty placeholder Domain planes. `tests/`/`example/`/`benchmarks/` live under SPACE `test/` (+ optional e2e), not as empty `@P_test`.

---

## 5. Connectors vs SSOT bindings

### `[[ssot_bindings]]` (read-only type refs; no Connector Plane directory)

Directed Domain/Connector -> `@P_ssot` edges, e.g.:

- `bind_packaging_ssot`, `bind_presentation_ssot`, `bind_modeling_ssot`,
  `bind_planner_ssot`, `bind_memory_ssot`, `bind_kernel_ssot`, `bind_persistence_ssot`,
  plus connector-local binds as needed.

### Domain↔Domain 1-to-1 Connector Planes (physical `proto/connectors/<id>/`)

| Connector id | Endpoints | Path class |
|--------------|-----------|------------|
| `conn_packaging_backend` | packaging <-> kernel_backend | build-time vendor props |
| `conn_packaging_presentation` | packaging <-> presentation | SDK/wheel staging |
| `conn_presentation_modeling` | presentation <-> modeling | API / PyLinOp handle |
| `conn_presentation_memory` | presentation <-> memory_layout | Storage/NumPy zero-copy |
| `conn_modeling_planner` | modeling <-> planner | cold NetworkIR / PlanHandle |
| `conn_planner_memory` | planner <-> memory_layout | LayoutCap / MemoryArenaPlan |
| `conn_planner_backend` | planner <-> kernel_backend | KernelCap / KernelSchedule |
| `conn_memory_backend` | memory_layout <-> kernel_backend | cold-once ArenaLease bind |
| `conn_modeling_backend` | modeling <-> kernel_backend | **hot** execute(PlanHandle) |
| `conn_modeling_persistence` | modeling <-> persistence | metadata I/O |
| `conn_memory_persistence` | memory_layout <-> persistence | raw byte streaming |

Dropped vs 1.0: `conn_packaging_ssot` (replaced by `[[ssot_bindings]]`).

Cardinality: **11 Connector Planes** + N ssot bindings (was 12 connectors including SSOT).

---

## 6. Cold / hot runtime (HPC invariant)

```mermaid
sequenceDiagram
  participant Pres as presentation
  participant Model as modeling
  participant Plan as planner
  participant Mem as memory_layout
  participant Kern as kernel_backend

  Note over Pres,Kern: COLD once per signature
  Pres->>Model: Launch network
  Model->>Plan: NetworkIRSpec
  Plan->>Mem: LayoutCapability
  Plan->>Kern: KernelCapability
  Plan->>Plan: lower order negotiate arena
  Plan->>Mem: MemoryArenaPlan
  Mem->>Kern: ArenaLease once
  Plan->>Kern: bind KernelSchedule
  Plan-->>Model: PlanHandle

  Note over Pres,Kern: HOT sweeps zero multi-layer DTO
  loop DMRG_TDVP_iTEBD
    Model->>Kern: execute PlanHandle plus BufferHandles
  end
```

Invariant: `conn_memory_backend` is cold-once. Hot path uses `conn_modeling_backend` only.

---

## 7. Packaging / version / env ownership map

| Concern | Site (legal role) | Baseline absorption |
|---------|-------------------|---------------------|
| Modular build graph | `build_graph_compose` ADAPTER | root `CMakeLists.txt` thin hub + per-plane targets |
| Presets | `build_preset_define` DOMAIN_CORE | `CMakePresets.json` |
| Version authority | `version_manifest_sync` DOMAIN_CORE | `version.cmake`, bump/check scripts -> `BuildManifest` |
| Codegen / boostraps | `schema_codegen_run` DOMAIN_CORE | `src/backend/boostraps/*` (DTO projection optional tooling; SSOT remains binding source) |
| Vendor probe PORT | `vendor_probe_contract` PORT | private props to kernel only |
| BLAS/MKL/ARPACK | `vendor_blas_resolve` ADAPTER | `CytnxBKNDCMakeLists.cmake`, MKL modules |
| CUDA/HPTT/cuTENSOR/cuQuantum | `vendor_accel_resolve` ADAPTER | Find* modules, arch defaults |
| C++ SDK install | `sdk_install_export` ADAPTER | `CytnxConfig.cmake.in`, install tree |
| Pip wheels | `wheel_package_assemble` ADAPTER | `pyproject.toml`, cibuildwheel tools |
| Stubs | `stub_type_generate` ADAPTER | `generate_stubs.py` |
| Pixi/Conda/dev env | `env_recipe_define` ADAPTER | `pixi.toml`, `conda_build/`, activate/run scripts |
| CI workflows | root hubs -> packaging | `.github/workflows/*` |

---

## 8. Role mapping cheat-sheet (illegal -> legal)

| 1.0 token | v2 default |
|-----------|------------|
| `DATA_SCHEMA` (SSOT) | `PORT` |
| `COMPOSITION_ROOT` | `ADAPTER` (composition/wiring root) |
| `UI_SHELL` | `ADAPTER` |
| Existing `PORT` / `DOMAIN_CORE` / `ADAPTER` | unchanged |

---

## 9. Site cardinality pressure test (targets)

| Plane | 1.0 claimed | v2 rule |
|-------|------------:|---------|
| ssot | 10 | 10 PORT sites; listed 1:1 |
| packaging | 11 | 11; compose=ADAPTER |
| presentation | 14 | 14; unmerge facades/ports |
| modeling | 27 | **Reconcile**: list compose + ports + M1-M4 so count matches |
| planner | 8 | 8; unmerge ports |
| memory_layout | 14 | 14; unmerge |
| kernel_backend | 14 | 14 |
| persistence | 9 | 9; unmerge |
| each connector | (missing) | Minimal census: protocol PORT + projection ADAPTER(s) as needed |

---

## 10. Open decisions for human sign-off

1. Confirm 8-plane set + cold Arena / hot PlanHandle split.
2. Confirm packaging stays CMake + scikit-build-core (vs Meson evaluation).
3. Confirm `@P_presentation` stays one plane (vs split native/script).
4. Confirm SSOT access via `[[ssot_bindings]]` only (no packaging SSOT connector plane); optional build codegen remains packaging-local tooling, not a substitute for bindings.
5. Confirm `conn_presentation_memory` retained for public Storage / NumPy zero-copy (#941).
6. Confirm Gncon / FermionNetwork stub / dead torch branch disposition.
7. Confirm modeling site count reconciliation strategy (raise listed sites to 27 vs lower claim to measured list).
8. Confirm 11 Domain connectors + ssot bindings cardinality.

---

## 11. Gate

**Discussion gate**: initially required human ratification. Superseded when the user explicitly directed full plan implementation (complete all todos), authorizing expansion into `refactoring_plan_2.0.md`.

Full document must not shrink: baseline audit, per-plane DAGs, first-level maps, full site-by-site, connector contracts, HPC sequences, fracture matrix, migration gates, professor checklist -- all English, RFC 1.9 compliant, HPC invariants preserved.
