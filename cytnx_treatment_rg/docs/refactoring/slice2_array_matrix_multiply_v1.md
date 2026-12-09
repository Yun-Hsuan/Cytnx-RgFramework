# Slice-2: Strangler `array_matrix_multiply` (v1 Restart)

English census / checklist for unlabeled CPU Matmul under RFC 1.9 DRAFT.
Extends the packaging/Pixi env gate; does **not** wipe `@P_packaging` / Pixi.

## Dev environment (mandatory)

| Item | Host (NOT SSOT) | Pixi (project SSOT) |
|------|-----------------|---------------------|
| Path | `/usr/bin/...` | `impl/packaging/env_recipe_define/.pixi/envs/default/bin/...` |
| g++ | Ubuntu 13.3 | conda-forge 14.4 |
| cmake | 3.28 | 3.31.x |
| OpenBLAS | often absent | 0.3.34 openmp |

```bash
export PATH="$HOME/.pixi/bin:$PATH"
MAN=impl/packaging/env_recipe_define/pixi.toml
pixi run --manifest-path "$MAN" verify_env
pixi shell --manifest-path "$MAN"   # build and test only inside
```

Forbidden: host `/usr` toolchain as project SSOT; fat baseline `pixi.toml`; `@P_presentation` / `@P_persistence` this edition.

## SPACE census (this wedge)

### Planes

| plane_id | prg | notes |
|----------|-----|-------|
| `@P_ssot` | `proto/ssot/ssot_schema_catalog.prg` | inert types |
| `@P_packaging` | `proto/packaging/packaging_build_graph.prg` | env + vendor BLAS |
| `@P_modeling` | `proto/modeling/modeling_domain_shell.prg` | owns `array_matrix_multiply` |
| `@P_planner` | `proto/planner/planner_control_path.prg` | eager 1-op plan |
| `@P_memory_layout` | `proto/memory_layout/memory_layout_arena.prg` | Dense + ArenaLease |
| `@P_kernel_backend` | `proto/kernel_backend/kernel_backend_dispatch.prg` | BLAS / native |

### Connectors

| connector_id | from -> to |
|--------------|------------|
| `conn_packaging_backend` | packaging -> kernel_backend |
| `conn_modeling_planner` | modeling -> planner |
| `conn_planner_memory` | planner -> memory_layout |
| `conn_planner_backend` | planner -> kernel_backend |
| `conn_memory_backend` | memory_layout -> kernel_backend |
| `conn_modeling_backend` | modeling -> kernel_backend (hot) |

### SSOT bindings

`bind_packaging_ssot`, `bind_modeling_ssot`, `bind_planner_ssot`, `bind_memory_ssot`, `bind_kernel_ssot`, plus connector binds as needed.

## Sites (strangler set)

### `@P_ssot` (PORT)

`schema_build_define`, `schema_dtype_define`, `schema_device_define`, `schema_error_define`, `schema_handle_define`, `schema_layout_define`, `schema_network_define`

### `@P_packaging`

Keep: `env_recipe_define`, `version_manifest_sync`, `build_preset_define`, `build_graph_compose`  
Add: `vendor_probe_contract` (PORT), `vendor_blas_resolve` (ADAPTER)

### `@P_modeling`

`modeling_graph_compose` (ADAPTER), `dtype_promote_resolve` (DOMAIN_CORE), **`array_matrix_multiply` (DOMAIN_CORE)**, `planner_submit_contract` (PORT), `backend_launch_contract` (PORT)

### `@P_planner`

`planner_pipeline_compose`, `plan_signature_cache`, `layout_backend_negotiate`, `memory_arena_plan`, `layout_plan_contract`, `backend_plan_contract`

### `@P_memory_layout`

`memory_layout_compose`, `layout_format_contract`, `layout_dense_contiguous`, `arena_workspace_pool`, `arena_lease_issue`, `memory_host_allocate`

### `@P_kernel_backend`

`backend_dispatch_compose`, `kernel_family_contract`, `plan_schedule_bind`, `op_fastpath_execute`, `kernel_dense_blas`, `kernel_host_native`

### Each connector

`protocol_schema_define` (PORT), `protocol_adapt_forward` (ADAPTER), `protocol_adapt_reverse` (ADAPTER)

## Behavior path

1. Cold: `array_matrix_multiply` -> `conn_modeling_planner` -> planner eager plan -> `conn_planner_memory` ArenaLease (zero-fill if zero-extent).
2. Hot (only if m,n,k > 0): `conn_modeling_backend` -> `op_fastpath_execute` (BLAS float/double; native integer).
3. Owned result surface: SSOT `DenseBufferView` (`Dtype` + `LayoutDesc` + `BufferHandle`); bytes owned by `@P_memory_layout`. No modeling-local Tensor.

## Parity vs baseline (Slice-2b)

| Case | Baseline file | Treatment assert |
|------|---------------|------------------|
| Smoke 2x2 | `artifact_smoke_test.py` | `[[19,22],[43,50]]` Int64/Float64 |
| wide/narrow signed Int64 | `integer_matmul_cases.h` | same product vectors |
| Float32 x Float64 Matmul | `DtypePromotion` spirit | out dtype Float64, values 19/22/43/50 |
| Zero inner `{2,0}x{0,3}` | `Zero_extent_test.cpp` | shape `{2,3}` Double zeros |
| Empty rows `{0,2}x{2,3}` | `Zero_extent_test.cpp` | shape `{0,3}` nbytes 0 |

```bash
export PATH="$HOME/.pixi/bin:$PATH"
MAN=impl/packaging/env_recipe_define/pixi.toml
pixi run --manifest-path "$MAN" -- cmake --preset openblas-cpu
pixi run --manifest-path "$MAN" -- cmake --build --preset openblas-cpu
pixi run --manifest-path "$MAN" -- \
  ./build/openblas-cpu/impl/packaging/build_graph_compose/array_matrix_multiply_test
```

## Non-goals

No UniTensor/permute/labels/GPU/pybind/persistence/AUTHORIZED; no modeling-local Tensor.

## Acceptance

- 3-mirror for every minted site; 3-segment stems.
- Build/test only via Pixi.
- Runnable unlabeled CPU Matmul through `array_matrix_multiply` (DRAFT) with Slice-2b parity table green.
