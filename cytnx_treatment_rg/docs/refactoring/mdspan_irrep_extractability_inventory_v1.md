# Cytnx mdspan / irrep Extractability Inventory

Document Status: DRAFT -- Analysis plan only (English ASCII)
Target: `cytnx_treatment_rg/`
Parent context: Arena ownership unify (live); Cytnx team reply on mdspan + Bond-to-irrep
Related: `docs/refactoring/refactoring_plan_2.0.md`, `docs/refactoring/addendum_phase_ab_geometry_control_plane_v1.md`

## Purpose

Answer whether the live RFC 1.9 tree, after Arena byte-ownership unify, makes
Cytnx-team goals (mdspan for low-level storage/views; Bond replaced by irrep)
cheaper by **deleting planes**. This document is inventory and risk only.
It does not implement mdspan or irrep, and does not edit `proto/` / `impl/` / `test/`.

## Verdict (locked)

**No: you do not get cleaner plane deletion.** Arena unify clarified ownership
seams; it did **not** mint a detachable Bond plane or an mdspan plane. Both
campaigns are **in-place replacements** of types and sites inside kept planes:

- **mdspan** replaces the **geometry view POD** (`ssot::RankNLayout` /
  `DenseBufferView` layout half), not `@P_memory_layout` (Arena still owns
  bytes) and not public `cytnx::Storage` (presentation 1D facade stays unless a
  later campaign says otherwise).
- **Bond -> irrep** replaces the **symmetry identity surface** (`cytnx::Bond` /
  `Symmetry` + `ssot::BondSpec` / `SymmetryKind`), which today is a **SITE**
  under `@P_presentation` plus modeling validators and SSOT tensor meta --
  **not** an independent `@P_`.

Destructive change is lawful at SITE/SSOT level; deleting `@P_presentation` or
`@P_memory_layout` would collapse the 3-mirror SPACE, not simplify the
campaigns.

---

## a. Live architecture operating logic

### Landing diagram

```mermaid
flowchart TD
  spacePrg["proto/root_space_bind.prg"] --> presentation["@P_presentation"]
  spacePrg --> modeling["@P_modeling"]
  spacePrg --> planner["@P_planner"]
  spacePrg --> memory["@P_memory_layout"]
  spacePrg --> kernel["@P_kernel_backend"]
  spacePrg --> ssot["@P_ssot"]
  spacePrg --> packaging["@P_packaging"]
  spacePrg --> connPM["conn_presentation_memory"]
  spacePrg --> connPlM["conn_planner_memory"]
  spacePrg --> connPMd["conn_presentation_modeling"]
  presentation -->|"CROSS_PLANE_CONNECTOR"| connPM
  connPM --> memory
  presentation -->|"CROSS_PLANE_CONNECTOR"| connPMd
  connPMd --> modeling
  modeling -->|"CROSS_PLANE_CONNECTOR"| connPlM
  planner -->|"CROSS_PLANE_CONNECTOR"| connPlM
  connPlM --> memory
  ssot -.->|"SSOT_TYPE_REF"| presentation
  ssot -.->|"SSOT_TYPE_REF"| modeling
  ssot -.->|"SSOT_TYPE_REF"| memory
  presentation --> bondSite["facade_bond_space"]
  presentation --> storageSite["facade_storage_bytes"]
  presentation --> layoutSite["facade_unitensor_layout"]
  ssot --> rankN["schema_layout_define RankNLayout"]
  ssot --> bondSpec["schema_tensor_define BondSpec"]
  memory --> pool["WorkspacePool ArenaLease"]
```

### Data path (post Arena unify)

1. **Geometry.** `ssot::RankNLayout` is the sole ND shape/mapper POD
   (`impl/ssot/schema_layout_define/`, contracted as
   `proto/ssot/schema_layout_define/`). Modeling results use
   `DenseBufferView = RankNLayout + BufferHandle`
   (`impl/ssot/schema_handle_define/`).
2. **Bytes.** Owned buffers issue only from `@P_memory_layout` via
   `WorkspacePool` / `ArenaLease`. Presentation never includes
   `impl/memory_layout/*`; it goes through
   `conn_presentation_memory`. Hot/cold ops go modeling -> planner ->
   `conn_planner_memory`.
3. **Public Storage.** `facade_storage_bytes` is a **1D compatibility facade**
   (standalone Arena own, or UniTensor-held view). It is not the ownership
   model.
4. **Bond / symmetry.** Not a plane. Lives as `facade_bond_space` (+ three
   fracture leaves: `bond_value_apply`, `symmetry_rule_apply`,
   `scalar_value_apply`) inside `@P_presentation` /
   `facade_public_surface`. SSOT carries inert `BondSpec` / `SymmetryKind` in
   `schema_tensor_define`. Modeling consumes via `bond_space_validate`,
   `symmetry_rule_validate`, block/fermion/identity sites.
5. **Execution substrate.** `@P_planner` + `@P_kernel_backend` (+ packaging)
   stay orthogonal to both mdspan and irrep campaigns.

### Live roots to cite

| Concern | Path |
|---------|------|
| SPACE census | `proto/root_space_bind.prg` |
| Presentation->memory Arena | `proto/connectors/conn_presentation_memory/` |
| Planner->memory Arena | `proto/connectors/conn_planner_memory/` |
| Presentation->modeling | `proto/connectors/conn_presentation_modeling/` |
| Bond SITE | `proto/presentation/facade_public_surface/facade_bond_space/` |
| Storage facade | `proto/presentation/facade_public_surface/facade_storage_bytes/` |
| Layout facade | `proto/presentation/facade_public_surface/facade_unitensor_layout/` |
| Geometry SSOT | `proto/ssot/schema_layout_define/` |
| Bond/Tensor SSOT | `proto/ssot/schema_tensor_define/` |
| Arena pool / lease | `proto/memory_layout/memory_layout_arena.prg` |

### SPACE snapshot (approximate)

- **7** Domain/SSOT planes: `@P_ssot`, `@P_packaging`, `@P_modeling`,
  `@P_planner`, `@P_memory_layout`, `@P_kernel_backend`, `@P_presentation`
- **8** cross-plane connectors (including `conn_presentation_memory`)
- **~117** census `[[sites]]` rows tree-wide (top planes + presentation
  subplane + kernel vendor subplanes + connector sites)

---

## b. Extractability census

What slicing already bought:

- Arena unify means mdspan need not invent a second ownership model.
- Orthogonality means Bond/irrep need not touch kernel BLAS wiring.
- Census-first contracts make **replacement lists enumerable** -- that is the
  real win, not plane deletion.

### Campaign A -- mdspan geometry view

| Bucket | Stems / surfaces | Action |
|--------|------------------|--------|
| Replace (type surface) | `schema_layout_define`; consumers of `RankNLayout` / `DenseBufferView.layout` across modeling dense/layout facades and presentation layout/shell | In-place SSOT + consumer rewrite to mdspan (or mdspan-backed POD). Keep Arena `BufferHandle` / `ArenaLease`. |
| Keep plane intact | `@P_memory_layout` (6 sites: `memory_layout_compose`, `layout_format_contract`, `layout_dense_contiguous`, `arena_workspace_pool`, `arena_lease_issue`, `memory_host_allocate`) | Byte ownership unchanged. |
| Keep facade | `facade_storage_bytes`; UniTensor shell buffer APIs | Storage stays presentation; optional later adapter over mdspan views. |
| Keep connectors | `conn_presentation_memory`, `conn_planner_memory` | Still mediate Arena; may retype wire DTOs only. |
| Not extractable as new plane | Inventing `@P_mdspan` without an ownership split | Adds connector tax without deleting RankNLayout consumers. |

**Rough blast radius (A):** SSOT layout + presentation layout/shell + modeling
dense/geometry-touching sites + planner layout contracts -- **order ~10-20
sites**, not whole planes.

### Campaign B -- Bond to irrep

| Bucket | Stems / surfaces | Action |
|--------|------------------|--------|
| Replace (presentation Bond surface) | `facade_bond_space` + `_topo_bond_value_apply` + `_topo_symmetry_rule_apply` (+ Scalar fracture stays or splits) | Destructive rewrite of public `cytnx::Bond` / `Symmetry` to irrep API. |
| Replace (SSOT identity) | `schema_tensor_define` (`BondSpec`, `SymmetryKind`, `TensorMeta.bonds[]`) | New inert irrep descriptors; reopen every `bind_*_tensor_ssot` / presentation SSOT consumer. |
| Rewrite consumers (modeling) | `bond_space_validate`, `symmetry_rule_validate`, `unitensor_identity_state`, `unitensor_block_operate`, `unitensor_fermion_operate`, `physics_operator_build`, plus `unitensor_block_decompose` / `unitensor_pair_contract` / dense meta paths | Sector/qnum algebra moves with the type change. |
| Coupled UniTensor doors | shell / layout / label / block / fermion / store / factory (and several PORT-to-bond facades) | Cannot "extract Bond plane" without first shrinking UniTensor Bond/qnums/sector public surface. |
| Keep | `@P_memory_layout`, kernel, packaging, Arena path | Orthogonal. |
| Not extractable today | Bond is **SITE-in-presentation**, not a Domain Plane | Minting `@P_symmetry` later is a **new** SPACE admission, not a free pull-out. |

**Rough blast radius (B):** 1 Bond SITE hub + 3 micro leaves + SSOT tensor
schema + ~8 modeling sites + ~10 UniTensor facades -- **cross-cutting**,
highest coupling risk.

### Plane classification (campaign lens)

| Plane | Campaign A (mdspan) | Campaign B (Bond->irrep) |
|-------|---------------------|--------------------------|
| `@P_ssot` | substrate (layout DTO replace) | keep-core (tensor/BondSpec replace) |
| `@P_memory_layout` | keep-core (bytes stay) | substrate |
| `@P_modeling` | keep-core / consumer rewrite | keep-core / consumer rewrite |
| `@P_planner` | keep-core (layout plan contracts) | substrate |
| `@P_kernel_backend` | substrate | substrate |
| `@P_packaging` | packaging | packaging |
| `@P_presentation` | presentation-facade (layout/shell) | presentation-facade (Bond SITE + UniTensor doors) |
| 8x `@P_conn_*` | substrate | substrate |

---

## Risk assessment

| Risk | Level | Why | Mitigation |
|------|-------|-----|------------|
| Treat campaigns as "delete planes" | High process | Deletes collapse SPACE mirrors / connectors / SSOT sinks | Replace types/sites; keep plane ids; reopen SPACE_PRG only if minting a new Domain Plane |
| mdspan without Arena keep-alive | High correctness | Use-after-free on views | mdspan must view `BufferHandle` / lease-backed bytes; keep `conn_*_memory` |
| Bond->irrep while UniTensor still exposes qnums/sectors | High API / parity | Block/fermion/iTEBD oracles sit on Bond-shaped public doors | Shrink or dual-run UniTensor Bond surface; Cross-Port lock fixtures below |
| SSOT `BondSpec` vs presentation `Bond` drift | Medium | Two layers today; irrep must update both or invent one SSOT + thin facade | Single inert SSOT irrep DTO; presentation adapter only |
| RankNLayout rename-only without stride/mdspan semantics | Medium perf/semantics | Baseline floor is row-major views | Align every layout/operator rewrite to baseline semantics and optimization floor |
| AUTHORIZED stamp during rewrite | Process | Tree is DRAFT; forging AUTHORIZED is forbidden | Stay DRAFT / PENDING through both campaigns |
| Scope merge A+B in one PR | High delivery | Orthogonal axes; fused blast radius | Sequence: Arena (done) -> mdspan view -> Bond/irrep; no joint plane deletion |

### Locked oracles that must survive both campaigns

Do not edit fixtures in this inventory. Cite only:

- Matmul locked products (presentation / modeling Matmul tests; e.g. `{19,22,43,50}`)
- Block oracle `161` (`test/modeling/unitensor_block_operate/`)
- Fermion oracle `32` (`test/modeling/unitensor_fermion_operate/`)
- Dense iTEBD: `abs(E - (-2.07854514)) < 1e-8` (`test/e2e/itebd_dense_tfim_test.cpp`)

---

## Non-goals

- Do not implement mdspan or irrep in this document's campaign.
- Do not mint `@P_symmetry` / `@P_mdspan` here.
- Do not SET_STATE AUTHORIZED or forge `human_audit`.
- Do not shrink the presentation admission inventory without a Tier-0 reopen
  campaign.
- Do not open a follow-on plan with `[[planes]]` removal as the first step.

## Gate for follow-on implementation plans

1. Separate Cursor plans for **mdspan** and for **Bond->irrep**.
2. Each plan opens with Sec. 2.1 census-first **SITE/SSOT replace**, not plane
   deletion.
3. mdspan plan keeps Arena ownership and `conn_*_memory`.
4. irrep plan lists UniTensor Bond/qnums/sector surface as explicit blast
   radius and names the locked oracles above as daylight gates.
