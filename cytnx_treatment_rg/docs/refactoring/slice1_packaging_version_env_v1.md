# Slice-1 Packaging / Version / Env Gate (v1)

English checklist for the **path-locked** packaging env gate.  
Hard stop: slim Pixi installed and verified activate-only. **Matmul / Slice-2 is deferred.**

## Workspace lock

```text
SPACE = cytnx_treatment_rg/   # only write here
```

Drift magnets (read-only; do **not** mint from them this pass):

- `docs/refactoring/architecture_skeleton_v2.md` (full 8-plane future map)
- `docs/refactoring/refactoring_plan_2.0.md` (full strangler)
- `../cytnx_baseline_snapshot/` (reference only; never copy fat `pixi.toml`)

## Allowlist tree (ONLY)

```text
cytnx_treatment_rg/
|-- .cursor/
|-- docs/                          # incl. this checklist
|-- .gitignore                     # INERT_META (ignore .pixi/)
|-- pixi.toml                      # thin DELEGATE_HUB -> packaging env recipe
|-- CMakeLists.txt                 # thin DELEGATE_HUB -> impl/packaging/
|-- CMakePresets.json              # thin DELEGATE_HUB -> packaging presets
|-- proto/
|   |-- root_space_bind.prg        # @P_ssot + @P_packaging only
|   |-- ssot/
|   |   |-- ssot_schema_catalog.prg
|   |   |-- schema_build_define/
|   |-- packaging/
|       |-- packaging_build_graph.prg
|       |-- env_recipe_define/
|       |-- version_manifest_sync/
|       |-- build_preset_define/
|       |-- build_graph_compose/
|-- impl/ssot/schema_build_define/
|-- impl/packaging/{env_recipe_define,version_manifest_sync,build_preset_define,build_graph_compose}/
|-- test/ssot/schema_build_define/
|-- test/packaging/<same 4 sites>/
```

Env install artifact (project-local, not host):

```text
impl/packaging/env_recipe_define/.pixi/   # created by pixi install on authority manifest
```

## SPACE census lock

| Key | This pass |
|-----|-----------|
| `[[planes]]` | `@P_ssot`, `@P_packaging` only |
| `[[cross_plane_connectors]]` | empty |
| `[[ssot_bindings]]` | `bind_packaging_ssot` only |
| `[[root_entry_hubs]]` | `pixi.toml`, `CMakeLists.txt`, `CMakePresets.json`, `.gitignore` |

## Packaging sites (roles)

| Site | Role | Authority leaf |
|------|------|----------------|
| `env_recipe_define` | ADAPTER | `impl/packaging/env_recipe_define/pixi.toml` |
| `version_manifest_sync` | DOMAIN_CORE | `impl/packaging/version_manifest_sync/version.cmake` |
| `build_preset_define` | DOMAIN_CORE | `impl/packaging/build_preset_define/CMakePresets.json` |
| `build_graph_compose` | ADAPTER | `impl/packaging/build_graph_compose/CMakeLists.txt` |

SSOT site: `schema_build_define` (PORT, inert `BuildManifest` types).

## Slim Pixi pins (conda-forge)

Authority manifest: `impl/packaging/env_recipe_define/pixi.toml`.

| Package | Pin intent |
|---------|------------|
| `python` | `3.10.*` |
| `ca-certificates` | recent conda-forge |
| `c-compiler` / `cxx-compiler` | conda-forge toolchain meta-packages |
| `cmake` | `>=3.31,<4` |
| `ninja` | `>=1.11` |
| `openblas` / `libopenblas` | `openmp*` build |
| `libblas` / `liblapack` / `liblapacke` | `*openblas` |
| `gtest` | present |

**Out of scope this gate:** CUDA, MKL, dual-BLAS, ARPACK, HPTT, full baseline matrix, fat baseline `pixi.toml`.

Platform this gate: `linux-64` only (WSL2 verify path).

## Hub vs plane ownership

| Path | Kind | Rule |
|------|------|------|
| `/pixi.toml` | DELEGATE_HUB | No package pins; forwards to packaging env recipe via `--manifest-path` / tasks |
| `/CMakeLists.txt` | DELEGATE_HUB | `add_subdirectory(impl/packaging/build_graph_compose)` only |
| `/CMakePresets.json` | DELEGATE_HUB | `include` packaging presets only |
| `impl/packaging/env_recipe_define/pixi.toml` | plane authority | Real deps + verify tasks |

## Activate-only (no host pollution)

Allowed:

```bash
# Preferred: hub trampoline tasks
pixi run --manifest-path pixi.toml env_install
pixi run --manifest-path pixi.toml cmake_ver
pixi run --manifest-path pixi.toml cxx_ver

# Or call authority manifest directly
pixi install --manifest-path impl/packaging/env_recipe_define/pixi.toml
pixi run --manifest-path impl/packaging/env_recipe_define/pixi.toml cmake --version
pixi shell --manifest-path impl/packaging/env_recipe_define/pixi.toml
```

Forbidden as project toolchain SSOT:

- `apt install` gcc/cmake/OpenBLAS for this gate
- Assuming bare host `g++` / `cmake` without Pixi
- Writing packages into user/system PATH as the workflow

## Verify checklist

1. `pixi install --manifest-path impl/packaging/env_recipe_define/pixi.toml` succeeds.
2. Inside env: `cmake --version`, `c++ --version` (or `g++`), OpenBLAS discoverable (`pkg-config --libs openblas` or `echo $PREFIX` libs).
3. Outside Pixi: project docs do **not** treat host toolchain as supported build path.
4. Tree contains **no** `modeling|planner|memory_layout|kernel_backend|connectors|presentation|persistence` under `proto|impl|test`.
5. **STOP.** Do not mint Slice-2 / `array_matrix_multiply`.

## Forbidden paths this pass

- `proto|impl|test/{modeling,planner,memory_layout,kernel_backend,presentation,persistence}/`
- `proto|impl|test/connectors/`
- Sites: `array_matrix_multiply`, `vendor_*`, any kernel/planner/memory site
- Sibling group writes (`cytnx_baseline_snapshot`, `cytnx_control_plain`, …)

## Deferred

After human OK on this gate, open a **separate** Slice-2 Matmul plan for `array_matrix_multiply` and downstream planes/connectors.
