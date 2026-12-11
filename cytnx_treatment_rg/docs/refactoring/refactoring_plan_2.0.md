# Cytnx HPC Architecture and Refactoring Specification (rg-framework Edition)

Version: 2.0
Document Status: DRAFT -- Architecture and Refactoring Specification for Academic and Engineering Review (No Implementation Code Written)
Target Group Directory: `cytnx_treatment_rg/`
Read-Only Reference Baseline: `cytnx_baseline_snapshot/`
Companion Artifacts: `docs/refactoring/baseline_scan_evidence_v2.md`, `docs/refactoring/architecture_skeleton_v2.md`
Predecessor: `docs/refactoring/refactoring_plan_1.0.md`
Governing Constitution: RFC 1.9 -- `.cursor/rules/rg-01-supreme-invariants.mdc`, `.cursor/rules/rg-02-constitutional-norms.mdc`, `.cursor/rules/rg-03-delegation-and-lifecycle.mdc`, Part 3 on-demand skills (`rg-shared-gate-and-lawpack`, `rg-prg-paradigm`, `rg-rg-paradigm`, `rg-trg-paradigm`), and workspace `AGENTS.md`.

Dual acceptance criteria (both required):
1. **HPC spirit**: cold control vs hot data path; one Workspace Arena + pinned `ArenaLease`; zero per-op DTO crossings on DMRG/TDVP/iTEBD sweeps; orthogonal memory-layout vs kernel-backend axes; numerical/ABI red lines unchanged; packaging/version/dev-env as first-class plane.
2. **RFC 1.9 fit**: SPACE-root `proto/|impl/|test/`; `proto/root_space_bind.prg`; sites = `.rg`+`.trg` only; roles in `{DOMAIN_CORE, PORT, ADAPTER}`; `plane_law_pack` 0-6 embedded in top `PLANE_PRG`; Domain↔Domain via 1-to-1 Connector Planes; Domain/Connector→SSOT via `[[ssot_bindings]]`.

---

## 1. Executive Summary and Architectural Motivation

Cytnx is a C++20 / CUDA 20 / Python tensor-network library targeting quantum many-body physics workloads (DMRG, ED, TDVP, iTEBD). An audit of `cytnx_baseline_snapshot` (~97,881 LOC across `include/`, `src/`, `pybind/`, and `cytnx/`, plus ~1,500 LOC of CMake/packaging/release scripts) reveals that the current codebase behaves as an eager, layer-by-layer interpreter compiled into a single monolithic CMake target. While functional, this architecture imposes severe friction on HPC performance, hardware extensibility, compiler build hygiene, and autonomous-agent maintainability.

This specification defines an enterprise-grade HPC refactoring architecture strictly conforming to `rg-framework` (`rg-01`, `rg-02`, `rg-03`). Its purpose is twofold:

1. Give professors, physics/HPC researchers, and systems engineers a complete, reviewable blueprint of every architectural layer, boundary, memory lifecycle, and migration gate before any code is refactored.
2. Eliminate "infinite free-space improvisation" for human contributors and future AI coding agents by specifying not only top-level planes, but the exact **internal dependency DAG, physical `impl/` + `proto/` directory tree, site-by-site baseline file mapping, connector payload contracts, and numerical invariants** of every plane.

Core architectural transformation:

- **Monolithic Build -> Dedicated `@P_packaging` Plane**: Compiles every space as an isolated build target so Sec. 1.1.2 (no Domain↔Domain `direct_ast_import`) is enforced physically by the C++/CUDA compiler and linker, while unifying C++ SDK (`find_package(Cytnx)`), PyPI `pip` wheel, and Conda/Pixi distribution.
- **Eager Ad-Hoc Interpretation -> Control Plane vs Data Plane Split**:
  - **Control Plane (Cold Path)**: `@P_modeling` declares physical tensor networks (`Network`, `UniTensor`, `Bond`, `Symmetry`, `LinOp`); `@P_planner` lowers physics into block-algebra IR, negotiates `Memory Layout x Compute Backend` capabilities, runs `OptimalTreeSolver`, and computes a global intermediate-liveness `MemoryArenaPlan`.
  - **Data Plane (Hot Path)**: `@P_memory_layout` materializes ONE contiguous Workspace Arena and issues a pinned `ArenaLease` once across `conn_memory_backend`; `@P_kernel_backend` binds a `PlanHandle` whose `PlanExecutor` runs all scheduled kernels directly on that single leased memory region with **zero per-op DTO crossings and zero per-op allocations** across thousands of DMRG/TDVP/iTEBD sweeps.
- **Coupled Storage + Vendor Math -> Two Orthogonal Extensibility Axes**: Physical memory representations (`@P_memory_layout`: Dense, Diagonal, Block-Segmented, Block-Packed, External NumPy Borrow, future CSR/COO, future Multi-GPU Sharded) are cleanly separated from pluggable vendor compute substrates under `@P_kernel_backend`. Vendors are **not** collapsed into one dual-library site: the kernel plane keeps a **control layer** at the root and isolates each library source in its own `[[subplanes]]` directory (`vendor_host_native`, `vendor_dense_host`, `vendor_host_matrix`, `vendor_hptt`, `vendor_arpack`, `vendor_cuda_native`, `vendor_device_matrix`, `vendor_cusolver`, `vendor_cutensor`, `vendor_cuquantum`, future NCCL/ROCm). OpenBLAS and MKL MUST NOT share one ADAPTER stem.

---


## 1A. RFC 1.9 Violation Ledger (from plan 1.0) and Disposition

| ID | 1.0 construct | Fatal under RFC 1.9 | v2.0 disposition |
|----|---------------|---------------------|------------------|
| V1 | Per-plane `{impl,proto}/` roots | Sec. 1.2.2 SPACE 3-mirror | Rewrite all trees to `proto/<rel>/`, `impl/<rel>/`, `test/<rel>/` |
| V2 | Root `cytnx_treatment_rg.prg` / `GLOBAL_PRG` | Sole `SPACE_PRG` at `proto/root_space_bind.prg` | Renamed and relocated |
| V3 | Site `{prg,rg,trg}` trinity | SITE has no `.prg` | Sites keep `.rg`+`.trg`; `PLANE_PRG` per plane/subplane |
| V4 | Roles `COMPOSITION_ROOT`, `DATA_SCHEMA`, `UI_SHELL` | Closed enum `{DOMAIN_CORE, PORT, ADAPTER}` | Map: compose→`ADAPTER`, SSOT schema→`PORT`, UI shell→`ADAPTER` |
| V5 | `conn_packaging_ssot` Connector Plane | SSOT type refs use `[[ssot_bindings]]` | Drop physical connector; add bindings |
| V6 | `.cursor/skills/law_*/SKILL.md` as plane laws | Law pack lives in top `PLANE_PRG` sections 0-6 | Rewrite previews; keep Part 3 paradigm skills only |
| V7 | `SPACE_PRG [[planes]]` / `SPACE_PRG [[cross_plane_connectors]]` / `rg-01 A.*` cites | TOML tables; Sec. 1.1 / 1.2 / Part 2 | Rewrite citations and census language |
| V8 | Missing `test/` mirror + DRAFT test rights | Sec. 1.2.2 / Part 2 | Add `test/` everywhere; DUMMY placeholders for pure PORT/SSOT lawful |
| V9 | Packaging codegen as SSOT AST substitute | Bindings are authoritative type edge | Codegen may remain packaging tooling; cannot replace `[[ssot_bindings]]` |

HPC content below (Arena, PlanHandle, sequences, fracture, packaging sites, numerical red lines) is **kept**; only constitutional mounting is rewritten.

## 1B. Spirit + Completeness Guardrails

- Do not add hot-path PORT round-trips between modeling and kernel/memory.
- Extensibility scenarios (sparse layout, ROCm, multi-GPU, fusion) remain valid proofs.
- Packaging / Pixi / Conda / wheel / `find_package` / version authority must not shrink vs 1.0 Sec.5.
- Site stress test: one census site = one bullet; claimed cardinality == listed count.
- Evidence scan: see `baseline_scan_evidence_v2.md` (measured LOC, vendor hits, monoliths, first-level dirs).

---
## 2. Baseline Codebase Audit (`cytnx_baseline_snapshot`)

Full measured evidence: `docs/refactoring/baseline_scan_evidence_v2.md` (LOC trees, vendor hits, monoliths, packaging surfaces, first-level dirs). Summary retained below for review continuity.

### 2.1 Quantitative Subsystem Inventory

- `include/` (52 files, 16,630 LOC) + `include/backend/` (5 files, 3,042 LOC) + `include/utils/` (23 files, 701 LOC): Public umbrella header `cytnx.hpp`, monolithic headers `UniTensor.hpp` (6,339), `linalg.hpp` (3,529), `Tensor.hpp` (1,841), `Storage.hpp` (1,025), `lapack_wrapper.hpp` (810), `Scalar.hpp` (759), `Bond.hpp` (754).
- `src/` top-level (25 files, 13,358 LOC): `BlockFermionicUniTensor.cpp` (2,872), `BlockUniTensor.cpp` (2,127), `DenseUniTensor.cpp` (1,728), `RegularNetwork.cpp` (1,132), `Tensor.cpp` (993), `UniTensor_base.cpp` (831), `RegularGncon.cpp` (720), `FermionNetwork.cpp` (10-line empty stub), plus `Symmetry`, `Bond`, `Device`, `Type`, `Network`, `ncon`, `LinOp`, `Physics`, `Generator`, `search_tree`, `contraction_tree`.
- `src/linalg/` (70 files, 18,499 LOC): 65 `.cpp` operator files covering elementwise, reductions, matrix products, decompositions, truncations, and Krylov (`Lanczos*`, `Arnoldi`). 35 of 65 files mix `UniTensor` overloads directly with unlabeled `Tensor` ops; 54 of 65 directly include `linalg_internal_interface.hpp`.
- `src/backend/` (~34,850 LOC):
  - Storage & Tensor internals: `StorageImplementation.cpp` (909), `Storage_base.cpp` (685), `Storage.cpp` (400), `Tensor_impl.cpp` (471), `Scalar.cpp` (513).
  - Dispatch tables: `utils_internal_interface.{hpp,cpp}` (986), `linalg_internal_interface.{hpp,cpp}` (725), `random_internal_interface.{hpp,cpp}` (79) -- ~45 `*_ii` function-pointer tables partially migrating to `std::variant` (`as_storage_variant()`).
  - Low-level utilities: `utils_internal_cpu/` (25 files, 7,099 LOC), `utils_internal_gpu/` (32 files, 10,440 LOC, including persistent per-device `cuLibraryHandle` and `cuTensorHandle`).
  - Math/algo/random kernels: `linalg_internal_cpu/` (64 files, 5,225 LOC), `linalg_internal_gpu/` (76 files, 8,019 LOC), `algo_internal_{cpu,gpu}/` (401 LOC), `random_internal_{cpu,gpu}/` (332 LOC), and build-time codegen `boostraps/` (`gen_Kron_internal.py`, `gen_Outer_internal.py`, `gen_cuKron_internal.py`, `gen_cuOuter_internal.py`).
- `src/algo/` (476 LOC), `src/random/` (325 LOC), `src/stat/` (93 LOC), `src/utils/` (19 files, 1,536 LOC, including `cutensornet.{hpp,cu}` 576 LOC).
- `pybind/` (16 files, 7,015 LOC) + `cytnx/` (22 files, 4,054 LOC including `.pyi` stubs): `unitensor_py.cpp` (2,735), `tensor_py.cpp` (1,566), `linalg_py.cpp` (814), `storage_py.cpp` (603), `linop_py.cpp` (172, `PyLinOp` Python callback trampoline), `cytnx/*_conti.py`, `cytnx/__init__.py` (startup BLAS ABI probe `_validate_blas_runtime` + dead `"torch"` branch).
- Build, Packaging & Distribution: `CMakeLists.txt` (727), `CytnxBKNDCMakeLists.cmake` (472), `version.cmake`, `CMakePresets.json`, `cmake/` (10 files, including `CytnxConfig.cmake.in` and `CytnxDetectCCCL.cmake`), `pyproject.toml` (186), `pixi.toml` (419), `conda_build/` (4 files), `tools/` (17 scripts).
- Verification Oracles (Read-Only): `tests/` (425 files, gtest + `tests/gpu/` + `downstream_find_package/` + golden `.cytnx` fixtures), `pytests/` (42 files), `example/` (152 files), `benchmarks/` (26 files).

### 2.2 Five Verified Structural Pathologies

1. **Upward and Circular `#include` Cycles**:
   - `utils/` is not a leaf layer: `include/utils/{bind,is,print}.hpp`, `vec_range.hpp`, `src/utils/{vec_erase,vec_map}.cpp`, and `src/utils/cutensornet.hpp` include `UniTensor.hpp`, `Tensor.hpp`, `Network.hpp`, and `Storage.hpp`.
   - Backend kernels reach upward into high-level headers: `Trace_internal`, `memcpyTruncation`, `cuQr_internal`, `cuQuantumGeSvd_internal`, `cuTensordot_internal`, `cuTrace_internal`, `cudaMemcpyTruncation`, `cuiArithmeticDispatch`, `MvElems_blks_cpu`, and `blocks_mvelems_cpu` include `Tensor.hpp` and/or re-enter `*_internal_interface.hpp`.
   - `include/linalg.hpp` merges unlabeled `Tensor`, 35 `UniTensor` overloads, and `LinOp` Krylov solvers.
2. **Pervasive Vendor Header and Build-Flag Leakage**:
   - `include/Type.hpp` pulls `<mkl.h>` and `<cuda/std/complex>`; `include/cytnx_error.hpp` pulls `<cuda.h>`, `<cuda_runtime.h>`, `<cublas_v2.h>`, `<cusolverDn.h>`, `<curand.h>`, and `<cutensor.h>` into nearly every translation unit; `include/Network.hpp` pulls `<cutensornet.h>`; `src/BlockUniTensor.cpp:1083` branches directly on `#ifdef UNI_MKL` for `Gemm_Batch`.
   - Measured spread across main sources: `UNI_GPU` (311 hits, 105 files), `Device.cpu` (396 hits, 91 files), `is_diag` (322 hits, 22 files), `cutensornet` (250 hits, 8 files), `UNI_CUQUANTUM` (28 hits, 13 files), `UNI_CUTENSOR` (24 hits, 9 files), `UNI_MKL` (13 hits, 8 files).
3. **29 Monolithic Files Violating Sec. 1.2.5 (`L_max = 800` LOC)**: Full file-by-file fracture matrix is specified in Section 14.
4. **Monolithic Build and Scattered Packaging**:
   - Single static target `cytnx` exports `PUBLIC UNI_GPU` and `PUBLIC UNI_MKL`, forcing `CytnxConfig.cmake.in` to embed `CytnxDetectCCCL.cmake` for downstream C++ consumers.
   - `CMakeLists.txt` dumps `linkflags.tmp`, `cxxflags.tmp`, `vinfo.tmp` into `cytnx/`; `CytnxBKNDCMakeLists.cmake` parses `ldd`/`otool -L` on `libarpack` to deduplicate OpenBLAS variants; pip wheel, CUDA release, Conda, Pixi, and `.pyi` stub scripts are un-governed across 5 directories.
5. **Missing HPC Abstractions**:
   - No lowering/planning IR separating physical network declaration from contraction ordering, backend selection, and global workspace memory planning.
   - No separation between memory layout representations (Dense vs Diagonal vs Block-Segmented vs Block-Packed vs future CSR/Sharded) and compute library families (OpenBLAS vs MKL vs HPTT vs CUDA vs cuTENSOR vs cuQuantum vs future Multi-GPU).
   - No compiled zero-DTO hot-path runner operating directly over a pre-allocated memory arena.

---

## 3. Global Architecture, Rule Compliance, and Directory Layout

### 3.1 Constitutional Compliance Matrix (`rg-01`, `rg-02`, `rg-03`)

- **Precedence (Sec. 1.1.0)**: `rg-01 > rg-02 > rg-03 > AUTHORIZED contracts > plane_law_packs > bootstrap manifest`. No lower tier may waive Sec. 1.1.2 or Sec. 1.2.2.
- **Space Admission (Sec. 1.2.8)**: Every registered space possesses a distinct state owner, execution substrate, or external contract boundary. Zero empty placeholder spaces exist (`P_Distribution` is excluded until concrete distributed code is added; `@P_test` is not registered as an empty runtime space under Sec. 1.2.2).
- **Space Naming (Sec. 1.2.8)**: All 8 space IDs take `@P_<space_id>` in ASCII `snake_case` with zero technology names: `@P_ssot`, `@P_packaging`, `@P_presentation`, `@P_modeling`, `@P_planner`, `@P_memory_layout`, `@P_kernel_backend`, `@P_persistence`.
- **Vertex vs Edge Split (Sec. 1.1.2 / Sec. 1.1.3, Sec. 1.2.1 / Sec. 1.2.8)**: Domain/SSOT planes are vertices in `SPACE_PRG [[planes]]`; Domain↔Domain connectors are 1-to-1 edges in `SPACE_PRG [[cross_plane_connectors]]`; Domain/Connector→SSOT type refs are `SPACE_PRG [[ssot_bindings]]`. Connectors never carry `PORT`/`ADAPTER` roles, never act as multi-space buses, and never absorb pluggable memory-format or backend-dispatch logic.
- **Intra-Space Virtual Bond & DTO Barrier (Sec. 1.1.1 / Sec. 1.1.4)**: Within each plane, cross-site edges obey Sec. 1.1.1: `{DOMAIN_CORE, PORT}` import only `{PURE_INTERFACE, TYPE_ALIAS}`; `PORT` signatures accept only `{PURE_DTO, PRIMITIVE, OPAQUE_HANDLE}`; `ADAPTER` may import registered concrete symbols on the target site.
- **Uniform Layout & Naming (Sec. 1.2.2 / Sec. 1.2.3)**: SPACE root holds the 3-mirror worlds `proto/`, `impl/`, `test/` plus registered `[[root_entry_hubs]]` only (banned competing roots `src/`, `include/`, `headers/`). Every relative path under `proto/` mirrors 1:1 into `impl/` and `test/`. Site stems match 3-segment CKA (`^[a-z0-9]+_[a-z0-9]+_[a-z0-9]+$`) with zero banned camouflage nouns (`manager`, `helper`, `handler`, `adapter`, `port`, `core`, `root`, `broker`, `service`, `util`).
- **`@P_ssot` Realization (Sec. 1.1.2 / Sec. 1.1.0)**: Domain/Connector sites NEVER `direct_ast_import` other Domain planes. Inert SSOT types are referenced only via registered `[[ssot_bindings]]` (`source_kind = SSOT_TYPE_REF`). Optional packaging codegen may emit convenience headers but does not replace bindings or authorize Domain↔Domain AST imports.
- **Root entry hubs (Sec. 1.2.2)**: `CMakeLists.txt`, `CMakePresets.json`, `pyproject.toml`, `pixi.toml`, `.github/workflows/*` register as `DELEGATE_HUB` into `@P_packaging`; `README.md`/`LICENSE`/`.gitignore` as `INERT_META`.

### 3.2 Level-1 Global Topology (8 Planes + 11 Connectors + SSOT Bindings)

```mermaid
flowchart TB
  subgraph buildPlane ["Build Install Packaging"]
    pkg["@P_packaging"]
  end

  ssot["@P_ssot inert schemas"]

  subgraph runtimePlanes ["Runtime Control vs Data"]
    pres["@P_presentation"]
    model["@P_modeling"]
    plan["@P_planner"]
    mem["@P_memory_layout"]
    kern["@P_kernel_backend"]
    pers["@P_persistence"]
  end

  cPkgK{{"conn_packaging_backend"}}
  cPkgPr{{"conn_packaging_presentation"}}
  cPM{{"conn_presentation_modeling"}}
  cPMem{{"conn_presentation_memory"}}
  cMPl{{"conn_modeling_planner"}}
  cPlMem{{"conn_planner_memory"}}
  cPlK{{"conn_planner_backend"}}
  cMemK{{"conn_memory_backend"}}
  cMK{{"conn_modeling_backend"}}
  cMPe{{"conn_modeling_persistence"}}
  cMemPe{{"conn_memory_persistence"}}

  pkg -.->|"ssot_bindings read-only"| ssot
  pres -.->|"ssot_bindings"| ssot
  model -.->|"ssot_bindings"| ssot
  plan -.->|"ssot_bindings"| ssot
  mem -.->|"ssot_bindings"| ssot
  kern -.->|"ssot_bindings"| ssot
  pers -.->|"ssot_bindings"| ssot

  pkg ---|"Vendor flags only"| cPkgK --- kern
  pkg ---|"SDK wheel stubs"| cPkgPr --- pres
  pres ---|"API PyLinOp"| cPM --- model
  pres ---|"Storage NumPy"| cPMem --- mem
  model ---|"Cold IR PlanHandle"| cMPl --- plan
  plan ---|"Cold ArenaPlan"| cPlMem --- mem
  plan ---|"Cold KernelSchedule"| cPlK --- kern
  mem ---|"Cold once ArenaLease"| cMemK --- kern
  model ---|"Hot zero-DTO execute"| cMK --- kern
  model ---|"Metadata IO"| cMPe --- pers
  mem ---|"Raw buffer stream"| cMemPe --- pers
```

### 3.3 Physical Top-Level Repository Directory Layout (SPACE 3-Mirror)

```text
cytnx_treatment_rg/
|-- proto/
|   |-- root_space_bind.prg              # sole SPACE_PRG (DRAFT until TIER_0_HUMAN)
|   |-- ssot/ssot_schema_catalog.prg                    # top PLANE_PRG + plane_law_pack 0-6
|   |-- packaging/packaging_build_graph.prg
|   |-- presentation/presentation_api_surface.prg
|   |-- modeling/modeling_domain_shell.prg
|   |-- planner/planner_control_path.prg
|   |-- memory_layout/memory_layout_arena.prg
|   |-- kernel_backend/kernel_backend_dispatch.prg
|   |-- persistence/persistence_codec_plane.prg
|   `-- connectors/
|       |-- conn_packaging_backend/
|       |-- conn_packaging_presentation/
|       |-- conn_presentation_modeling/
|       |-- conn_presentation_memory/
|       |-- conn_modeling_planner/
|       |-- conn_planner_memory/
|       |-- conn_planner_backend/
|       |-- conn_memory_backend/
|       |-- conn_modeling_backend/
|       |-- conn_modeling_persistence/
|       `-- conn_memory_persistence/
|-- impl/                                # 1:1 mirror of proto plane/connector/site paths
|-- test/                                # 1:1 site unit mirrors + test/e2e/
|-- CMakeLists.txt                       # [[root_entry_hubs]] -> impl/packaging/...
|-- CMakePresets.json
|-- pyproject.toml
|-- pixi.toml
|-- .github/workflows/                   # [[root_entry_hubs]] DELEGATE_HUB
|-- .cursor/
|   |-- rules/                           # rg-01, rg-02, rg-03 (RFC 1.9)
|   `-- skills/                          # Part 3 paradigm skills only (not per-plane laws)
|-- docs/
|   |-- rfc/v1.9/                        # historical RFC texts (not living law)
|   `-- refactoring/
|       |-- baseline_scan_evidence_v2.md
|       |-- architecture_skeleton_v2.md
|       |-- refactoring_plan_1.0.md
|       `-- refactoring_plan_2.0.md      # this specification
```

Site contracts live at `proto/<plane>/<site_stem>/<site_stem>.{rg,trg}` (and under `proto/connectors/<conn_id>/...`). Each Connector Plane top `PLANE_PRG` is `proto/connectors/<conn_id>/<conn_id>.prg` (3-segment stem, e.g. `conn_packaging_backend/conn_packaging_backend.prg`). Owning `PLANE_PRG [[sites]]` census precedes `.rg`/`.trg` (Part 2). No per-site `.prg`.

---

## 4. Plane Chapter 1: `@P_ssot` (Shared Schema and Handle Dictionary)

### 4.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (Sec. 1.2.8)**: `REQUIRED_SPACE` (multiple runtime and build spaces share DTO/IR/handle definitions).
- **In-Scope**: Pure, method-free POD structs, enums, tagged value structs, IR descriptors, capability profiles, wire-format header constants, build manifest schemas, and method-free `OPAQUE_HANDLE` types (Sec. 1.1.4).
- **Strictly Forbidden**: Any executable domain logic, member methods with behavior (`Scalar` arithmetic belongs in `@P_modeling`; `Type.type_promote` belongs in `@P_modeling`), any vendor headers (`<mkl.h>`, `<cuda*.h>`, `<cutensor*.h>`), any heap-owning smart pointers (`boost::intrusive_ptr`, `std::shared_ptr`), and any direct runtime calls from other spaces.

### 4.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph ssotSpace ["@P_ssot (Pure Acyclic Schema Graph)"]
    sDtype["schema_dtype_define [PORT]"]
    sDev["schema_device_define [PORT]"]
    sErr["schema_error_define [PORT]"]
    sHnd["schema_handle_define [PORT]"]
    sSca["schema_scalar_define [PORT]"]
    sLay["schema_layout_define [PORT]"]
    sTen["schema_tensor_define [PORT]"]
    sNet["schema_network_define [PORT]"]
    sFile["schema_file_define [PORT]"]
    sBld["schema_build_define [PORT]"]

    sSca --> sDtype
    sLay --> sDtype
    sLay --> sDev
    sLay --> sHnd
    sTen --> sDtype
    sTen --> sLay
    sNet --> sTen
    sNet --> sLay
    sNet --> sHnd
    sNet --> sErr
    sFile --> sDtype
    sBld --> sDev
  end
```

### 4.3 Physical Directory Tree (SPACE 3-mirror)

```text
proto/ssot/
|-- ssot_schema_catalog.prg                                 # top PLANE_PRG + plane_law_pack 0-6
|-- schema_dtype_define/schema_dtype_define.{rg,trg}
|-- schema_device_define/schema_device_define.{rg,trg}
|-- schema_error_define/schema_error_define.{rg,trg}
|-- schema_handle_define/schema_handle_define.{rg,trg}
|-- schema_scalar_define/schema_scalar_define.{rg,trg}
|-- schema_layout_define/schema_layout_define.{rg,trg}
|-- schema_tensor_define/schema_tensor_define.{rg,trg}
|-- schema_network_define/schema_network_define.{rg,trg}
|-- schema_file_define/schema_file_define.{rg,trg}
`-- schema_build_define/schema_build_define.{rg,trg}
impl/ssot/<same site stems>/...              # pure POD/schema headers only
test/ssot/<same>/...                         # DUMMY ABI/static_assert placeholders lawful for SSOT PORT
```

### 4.3b First-Level Baseline Directory Map

| Baseline first-level | Absorbed into `@P_ssot` |
|----------------------|-------------------------|
| `include/Type.hpp` (dtype enums/tables only) | `schema_dtype_define` |
| `include/Device.hpp` (ids/topology snapshot types) | `schema_device_define` |
| `include/cytnx_error.hpp` (ErrorCode/record only; strip vendor) | `schema_error_define` |
| Handle/IR descriptors carved from UniTensor/Bond/Symmetry/Network headers | `schema_handle|tensor|network_define` |
| `include/backend/Scalar.hpp` value union only | `schema_scalar_define` |
| Layout/arena plan POD from Storage/Tensor meta | `schema_layout_define` |
| File magic/version constants from Save/Load paths | `schema_file_define` |
| Version/tmp flag replacement (`vinfo` etc.) | `schema_build_define` |

### 4.4 Site-by-Site Specification and Baseline Mapping

- `schema_dtype_define` (`PORT`): Absorbs dtype enum constants and `typeSize` table from `include/Type.hpp` (561 LOC; strips `<mkl.h>` and `<cuda/std/complex>`). Preserves exact reverse precision ordering (`ComplexDouble=1 < ComplexFloat=2 < Double=3 < Float=4 < Int64=5 < Uint64=6 < Int32=7 < Uint32=8 < Int16=9 < Uint16=10 < Bool=11`). Allowed imports: none.
- `schema_device_define` (`PORT`): Absorbs `cpu = -1`, `cuda >= 0`, `MemoryDomain` (`Host`, `DeviceGpu`, future `MultiDevice`), and `DeviceTopologySnapshot` from `include/Device.hpp`. Allowed imports: none.
- `schema_error_define` (`PORT`): Absorbs canonical `ErrorCode` values and `ErrorRecord` from `include/cytnx_error.hpp` (strips all 6 CUDA/cuTENSOR headers and vendor error-string switches). Allowed imports: none.
- `schema_handle_define` (`PORT`): Defines method-free `OPAQUE_HANDLE` structs: `BufferHandle` (owned by `@P_memory_layout`), `ArenaLease` (issued by `@P_memory_layout`), `PlanHandle` (owned by `@P_kernel_backend`), `ExecutionSessionHandle` (owned by `@P_kernel_backend`), `SolverCallbackHandle` (registered by `@P_presentation`). Allowed imports: none.
- `schema_scalar_define` (`PORT`): Value-only tagged union of primitive scalar values from `include/backend/Scalar.hpp` (methods moved to `@P_modeling`). Allowed imports: `schema_dtype_define`.
- `schema_layout_define` (`PORT`): Defines `LayoutFormatId` (`DenseContiguous`, `StridedView`, `DiagonalCompact`, `BlockSegmented`, `BlockPacked`, `ExternalBorrow`, extensible for `SparseCompressed` and `MultiDeviceSharded`), `LayoutSpec` (`shape`, `strides`, `mapper`, `invmapper`, `is_contiguous`), `SliceSpec` (`Accessor` ranges), and `MemoryArenaPlan` (arena size, slot offsets, alignment, liveness reuse slots, dynamic post-truncation flags). Allowed imports: `schema_dtype_define`, `schema_device_define`, `schema_handle_define`.
- `schema_tensor_define` (`PORT`): Defines `SymmetrySpec` (`U1`, `Zn`, `FermionParity`, `FermionNumber`), `BondSpec` (`KET`/`BRA`/`REGULAR`, qnums, degeneracies), `TensorMeta` (`labels`, `rowrank`, `is_diag`, `is_braket_form`, block sector table, fermion parity flags). Absorbs data-only descriptors from `Symmetry.hpp`, `Bond.hpp`, `UniTensor.hpp`, and `PseudoUniTensor`. Allowed imports: `schema_dtype_define`, `schema_layout_define`.
- `schema_network_define` (`PORT`): Defines `NetworkIRSpec`, `OpRequestSpec`, `KernelScheduleSpec`, `KrylovConfigSpec`, `LayoutCapabilityProfile`, and `KernelCapabilityProfile`. Allowed imports: `schema_tensor_define`, `schema_layout_define`, `schema_handle_define`, `schema_error_define`.
- `schema_file_define` (`PORT`): Defines wire header structs, magic numbers (`555` legacy, `556` versioned v1), version constants, and deprecated `SparseUniTensor` marker from `src/UniTensor.cpp`, `src/Tensor.cpp`, `src/backend/Storage.cpp`. Allowed imports: `schema_dtype_define`.
- `schema_build_define` (`PORT`): Defines `BuildManifest` (version major/minor/patch/tag, backend capability bitmask, ABI metadata -- replacing `linkflags.tmp`, `cxxflags.tmp`, `vinfo.tmp`). Allowed imports: `schema_device_define`.

### 4.5 Boundary Bindings and plane_law_pack Preview (`@P_ssot`)
- **SSOT bindings**: all Domain/Connector planes that consume schemas register directed `SPACE_PRG [[ssot_bindings]]` rows (`from_plane` -> `@P_ssot`). No physical `conn_packaging_ssot` Connector Plane.
- **plane_law_pack (sections 0-6 on top PLANE_PRG)**: section 0 selects SSOT/`PORT`-only profile and bans function bodies/methods in `.rg`; section 1 authorizes PascalCase `*Schema.hpp` leaves; section 2 maps `PURE_DTO` to trivially-copyable/aggregate C++20 structs with zero virtual functions; section 3 allows only C++20 standard fixed-width headers (`<cstdint>`, `<cstddef>`, `<array>`, `<vector>`, `<string_view>`); section 4 enforces exact dtype enum numerical stability and ABI-safe handle layout; section 5 projects `static_assert` ABI/enum layout tests (DUMMY-marked unit mirrors lawful).

---

## 5. Plane Chapter 2: `@P_packaging` (Build, Install, and Distribution Plane)

### 5.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (Sec. 1.2.8)**: Distinct execution substrate (configure/compile/link/install/package time) and distinct external contract boundaries (PyPI pip wheels, C++ `find_package(Cytnx)` SDK, Conda/Pixi packages).
- **In-Scope**: Modular per-plane build targets physically enforcing Sec. 1.1.2, build preset matrices, single-source version management, optional packaging-local schema codegen + `boostraps`, external vendor library discovery, C++ SDK export (`CytnxConfig.cmake`), Python pip wheel assembly (`scikit-build-core` + `cibuildwheel`), `.pyi` stub generation, Conda/Pixi environment definitions, CI workflow hubs.
- **Strictly Forbidden**: Any runtime tensor computation, any `PUBLIC` propagation of `UNI_GPU`/`UNI_MKL`/`<cuda*.h>` to non-backend targets, and any un-governed `.tmp` metadata files dumped into `cytnx/`.

### 5.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph pkgSpace ["@P_packaging (Build and Distribution Plane)"]
    bComp["build_graph_compose [ADAPTER]"]
    bPre["build_preset_define [DOMAIN_CORE]"]
    bVer["version_manifest_sync [DOMAIN_CORE]"]
    bGen["schema_codegen_run [DOMAIN_CORE]"]
    vPort["vendor_probe_contract [PORT]"]
    vBlas["vendor_blas_resolve [ADAPTER]"]
    vAcc["vendor_accel_resolve [ADAPTER]"]
    aSdk["sdk_install_export [ADAPTER]"]
    aWhl["wheel_package_assemble [ADAPTER]"]
    aStb["stub_type_generate [ADAPTER]"]
    aEnv["env_recipe_define [ADAPTER]"]

    bComp --> bPre
    bComp --> bVer
    bComp --> bGen
    bComp --> vPort
    bComp --> aSdk
    bComp --> aWhl
    vBlas --> vPort
    vAcc --> vPort
    aWhl --> aStb
    aWhl --> bVer
    aSdk --> bVer
    aEnv --> bPre
  end
```

### 5.3 Physical Directory Tree (SPACE 3-mirror)

```text
proto/packaging/
|-- packaging_build_graph.prg
|-- build_graph_compose/build_graph_compose.{rg,trg}
|-- build_preset_define/build_preset_define.{rg,trg}
|-- version_manifest_sync/version_manifest_sync.{rg,trg}
|-- schema_codegen_run/schema_codegen_run.{rg,trg}
|-- vendor_probe_contract/vendor_probe_contract.{rg,trg}
|-- vendor_blas_resolve/vendor_blas_resolve.{rg,trg}
|-- vendor_accel_resolve/vendor_accel_resolve.{rg,trg}
|-- sdk_install_export/sdk_install_export.{rg,trg}
|-- wheel_package_assemble/wheel_package_assemble.{rg,trg}
|-- stub_type_generate/stub_type_generate.{rg,trg}
`-- env_recipe_define/env_recipe_define.{rg,trg}
impl/packaging/<sites>/...
test/packaging/<sites>/...
```
Root hubs `CMakeLists.txt`, `CMakePresets.json`, `pyproject.toml`, `pixi.toml`, `.github/workflows/*` delegate into `impl/packaging/` only.

### 5.3b First-Level Baseline Directory Map

| Baseline first-level | `@P_packaging` site |
|----------------------|---------------------|
| Root `CMakeLists.txt` (726) | `build_graph_compose` (+ thin SPACE hub) |
| `CMakePresets.json` (259) | `build_preset_define` |
| `version.cmake`, `tools/bump_version.py`, `tools/check_release_consistency.py`, `version-consistency.yml` | `version_manifest_sync` |
| `src/backend/boostraps/` | `schema_codegen_run` |
| Vendor probe surface | `vendor_probe_contract` |
| `CytnxBKNDCMakeLists.cmake`, `cmake/Modules/MKL*` | `vendor_blas_resolve` |
| HPTT/CUDA/FindCUTENSOR/FindCUQUANTUM | `vendor_accel_resolve` |
| `cmake/CytnxConfig.cmake.in`, install/export, `CytnxDetectCCCL.cmake` | `sdk_install_export` |
| `pyproject.toml`, `tools/cibuildwheel*`, CUDA/nightly wheel tools, smoke test | `wheel_package_assemble` |
| `tools/generate_stubs.py` | `stub_type_generate` |
| `pixi.toml`/`pixi.lock`, `conda_build/`, activate/run scripts, conda CI | `env_recipe_define` |

### 5.4 Site-by-Site Specification and Baseline Mapping

- `build_graph_compose` (`ADAPTER`): Replaces monolithic `CMakeLists.txt` (727 LOC). Creates isolated targets `cytnx_ssot`, `cytnx_modeling`, `cytnx_planner`, `cytnx_memory_layout`, `cytnx_kernel_backend`, `cytnx_persistence`, `cytnx_presentation`, plus connector interface targets. Explicitly withholds cross-plane include paths so illegal Domain↔Domain `#include` fails at compile time.
- `build_preset_define` (`DOMAIN_CORE`): Absorbs `CMakePresets.json` (`openblas-cpu`, `mkl-cpu`, `openblas-cuda`, `mkl-cuda`, `openblas-apple`, debug/ASan, coverage, benchmark presets).
- `version_manifest_sync` (`DOMAIN_CORE`): Absorbs `version.cmake`, `tools/bump_version.py`, `tools/check_release_consistency.py`. Emits `BuildManifest` into `@P_ssot` (eliminating `linkflags.tmp`/`cxxflags.tmp`/`vinfo.tmp`).
- `schema_codegen_run` (`DOMAIN_CORE`): Optional packaging-local tooling that may emit convenience POD headers and absorbs `src/backend/boostraps/gen_{Kron,Outer,cuKron,cuOuter}_internal.py` + `cy_type.py`. Does **not** replace `SPACE_PRG [[ssot_bindings]]` as the lawful SSOT type-reference edge.
- `vendor_probe_contract` (`PORT`): Uniform contract returning private link/compile properties exclusively for `cytnx_kernel_backend`.
- `vendor_blas_resolve` (`ADAPTER`): Absorbs `CytnxBKNDCMakeLists.cmake` (472 LOC) BLAS/LAPACKE/MKL/ARPACK logic, `cmake/Modules/MKLConfig*.cmake`, and the `ldd`/`otool -L` ARPACK OpenBLAS threading-variant dedup check.
- `vendor_accel_resolve` (`ADAPTER`): Absorbs HPTT ISA options (`HPTT_ENABLE_ARM/AVX/IBM`), CUDA toolkit fat-binary arch defaults (SM 70/75..90-virtual), `cmake/Modules/FindCUTENSOR.cmake`, and `FindCUQUANTUM.cmake`.
- `sdk_install_export` (`ADAPTER`): Absorbs `CMakeLists.txt` install/export section and `cmake/CytnxConfig.cmake.in`. Stages public C++ headers from `@P_presentation` into install-tree `include/` (obeying Sec. 1.2.2 inside the repo) and retires `CytnxDetectCCCL.cmake` once CUDA headers no longer leak into public headers.
- `wheel_package_assemble` (`ADAPTER`): Absorbs `pyproject.toml` wheel/`cibuildwheel` tables and `tools/{cibuildwheel_before_all*.sh,cibuildwheel_before_build.py,prepare_cuda_layout.sh,prepare_cuda_release.py,prepare_nightly_release.py,prepare_windows_import_libraries.py,prune_nightly_wheels.py,artifact_smoke_test.py,strip_coverage_launcher.sh,validate_ccache_stats.py}`. Enforces `libraries`-only wheel component install.
- `stub_type_generate` (`ADAPTER`): Absorbs `tools/generate_stubs.py` (pinned `pybind11 == 3.0.4`, `pybind11-stubgen == 2.5.5`, `mypy` check).
- `env_recipe_define` (`ADAPTER`): Absorbs `conda_build/{meta.yaml,build.sh,bld.bat,conda_build_config.yaml}` and `pixi.toml` dependency/task definitions (`tools/activate_windows.bat`, `tools/run_pytest.py`).

### 5.5 Boundary Connectors / Bindings and plane_law_pack Preview (`@P_packaging`)
- **Connectors**: `conn_packaging_backend` (private vendor targets + build flags), `conn_packaging_presentation` (C++ SDK header staging + pip wheel / `.pyi` stubs).
- **SSOT bindings**: `bind_packaging_ssot` for `BuildManifest` / schema types (replaces removed `conn_packaging_ssot`).
- **plane_law_pack (sections 0-6)**: Enforces per-plane CMake target isolation (`PRIVATE` vendor defs only on `cytnx_kernel_backend`), reproducible version pinning, root-shim thinness (<60 LOC each), and `downstream_find_package` + `artifact_smoke_test` projection in section 5.

---

## 6. Plane Chapter 3: `@P_presentation` (Public API Facades and Script Bindings)

### 6.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (Sec. 1.2.8)**: Distinct external contract boundaries (C++ public API headers and Python `cytnx` package + `.pyi` stubs) and distinct execution substrate (CPython GIL, pybind11, NumPy buffer ABI, Graphviz).
- **In-Scope**: Thin C++ backward-compatibility facade classes/functions, `<800`-LOC split pybind11 binding modules, `PyLinOp` callback trampoline, NumPy zero-copy buffer pinning, Python `*_conti.py` glue, startup BLAS ABI check, text/Graphviz diagram rendering.
- **Strictly Forbidden**: Any tensor math algorithms, any symmetry/contraction logic, any direct CUDA/MKL/LAPACK headers, any direct access to `@P_planner` or `@P_kernel_backend`, and any dead `"torch"` backend branches.

### 6.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph presSpace ["@P_presentation (Public Facades and Script Bindings)"]
    pComp["facade_entry_compose [ADAPTER]"]
    fArr["facade_array_expose [ADAPTER]"]
    fTen["facade_tensor_expose [ADAPTER]"]
    fNet["facade_network_expose [ADAPTER]"]
    bSto["binding_storage_export [ADAPTER]"]
    bArr["binding_array_export [ADAPTER]"]
    bUT["binding_unitensor_export [ADAPTER]"]
    bLin["binding_linalg_export [ADAPTER]"]
    bNet["binding_network_export [ADAPTER]"]
    npEx["numpy_buffer_exchange [ADAPTER]"]
    pyGl["script_glue_extend [ADAPTER]"]
    diag["diagram_graph_render [ADAPTER]"]
    mPort["modeling_api_contract [PORT]"]
    memPort["memory_api_contract [PORT]"]

    pComp --> fArr
    pComp --> fTen
    pComp --> fNet
    pComp --> bSto
    pComp --> bArr
    pComp --> bUT
    pComp --> bLin
    pComp --> bNet
    fArr --> mPort
    fArr --> memPort
    fTen --> mPort
    fNet --> mPort
    bSto --> memPort
    bSto --> npEx
    bArr --> mPort
    bArr --> npEx
    bUT --> mPort
    bLin --> mPort
    bNet --> mPort
    npEx --> memPort
    pyGl --> bSto
    pyGl --> bArr
    pyGl --> bUT
    pyGl --> bLin
    pyGl --> bNet
    pyGl --> diag
    diag --> mPort
  end
```

*(Note: Under Decision 3 in Section 16, `@P_presentation` may optionally split native facade vs script binding via `[[subplanes]]` under the same `@P_presentation` (child `PLANE_PRG` regions only), so `BUILD_PYTHON=OFF` can drop the script subplane. Never a second `SPACE_PRG` and never nested `@P_` Domain planes.)*

### 6.3 Physical Directory Tree (SPACE 3-mirror)

```text
proto/presentation/
|-- presentation_api_surface.prg
|-- facade_entry_compose/...
|-- facade_array_expose/...
|-- facade_tensor_expose/...
|-- facade_network_expose/...
|-- binding_storage_export/...
|-- binding_array_export/...          # + _topo_tensor_py micro contracts
|-- binding_unitensor_export/...      # + _topo_unitensor_py
|-- binding_linalg_export/...         # + _topo_linalg_py
|-- binding_network_export/...
|-- numpy_buffer_exchange/...
|-- script_glue_extend/...
|-- diagram_graph_render/...
|-- modeling_api_contract/...
`-- memory_api_contract/...
impl/presentation/<sites>/...
test/presentation/<sites>/...         # pytests projection + facade tests
```

### 6.3b First-Level Baseline Directory Map

| Baseline first-level | `@P_presentation` |
|----------------------|--------------------|
| `include/cytnx.hpp`, public facades under `include/*.hpp` | facade_* + entry compose |
| `pybind/` (16 files) | binding_* sites |
| `cytnx/` package (`__init__.py`, `*_conti.py`, utils) | `script_glue_extend` |
| NumPy buffer paths in Storage/Tensor bindings | `numpy_buffer_exchange` |
| Diagram/print helpers in `include/utils/print.hpp` | `diagram_graph_render` |
| `pytests/`, `tests/downstream_find_package/` | test mirrors / e2e consumers |

### 6.4 Site-by-Site Specification and Baseline Mapping (14 sites)

- `facade_entry_compose` (`ADAPTER`): Replaces `include/cytnx.hpp` and `pybind/cytnx.cpp`.
- `facade_array_expose` (`ADAPTER`): Thin C++ public API facade for unlabeled array/`Tensor` surface; delegates through `modeling_api_contract` / `memory_api_contract`.
- `facade_tensor_expose` (`ADAPTER`): Thin C++ public API facade for `UniTensor`/`Bond`/`Symmetry`/`Physics` surface.
- `facade_network_expose` (`ADAPTER`): Thin C++ public API facade for `Network`/`ncon`/`LinOp` surface.
- `binding_storage_export` (`ADAPTER`): Absorbs `pybind/storage_py.cpp` (603), `pybind/pyint_dispatch.hpp` (137), `pybind/complex_arg.hpp` (61). Preserves keep-set overload ordering (`numpy_scalar` before `py::int_`/`double`/`complex128`).
- `binding_array_export` (`ADAPTER`): Fractures `pybind/tensor_py.cpp` (1,566 LOC -> hub + 4 `_topo_tensor_py/` leaves under 500 LOC each) and absorbs `generator_py.cpp`, `algo_py.cpp`, `random_py.cpp`.
- `binding_unitensor_export` (`ADAPTER`): Fractures `pybind/unitensor_py.cpp` (2,735 LOC -> hub + 4 `_topo_unitensor_py/` leaves under 700 LOC each) and absorbs `bond_py.cpp`, `symmetry_py.cpp`, `physics_related_py.cpp`.
- `binding_linalg_export` (`ADAPTER`): Splits `pybind/linalg_py.cpp` (814 LOC -> hub + 2 `_topo_linalg_py/` leaves).
- `binding_network_export` (`ADAPTER`): Absorbs `pybind/network_py.cpp`, `ncon_py.cpp`, and `linop_py.cpp` (`PyLinOp` registers a `SolverCallbackHandle` through `modeling_api_contract` so C++ Krylov invokes Python `matvec` without touching pybind11).
- `numpy_buffer_exchange` (`ADAPTER`): Implements zero-copy `Storage.numpy()`, `Tensor.numpy()`, and `from_numpy` using `py::capsule` holding a pinned `BufferHandle` token (`#941 ruling 4`).
- `script_glue_extend` (`ADAPTER`): Absorbs `cytnx/__init__.py` (185), `*_conti.py`, `cytnx/utils.py`; retains `_validate_blas_runtime()` calling public `Dot`/`Matmul`/`Eigh`/`Gesdd`; deletes dead `"torch"` branch.
- `diagram_graph_render` (`ADAPTER`): Absorbs `print_diagram`, `print_block`, `PrintNet`, `Network.Diagram` (graphviz optional extra), and presentation printers from `include/utils/print.hpp`.
- `modeling_api_contract` (`PORT`): Pure DTO/Handle interface to `conn_presentation_modeling`.
- `memory_api_contract` (`PORT`): Pure DTO/Handle interface to `conn_presentation_memory`.

### 6.5 Boundary Connectors / Bindings and plane_law_pack Preview (`@P_presentation`)
- **Connectors**: `conn_packaging_presentation` (header staging + wheel), `conn_presentation_modeling`, `conn_presentation_memory`.
- **SSOT bindings**: presentation -> `@P_ssot` for public DTO/handle types.
- **plane_law_pack (sections 0-6)**: Authorizes Google C++ style (no leading `_` in C++) and Google Python style (leading `_` permitted in Python); bans direct `#include` of vendor math/CUDA headers; mandates `<800` LOC fracture hubs; projects `pytests/` and `downstream_find_package/` in section 5.

---

## 7. Plane Chapter 4: `@P_modeling` (Physical and Mathematical Tensor Semantics)

### 7.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (Sec. 1.2.8)**: Distinct state owner of logical mathematical and physical objects (`Symmetry`, `Bond`, `UniTensor`, `Tensor` logical views, `Network` slot graphs, `LinOp`, `Krylov` iteration states).
- **In-Scope**: Strictly acyclic 4-layer domain semantics (M1 foundations -> M2 unlabeled arrays -> M3 labeled symmetric/fermionic `UniTensor` + `Physics` -> M4 `Network`, `ncon`, `LinOp`/Krylov). Preserves all physics/numerical invariants (`type_promote`, rank-0 scalar vs `{1}`, fermion swap signs, `cacheL`/`cacheR` contract semantics).
- **Strictly Forbidden**: Any raw host/GPU pointers (`void*`, `StorageImplementation`), any vendor headers (`<mkl.h>`, `<cuda*.h>`, `<cutensor*.h>`, `<cutensornet.h>`), any `UNI_*` build flags, any contraction-order cost tuning or arena byte-offset math (owned by `@P_planner`), and any file stream I/O (owned by `@P_persistence`).

### 7.2 Internal Layered Dependency DAG (Strict Acyclic M4 -> M3 -> M2 -> M1)

```mermaid
flowchart TB
  subgraph modelSpace ["@P_modeling (Acyclic 4-Layer Domain Space)"]
    mComp["modeling_graph_compose [ADAPTER]"]
    pPlan["planner_submit_contract [PORT]"]
    pRun["backend_launch_contract [PORT]"]
    pCodec["codec_meta_contract [PORT]"]
    pMatv["solver_matvec_contract [PORT]"]

    subgraph layerM4 ["Layer M4: Network and Krylov"]
      netSlot["network_slot_define [DOMAIN_CORE]"]
      netGo["network_graph_launch [DOMAIN_CORE]"]
      nconS["network_ncon_compile [DOMAIN_CORE]"]
      kryS["krylov_solver_iterate [DOMAIN_CORE]"]
    end

    subgraph layerM3 ["Layer M3: Physical and Symmetric UniTensor"]
      symS["symmetry_rule_validate [DOMAIN_CORE]"]
      bndS["bond_space_validate [DOMAIN_CORE]"]
      utId["unitensor_identity_state [DOMAIN_CORE]"]
      utDn["unitensor_dense_operate [DOMAIN_CORE]"]
      utBk["unitensor_block_operate [DOMAIN_CORE]"]
      utFm["unitensor_fermion_operate [DOMAIN_CORE]"]
      utCt["unitensor_pair_contract [DOMAIN_CORE]"]
      utDc["unitensor_block_decompose [DOMAIN_CORE]"]
      phyS["physics_operator_build [DOMAIN_CORE]"]
    end

    subgraph layerM2 ["Layer M2: Unlabeled Dense Array (Zero UniTensor Coupling)"]
      arLay["array_layout_index [DOMAIN_CORE]"]
      arEl["array_element_compute [DOMAIN_CORE]"]
      arMm["array_matrix_multiply [DOMAIN_CORE]"]
      arDc["array_factor_decompose [DOMAIN_CORE]"]
      arSh["array_shape_transform [DOMAIN_CORE]"]
      arRn["array_random_sample [DOMAIN_CORE]"]
    end

    subgraph layerM1 ["Layer M1: Algebraic Foundations"]
      dtPr["dtype_promote_resolve [DOMAIN_CORE]"]
      scOp["scalar_value_operate [DOMAIN_CORE]"]
      ixVc["index_vector_compute [DOMAIN_CORE]"]
    end

    nconS --> netSlot
    netGo --> netSlot
    netGo --> utId
    netGo --> pPlan
    netGo --> pRun
    netSlot --> pCodec
    kryS --> pMatv
    kryS --> arMm
    kryS --> utCt

    utCt --> utDn
    utCt --> utBk
    utCt --> utFm
    utCt --> pPlan
    utCt --> pRun
    utDc --> utId
    utDc --> arDc
    utDn --> utId
    utDn --> arLay
    utBk --> utId
    utBk --> symS
    utBk --> bndS
    utBk --> arLay
    utFm --> utBk
    bndS --> symS
    utId --> bndS
    utId --> pCodec
    phyS --> utDn

    arEl --> arLay
    arEl --> dtPr
    arEl --> scOp
    arEl --> pPlan
    arEl --> pRun
    arMm --> arLay
    arMm --> dtPr
    arMm --> pPlan
    arMm --> pRun
    arDc --> arLay
    arDc --> dtPr
    arDc --> pPlan
    arDc --> pRun
    arSh --> arLay
    arSh --> ixVc
    arRn --> arLay
    arLay --> ixVc
    arLay --> pCodec
    mComp -.->|"wires ports"| pPlan
  end
```

### 7.3 Physical Directory Tree (SPACE 3-mirror)

```text
proto/modeling/
|-- modeling_domain_shell.prg
|-- modeling_graph_compose/...
|-- planner_submit_contract/...
|-- backend_launch_contract/...
|-- codec_meta_contract/...
|-- solver_matvec_contract/...
|-- dtype_promote_resolve/...
|-- scalar_value_operate/...
|-- index_vector_compute/...
|-- array_layout_index/...
|-- array_element_compute/...          # + _topo_elementwise
|-- array_matrix_multiply/...
|-- array_factor_decompose/...         # + _topo_decompose
|-- array_shape_transform/...
|-- array_random_sample/...
|-- symmetry_rule_validate/...
|-- bond_space_validate/...
|-- unitensor_identity_state/...
|-- unitensor_dense_operate/...        # + _topo_dense_ut
|-- unitensor_block_operate/...        # + _topo_block_ut
|-- unitensor_fermion_operate/...      # + _topo_fermion_ut
|-- unitensor_pair_contract/...
|-- unitensor_block_decompose/...
|-- physics_operator_build/...
|-- network_slot_define/...
|-- network_graph_launch/...
|-- network_ncon_compile/...
`-- krylov_solver_iterate/...
impl/modeling/<sites>/...
test/modeling/<sites>/...              # gtest UniTensor/Network/linalg parity
```

### 7.3b First-Level Baseline Directory Map

| Baseline first-level | `@P_modeling` layers |
|----------------------|----------------------|
| `include/` + `src/` Type/Scalar/utils vec | M1 |
| `include/Tensor.hpp`, `src/Tensor.cpp`, `src/backend/Tensor_impl.cpp`, `src/Accessor.cpp`, `src/Generator.cpp`, `src/algo/`, `src/random/`, `src/stat/`, unlabeled `src/linalg/` | M2 |
| `include/{UniTensor,Bond,Symmetry,Physics}.hpp` + matching `src/*` | M3 |
| `include/{Network,Gncon,LinOp,ncon}.hpp` + `src/Network*`, `RegularNetwork`, `ncon`, Krylov `src/linalg/Lanczos*`, `Arnoldi*` | M4 |
| Save/Load bodies | **excluded** -> `@P_persistence` |
| Vendor/`UNI_*` branches | **excluded** -> planner/kernel |

### 7.4 Site-by-Site Specification and Baseline Mapping (27 sites = 1 ADAPTER + 4 PORT + 22 DOMAIN_CORE)

- **Composition / Ports (5 sites)**:
  - `modeling_graph_compose` (`ADAPTER`): Wires intra-plane PORT edges and layer DAGs; no physics algorithms.
  - `planner_submit_contract` (`PORT`): Cold emit `NetworkIRSpec` / `OpRequestSpec` toward `conn_modeling_planner`.
  - `backend_launch_contract` (`PORT`): Hot `execute(PlanHandle, BufferHandles)` / eager fast-path toward `conn_modeling_backend`.
  - `codec_meta_contract` (`PORT`): Metadata DTO boundary toward `conn_modeling_persistence`.
  - `solver_matvec_contract` (`PORT`): `SolverCallbackHandle` matvec boundary for Krylov/`PyLinOp`.
- **Layer M1 (3 sites)**:
  - `dtype_promote_resolve` (`DOMAIN_CORE`): Absorbs `Type.type_promote` from `include/Type.hpp` and `src/Type.cpp` (`#858/#982` real/complex precision rules; strips `sizeof(MKL_INT)`).
  - `scalar_value_operate` (`DOMAIN_CORE`): Absorbs `src/backend/Scalar.cpp` (513) and arithmetic methods of `include/backend/Scalar.hpp` (759).
  - `index_vector_compute` (`DOMAIN_CORE`): Absorbs `include/utils/*` and `src/utils/{cartesian,dynamic_arg_resolver,str_utils,utils,vec2d_col_sort,vec_argsort,vec_concatenate,vec_erase,vec_intersect,vec_io,vec_map,vec_print,vec_range,vec_sort,vec_unique,vec_where}.cpp` stripped of `UniTensor`/`Tensor`/`Network`/`Storage` includes.
- **Layer M2 (6 sites -- unlabeled arrays only)**:
  - `array_layout_index` (`DOMAIN_CORE`): Absorbs `src/Tensor.cpp` (993, minus Save/Load), `src/backend/Tensor_impl.cpp` (471), `include/Tensor.hpp` (1,841, split into logical view API), `src/Accessor.cpp`, and `is_void()`/`is_scalar()`/`rank()` predicates (`include/utils/is.hpp` array predicates).
  - `array_element_compute` (`DOMAIN_CORE`): Fractures unlabeled `Add`, `Sub` (1,228), `Mul` (930), `Div` (1,261), `Mod` (1,208), `Pow`, `Pow_`, `Cpr`, `Abs`, `Abs_`, `Conj`, `Conj_`, `Exp`, `Exp_`, `Expf`, `Expf_`, `Inv`, `Inv_`, `iAdd`, `iSub`, `iMul`, `iDiv`, `Arithmetic_shape.hpp`, `iArithmetic_visit.hpp` into 4 `<800`-LOC `_topo_elementwise/` leaves.
  - `array_matrix_multiply` (`DOMAIN_CORE`): Absorbs unlabeled `Matmul`, `Matmul_dg`, `Gemm`, `Gemm_Batch`, `Ger`, `Dot`, `Vectordot`, `Outer`, `Kron`, `Tensordot`, `Tensordot_dg`, `Directsum`, `Sum`, `Max`, `Min`, `Norm`, `Trace`, `Det`.
  - `array_factor_decompose` (`DOMAIN_CORE`): Fractures unlabeled `Svd`, `Gesvd`, `Rsvd` (1,179), `Hosvd`, `Qr`, `Qdr`, `Eig`, `Eigh`, `InvM`, `InvM_`, `Lstsq`, `ExpH`, `ExpM`, `Tridiag`, `Diag`, `Rand_isometry`, `Svd_truncate`, `Gesvd_truncate`, `Eigh_truncate` into 4 `<800`-LOC `_topo_decompose/` leaves.
  - **Live Slice note (anti-drift):** While the vertical HPC slice expands, Gemm/Det and unlabeled LAPACK ops ship as **separate** `array_*_operate` sites (e.g. `array_gemm_operate`, `array_det_operate`, `array_invm_operate`, …) under the live `@P_modeling` census. `array_factor_decompose` remains a **later consolidation** target — do not tear down live per-op sites to force-fit this hub. Det/Gemm are **not** required to live only under `array_matrix_multiply` during Slice expansion.
  - `array_shape_transform` (`DOMAIN_CORE`): Absorbs `src/Generator.cpp`, `src/algo/{Concatenate,Hsplit,Vsplit,Hstack,Vstack,Matric,Sort}.cpp`, and `src/stat/histogram.cpp`.
  - `array_random_sample` (`DOMAIN_CORE`): Absorbs `src/random/{normal,normal_,uniform,uniform_,random_tensor}.cpp`.
- **Layer M3 (9 sites -- physical/symmetric tensors)**:
  - `symmetry_rule_validate` (`DOMAIN_CORE`): Absorbs `src/Symmetry.cpp` and `Symmetry.hpp` (`U1`, `Zn`, `FermionParity`, `FermionNumber`).
  - `bond_space_validate` (`DOMAIN_CORE`): Absorbs `src/Bond.cpp` and `Bond.hpp` (`KET`/`BRA`/`REGULAR`, qnums, degeneracies).
  - `unitensor_identity_state` (`DOMAIN_CORE`): Absorbs `src/UniTensor_base.cpp` (831 -> trimmed under 600 LOC after removing serialization/printing) and `src/UniTensor.cpp` delegation layer (minus `_Save`/`_Load`).
  - `unitensor_dense_operate` (`DOMAIN_CORE`): Fractures `src/DenseUniTensor.cpp` (1,728 LOC -> hub + 3 `_topo_dense_ut/` leaves).
  - `unitensor_block_operate` (`DOMAIN_CORE`): Fractures `src/BlockUniTensor.cpp` (2,127 LOC -> hub + 3 `_topo_block_ut/` leaves; removes `#ifdef UNI_MKL` block at line 1083).
  - `unitensor_fermion_operate` (`DOMAIN_CORE`): Fractures `src/BlockFermionicUniTensor.cpp` (2,872 LOC -> hub + 4 `_topo_fermion_ut/` leaves; isolates fermion swap-sign invariants).
  - `unitensor_pair_contract` (`DOMAIN_CORE`): Consolidates pairwise `Contract` (`cacheL`/`cacheR`) for Dense, Block, and BlockFermionic forms, emitting `OpRequestSpec` to `@P_planner`/`@P_kernel_backend`.
  - `unitensor_block_decompose` (`DOMAIN_CORE`): Consolidates all 35 `UniTensor` overloads removed from `src/linalg/` plus `src/linalg/block_truncation_helpers.hpp`.
  - `physics_operator_build` (`DOMAIN_CORE`): Absorbs `src/Physics.cpp` (`spin`, `pauli`, `qgates`).
- **Layer M4 (4 sites -- networks and Krylov)**:
  - `network_slot_define` (`DOMAIN_CORE`): Absorbs `src/Network.cpp`, `src/Network_base.cpp`, and slot/label wiring from `src/RegularNetwork.cpp` (1,132 LOC -> split cleanly; removes `std::shared_ptr<cutensornet>` and file I/O). (`Gncon` and `FermionNetwork` gated by Decision 6.)
  - `network_graph_launch` (`DOMAIN_CORE`): Cold-path emits `NetworkIRSpec` to `@P_planner`, caches returned `PlanHandle`, and hot-path launches directly via `backend_launch_contract`.
  - `network_ncon_compile` (`DOMAIN_CORE`): Absorbs `src/ncon.cpp`.
  - `krylov_solver_iterate` (`DOMAIN_CORE`): Absorbs `src/LinOp.cpp`, `src/linalg/{Lanczos,Lanczos_ER,Lanczos_Exp,Lanczos_Gnd,Lanczos_Gnd_Ut,Arnoldi}.cpp` (852 LOC split cleanly across `LanczosFamily.cpp` and `ArnoldiDriver.cpp`), and `Lanczos_Gnd_breakdown.hpp`.

### 7.5 Boundary Connectors / Bindings and plane_law_pack Preview (`@P_modeling`)
- **Connectors**: `conn_presentation_modeling`, `conn_modeling_planner`, `conn_modeling_backend`, `conn_modeling_persistence`.
- **SSOT bindings**: modeling -> `@P_ssot` for `TensorMeta`, IR specs, handles.
- **plane_law_pack (sections 0-6)**: Strict `.rg` banned-include predicate forbidding `<mkl.h>`, `<cuda*.h>`, `<cutensor*.h>`, `<cutensornet.h>`, `<pybind11/*>`, `<fstream>`, and `UNI_*` macros; section 4 locks `type_promote`, rank-0 scalar vs `{1}`, and fermion swap signs; section 5 projects `tests/linalg_test/`, `UniTensor`, `Network`, and `example/` parity tests.

---

## 8. Plane Chapter 5: `@P_planner` (Control-Plane Lowering, Strategy, and Arena Planning)

### 8.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (Sec. 1.2.8)**: Distinct state owner of compiled block-algebra IR, contraction trees, `Layout x Backend` cost models, global liveness and Workspace Arena offset tables, and the compiled plan signature cache.
- **In-Scope**: Turning declarative `NetworkIRSpec` or `OpRequestSpec` + hardware/layout capability snapshots into a frozen `MemoryArenaPlan` (for `@P_memory_layout`) and `KernelScheduleSpec` (for `@P_kernel_backend`), caching `PlanHandle`s across repeated sweeps, and providing a lightweight 1-op eager fast-path.
- **Strictly Forbidden**: Direct memory allocation (`malloc`/`cudaMalloc`), direct kernel invocation (GEMM/cuBLAS/cuTensorNet execution), vendor headers, or mutating user tensor data.

### 8.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph planSpace ["@P_planner (Control-Plane Compiler and Strategy Space)"]
    plComp["planner_pipeline_compose [ADAPTER]"]
    sLow["symbol_sector_lower [DOMAIN_CORE]"]
    cOrd["contraction_order_solve [DOMAIN_CORE]"]
    lbNeg["layout_backend_negotiate [DOMAIN_CORE]"]
    mPlan["memory_arena_plan [DOMAIN_CORE]"]
    pCache["plan_signature_cache [DOMAIN_CORE]"]
    pLay["layout_plan_contract [PORT]"]
    pBak["backend_plan_contract [PORT]"]

    plComp --> pCache
    plComp --> sLow
    plComp --> cOrd
    plComp --> lbNeg
    plComp --> mPlan
    plComp --> pLay
    plComp --> pBak
    cOrd --> sLow
    lbNeg --> cOrd
    lbNeg --> pLay
    lbNeg --> pBak
    mPlan --> lbNeg
    mPlan --> pLay
  end
```

### 8.3 Physical Directory Tree (SPACE 3-mirror)

```text
proto/planner/
|-- planner_control_path.prg
|-- planner_pipeline_compose/...
|-- symbol_sector_lower/...
|-- contraction_order_solve/...
|-- layout_backend_negotiate/...
|-- memory_arena_plan/...
|-- plan_signature_cache/...
|-- layout_plan_contract/...
`-- backend_plan_contract/...
impl/planner/<sites>/...
test/planner/<sites>/...
```

### 8.3b First-Level Baseline Directory Map

| Baseline first-level | `@P_planner` |
|----------------------|--------------|
| `include/search_tree.hpp`, `src/search_tree.cpp` | `contraction_order_solve` |
| `include/contraction_tree.hpp`, `src/contraction_tree.cpp` | `contraction_order_solve` |
| Scattered `is_diag` / sector logic in UniTensor/linalg | `symbol_sector_lower` |
| `#ifdef UNI_MKL` Gemm_Batch policy in BlockUniTensor | `layout_backend_negotiate` |
| New Arena liveness (absent in baseline) | `memory_arena_plan` |
| Network session cache patterns | `plan_signature_cache` |

### 8.4 Site-by-Site Specification and Baseline Mapping (8 sites)

- `planner_pipeline_compose` (`ADAPTER`): Entry pipeline receiving `NetworkIRSpec` / `OpRequestSpec`; checks `plan_signature_cache` first, else runs lowering -> order -> negotiation -> arena planning -> cold materialization across `layout_plan_contract` and `backend_plan_contract`.
- `symbol_sector_lower` (`DOMAIN_CORE`): Lowers symmetry sector tables, fermion swap signs, `is_diag` flags, and `type_promote` outputs into flat block-algebra IR nodes. Eliminates the 322 scattered `is_diag` checks in baseline.
- `contraction_order_solve` (`DOMAIN_CORE`): Absorbs `src/search_tree.cpp`, `include/search_tree.hpp` (`OptimalTreeSolver`, `PseudoUniTensor`), and `src/contraction_tree.cpp` (`ContractionTree`). Strictly preserves exact heuristic tie-breaking order (`AGENTS.md` physics guardrail). Also evaluates whole-network offload eligibility (all operands on one GPU + `cuQuantum` capability present).
- `layout_backend_negotiate` (`DOMAIN_CORE`): Queries `LayoutCapabilityProfile` and `KernelCapabilityProfile` to pick both the physical memory representation and the **vendor subplane** (`VendorKind` in `KernelScheduleSpec`) per IR node:
  - Example 1 (MKL present, fp/complex block contraction): selects `BlockPacked` (or grouped pointer array) + `vendor_host_matrix` site `mkl_gemm_batch_adapt` (replaces `#ifdef UNI_MKL` in `BlockUniTensor.cpp:1083`).
  - Example 2 (OpenBLAS only): selects `BlockSegmented` + per-block `vendor_dense_host` site `kernel_dense_blas` (legacy stem under that subplane) Gemm.
  - Example 2b (integer/bool dtype): selects `vendor_host_native` site `kernel_host_native` Matmul.
  - Example 3 (Single GPU + cuTENSOR): selects `DenseContiguous`/`BlockPacked` device slab + `vendor_cutensor` cuTensordot (avoiding explicit transpose scratchpad).
  - Example 4 (Single GPU + cuQuantum whole-network): lowers whole graph to `vendor_cuquantum` cutensornet descriptor.
  - Extension hooks: future operator-fusion pass and multi-GPU sharding/collective pass live cleanly inside this site.
- `memory_arena_plan` (`DOMAIN_CORE`): Computes exact liveness intervals `[birth_step, death_step]` of every intermediate block and transpose buffer across the lowered schedule, packs non-overlapping intervals into ONE contiguous Workspace Arena (`MemoryArenaPlan` with byte offsets and alignment), enforces baseline device placement policy (explicit user device first, same-device error on mismatch, output follows input), honors `cacheL`/`cacheR` and view aliasing, and marks truncated decompositions (`Svd_truncate`, `Eigh_truncate`) with upper-bound workspace + `DYNAMIC_EXTENT_POST_TRUNCATE` output allocation policy.
- `plan_signature_cache` (`DOMAIN_CORE`): LRU/signature cache keyed by `(graph_topology, block_shapes, dtypes, devices, capability_hash)` so repeated DMRG/TDVP/iTEBD sweeps pay zero replanning cost; includes `EagerMicroPlan.cpp` for O(1) single-op lowering (`Add`, `Matmul`, `at`).
- `layout_plan_contract` (`PORT`): Pure DTO boundary to `conn_planner_memory`.
- `backend_plan_contract` (`PORT`): Pure DTO boundary to `conn_planner_backend`.

### 8.5 Boundary Connectors / Bindings and plane_law_pack Preview (`@P_planner`)
- **Connectors**: `conn_modeling_planner`, `conn_planner_memory`, `conn_planner_backend`.
- **SSOT bindings**: planner -> `@P_ssot` for IR/capability/arena plan types.
- **plane_law_pack (sections 0-6)**: Zero vendor headers or raw pointer casts; section 4 enforces `OptimalTreeSolver` tie-break invariance and non-overlapping live-interval proofs for Arena slot reuse; section 5 projects contraction-order golden tests and DMRG sweep planning benchmarks.

---

## 9. Plane Chapter 6: `@P_memory_layout` (Physical Memory Representations and Arenas)

### 9.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (Sec. 1.2.8)**: Distinct state owner -- sole owner of physical host/GPU byte allocations, pluggable memory representation layouts, Workspace Arenas, peer-to-peer device transfers, device topology registry, external borrowed NumPy buffers, and `ArenaLease` lifetimes.
- **In-Scope**: Physical allocation (`Alloc_cpu`, `cuAlloc_gpu`), exact-size `Storage` invariants (`#941`), pluggable layout adapters (Dense, Diagonal, Block-Segmented, Block-Packed, External Borrow, future CSR/COO and Multi-GPU Sharded), Workspace Arena pooling, cold-path `ArenaLease` issuance/revocation, typed element mutation/casting (`Cast`, `GetElems`, `SetElems`).
- **Strictly Forbidden**: Any linear-algebra compute kernels (GEMM, SVD, QR, Eigh, cuTENSOR, cuQuantum), any contraction ordering, any `UniTensor`/`Network` metadata, or any persistent vendor math handles (`cuLibraryHandle` belongs in `@P_kernel_backend`).

### 9.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph memSpace ["@P_memory_layout (Memory Representations and Workspace Arenas)"]
    mComp["memory_layout_compose [ADAPTER]"]
    lPort["layout_format_contract [PORT]"]

    subgraph repAdapters ["Pluggable Memory Representation Adapters"]
      lDen["layout_dense_contiguous [ADAPTER]"]
      lDia["layout_diagonal_compact [ADAPTER]"]
      lSeg["layout_block_segmented [ADAPTER]"]
      lPak["layout_block_packed [ADAPTER]"]
      lExt["layout_external_borrow [ADAPTER]"]
    end

    subgraph arenaCore ["Arena Pool, Leasing and Mutation"]
      aPool["arena_workspace_pool [DOMAIN_CORE]"]
      aLse["arena_lease_issue [DOMAIN_CORE]"]
      bMut["buffer_element_mutate [DOMAIN_CORE]"]
    end

    subgraph memSub ["Host / GPU Memory and Topology Adapters"]
      hMem["memory_host_allocate [ADAPTER]"]
      dMem["memory_device_allocate [ADAPTER]"]
      pXfr["memory_peer_transfer [ADAPTER]"]
      dTop["device_topology_query [ADAPTER]"]
    end

    mComp --> lPort
    mComp --> aPool
    mComp --> aLse
    mComp --> bMut
    lDen --> lPort
    lDia --> lPort
    lSeg --> lPort
    lPak --> lPort
    lExt --> lPort
    aLse --> aPool
    aLse --> lPort
    aPool --> hMem
    aPool --> dMem
    lDen --> hMem
    lDen --> dMem
    lPak --> aPool
    lSeg --> hMem
    lSeg --> dMem
    bMut --> lPort
    bMut --> pXfr
    pXfr --> dTop
    dMem --> dTop
  end
```

### 9.3 Physical Directory Tree (SPACE 3-mirror)

```text
proto/memory_layout/
|-- memory_layout_arena.prg
|-- memory_layout_compose/...
|-- layout_format_contract/...
|-- layout_dense_contiguous/...
|-- layout_diagonal_compact/...
|-- layout_block_segmented/...
|-- layout_block_packed/...
|-- layout_external_borrow/...
|-- arena_workspace_pool/...
|-- arena_lease_issue/...
|-- buffer_element_mutate/...          # + _topo_buffer_mutate
|-- memory_host_allocate/...
|-- memory_device_allocate/...
|-- memory_peer_transfer/...
`-- device_topology_query/...
impl/memory_layout/<sites>/...
test/memory_layout/<sites>/...
```

### 9.3b First-Level Baseline Directory Map

| Baseline first-level | `@P_memory_layout` |
|----------------------|--------------------|
| `include/backend/Storage.hpp`, `src/backend/Storage*.cpp` | layout_* + allocate/transfer |
| `src/backend/utils_internal_cpu/{Alloc,Set*,Cast,Get*,...}` | `memory_host_allocate`, `buffer_element_mutate` |
| `src/backend/utils_internal_gpu/{cuAlloc,cuSet*,cuCast,...}` | `memory_device_allocate`, `buffer_element_mutate` |
| `src/Device.cpp`, `src/Device_gpu.cu`, `include/Device.hpp` | `device_topology_query` |
| NumPy borrow / exact-size Storage rules (#941) | `layout_external_borrow` |
| New Arena pool/lease (absent as first-class) | `arena_workspace_pool`, `arena_lease_issue` |

### 9.4 Site-by-Site Specification and Baseline Mapping (14 sites)

- `memory_layout_compose` (`ADAPTER`): Composition root wiring layout adapters to `layout_format_contract`.
- `layout_format_contract` (`PORT`): Uniform internal contract allowing new memory formats (e.g., `layout_sparse_compressed`, `layout_multidevice_sharded`) to plug in without changing upstream callers.
- `layout_dense_contiguous` (`ADAPTER`): Contiguous/strided dense buffer ownership (`StorageImplementation<T>` core).
- `layout_diagonal_compact` (`ADAPTER`): Compact 1D diagonal representation (`is_diag`), isolating diagonal memory layout from dense ops.
- `layout_block_segmented` (`ADAPTER`): Independent per-sector block storage (backward-compatible with `get_block`/`put_block` and OpenBLAS per-block loops).
- `layout_block_packed` (`ADAPTER`): Packs multiple symmetry sector blocks into ONE contiguous host/device slab with an offset/pointer table -- directly accelerating MKL `Gemm_Batch` and GPU `cublasGemmStridedBatchedEx`.
- `layout_external_borrow` (`ADAPTER`): Manages zero-copy external buffer ownership and exact-size invariants for NumPy (`#941 ruling 2 & 4`; `Storage_base` borrow/capsule semantics).
- `arena_workspace_pool` (`DOMAIN_CORE`): Allocates and recycles contiguous host/GPU Workspace Arenas per `MemoryArenaPlan` plus thread-local scratch arenas for eager ops.
- `arena_lease_issue` (`DOMAIN_CORE`): Issues pinned `ArenaLease` DTOs (base addresses, byte extents, slot offsets, device IDs, generation/lease tokens) across `conn_memory_backend` during cold plan materialization, and enforces revocation before arena reclamation (lifetime declared on `arena_lease_issue.rg` as a plane-local OPAQUE_HANDLE lifetime extension per Sec. 1.1.4 / Part 3 (not in `.trg`)).
- `buffer_element_mutate` (`DOMAIN_CORE`): Fractures the 6 >800-LOC baseline element/cast monoliths -- `Cast_cpu.cpp` (1,421), `SetElems_contiguous_cpu.cpp` (1,343), `SetElems_cpu.cpp` (1,130), `cuCast_gpu.cu` (1,559), `cuSetElems_contiguous_gpu.cu` (1,712), `cuSetElems_gpu.cu` (1,534), plus `GetElems_*`, `SetZeros_*`, `SetArange_*`, `Complexmem_*`, `Storage_base.cpp`, `StorageImplementation.cpp` -- into 5 typed `<800`-LOC `_topo_buffer_mutate/` leaves using C++20 templates/variant dispatch.
- `memory_host_allocate` (`ADAPTER`): Absorbs `src/backend/utils_internal_cpu/Alloc_cpu.hpp`.
- `memory_device_allocate` (`ADAPTER`): Absorbs `src/backend/utils_internal_gpu/cuAlloc_gpu.{hpp,cu}`.
- `memory_peer_transfer` (`ADAPTER`): Absorbs host<->device and `cudaMemcpyPeer` paths from `StorageImplementation.cpp`.
- `device_topology_query` (`ADAPTER`): Absorbs `src/Device.cpp` and `src/Device_gpu.cu` (`Ngpus`, `CanAccessPeer`, `getname`, `Print_Property`).

### 9.5 Boundary Connectors / Bindings and plane_law_pack Preview (`@P_memory_layout`)
- **Connectors**: `conn_presentation_memory`, `conn_planner_memory`, `conn_memory_backend`, `conn_memory_persistence`.
- **SSOT bindings**: memory_layout -> `@P_ssot` for `LayoutSpec`, `ArenaLease`, `BufferHandle`.
- **plane_law_pack (sections 0-6)**: Allows CUDA runtime memory headers (`<cuda_runtime_api.h>`) ONLY in `memory_device_allocate`, `memory_peer_transfer`, `device_topology_query`, and GPU `_topo_buffer_mutate/` leaves; bans all math library headers (`<mkl.h>`, `<cublas_v2.h>`, `<cutensor.h>`, `<cutensornet.h>`); section 4 locks `#941` exact-size allocation and `ArenaLease` lifetime safety.

---

## 10. Plane Chapter 7: `@P_kernel_backend` (Zero-DTO Control Layer + Vendor Subplanes)

### 10.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (Sec. 1.2.8)**: Distinct execution substrate -- sole owner of CUDA compute kernels, external C/Fortran/GPU vendor math libraries, persistent vendor handles, `std::variant` kernel dispatch, and the compiled hot-path `PlanExecutor`.
- **In-Scope**: Binding `KernelScheduleSpec` (including `VendorKind`) + `ArenaLease` into an executable `PlanHandle`; executing schedules on leased memory with zero per-op DTOs; a **control layer** at the plane root plus pluggable **vendor `[[subplanes]]`** (one directory per library source) that publish capability bits into an aggregated `KernelCapabilityProfile` and translate vendor errors into `@P_ssot.ErrorCode`.
- **Control vs vendor split (anti-drift)**: Control-layer sites never `#include` vendor math headers. Each vendor subplane links its libs PRIVATE. **Zero** `[[intra_plane_edges]]` or AST includes between vendor subplanes. OpenBLAS and MKL are **separate** subplanes -- never one dual-vendor ADAPTER.
- **Strictly Forbidden**: Direct inclusion of `Tensor.hpp`, `UniTensor.hpp`, or `Network.hpp`; direct user-facing allocation policy; any global `*_ii` function-pointer lookup tables (all dispatch uses C++20 `std::variant` per `AGENTS.md` `#650/#938`); collapsing multiple library sources into one site stem.

### 10.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph kernSpace ["@P_kernel_backend"]
    subgraph control ["Control layer ROOT"]
      kComp["backend_dispatch_compose ADAPTER"]
      kPort["kernel_family_contract PORT"]
      pBind["plan_schedule_bind"]
      pExec["plan_schedule_execute"]
      eFast["op_fastpath_execute"]
      sHold["session_graph_retain"]
    end

    subgraph vNative ["subplane vendor_host_native"]
      fNat["kernel_host_native ADAPTER"]
    end
    subgraph vOb ["subplane vendor_dense_host"]
      fObBlas["kernel_dense_blas ADAPTER CBLAS Gemm"]
      fObLapack["kernel_dense_lapack ADAPTER LAPACKE"]
    end
    subgraph vMkl ["subplane vendor_host_matrix"]
      fMkl["mkl_gemm_adapt / mkl_lapack_adapt"]
    end
    subgraph vHptt ["subplane vendor_hptt"]
      fHptt["kernel_tensor_transpose"]
    end
    subgraph vArp ["subplane vendor_arpack"]
      fArp["kernel_sparse_eigen"]
    end
    subgraph vCuN ["subplane vendor_cuda_native"]
      fCuN["device native adapters"]
    end
    subgraph vCuB ["subplane vendor_device_matrix"]
      fCuB["cublas adapters"]
    end
    subgraph vCuT ["subplane vendor_cutensor"]
      fCuT["cutensor adapters"]
    end
    subgraph vCuQ ["subplane vendor_cuquantum"]
      fCuQ["cuquantum adapters"]
    end

    kComp --> pBind
    kComp --> pExec
    kComp --> eFast
    kComp --> kPort
    pBind --> kPort
    pBind --> sHold
    pExec --> kPort
    eFast -->|"VendorKind"| vNative
    eFast -->|"VendorKind"| vOb
    eFast -.-> vMkl
    eFast -.-> vHptt
    eFast -.-> vArp
    eFast -.-> vCuN
    eFast -.-> vCuB
    eFast -.-> vCuT
    eFast -.-> vCuQ
    fNat --> kPort
    fObBlas --> kPort
    fObLapack --> kPort
    fMkl -.-> kPort
    fHptt -.-> kPort
    fArp -.-> kPort
    fCuN -.-> kPort
    fCuB -.-> kPort
    fCuT -.-> kPort
    fCuQ -.-> kPort
  end
```

### 10.3 Physical Directory Tree (SPACE 3-mirror)

```text
proto/kernel_backend/
|-- kernel_backend_dispatch.prg          # CONTROL sites + [[subplanes]] census
|-- backend_dispatch_compose/...
|-- kernel_family_contract/...           # vendor-facing PORT (stem may later rename)
|-- plan_schedule_bind/...
|-- plan_schedule_execute/...
|-- op_fastpath_execute/...
|-- session_graph_retain/...
|-- vendor_host_native/vendor_host_native.prg
|   `-- kernel_host_native/...
|-- vendor_dense_host/vendor_dense_host.prg
|   |-- kernel_dense_blas/...            # CBLAS Gemm only (legacy stem)
|   `-- kernel_dense_lapack/...          # LAPACKE Det/Gesvd/Sdd/Eigh/Eig/Qr/InvM/Lstsq
|-- vendor_host_matrix/vendor_host_matrix.prg            # later
|-- vendor_hptt/vendor_hptt.prg          # later
|-- vendor_arpack/vendor_arpack.prg      # later
|-- vendor_cuda_native/...               # later
|-- vendor_device_matrix/...                    # later (cuBLAS; cusolver/curand as sibling vendor_* )
|-- vendor_cutensor/...                  # later
`-- vendor_cuquantum/...                 # later
impl/kernel_backend/<control sites>/...
impl/kernel_backend/vendor_*/<sites>/...
test/kernel_backend/...                  # 1:1 mirrors + benchmarks projection
```

### 10.3b First-Level Baseline Directory Map

| Baseline first-level | `@P_kernel_backend` |
|----------------------|---------------------|
| `src/backend/*_internal_interface.*` | control: `backend_dispatch_compose` |
| `src/backend/linalg_internal_cpu/` non-LAPACK, `algo_internal_cpu/`, `random_internal_cpu/` | `vendor_host_native` / `kernel_host_native` |
| `include/backend/lapack_wrapper.hpp` OpenBLAS CBLAS Gemm | `vendor_dense_host` / `kernel_dense_blas` |
| `include/backend/lapack_wrapper.hpp` OpenBLAS/LAPACKE decompose | `vendor_dense_host` / `kernel_dense_lapack` |
| MKL `Gemm_Batch` / MKL headers | `vendor_host_matrix` (separate subplane; NOT under openblas) |
| HPTT path in Movemem | `vendor_hptt` |
| `arpack_wrapper.hpp`, arpack helpers | `vendor_arpack` |
| `src/backend/linalg_internal_gpu/` native utils | `vendor_cuda_native` |
| cuBLAS / cuSOLVER / cuRAND / CUB + `cuLibraryHandle` | `vendor_device_matrix` / `vendor_cusolver` (split; not one mega site) |
| cuTENSOR / `cuTNPerm_gpu.cu` | `vendor_cutensor` |
| `src/utils/cutensornet.*`, cuQuantum SVD/QR | `vendor_cuquantum` |

### 10.4 Site-by-Site Specification and Baseline Mapping

**Control layer (plane root):**

- `backend_dispatch_compose` (`ADAPTER`): Replaces `linalg_internal_interface.{hpp,cpp}`, `utils_internal_interface.{hpp,cpp}` (885), and `random_internal_interface.{hpp,cpp}`. Aggregates per-vendor `KernelCapabilityProfile` for `@P_planner`.
- `kernel_family_contract` (`PORT`): Pure internal interface implemented by every vendor adapter (and future ROCm/SYCL/NCCL vendors). Operates on typed buffer spans derived from `ArenaLease` -- zero `Tensor`/`UniTensor` types. Control layer speaks only this PORT + schedule DTOs.
- `plan_schedule_bind` (`DOMAIN_CORE`): Cold-path binder taking `KernelScheduleSpec` (with `VendorKind`) + `ArenaLease`, resolving concrete `std::variant` kernel entries and pre-computing slot pointer offsets + vendor handle bindings, returning opaque `PlanHandle`.
- `plan_schedule_execute` (`DOMAIN_CORE`): **Zero-DTO Hot-Path Runner** over the leased Workspace Arena.
- `op_fastpath_execute` (`DOMAIN_CORE`): 1-op eager descriptors; dispatches by `schedule.vendor_kind` into **exactly one** vendor subplane site.
- `session_graph_retain` (`DOMAIN_CORE`): Holds `ExecutionSessionHandle` for stateful whole-network plans.

**Vendor subplane adapters (illustrative; stems under each `vendor_*` dir):**

- `vendor_host_native` / `kernel_host_native` (`ADAPTER`, always built): Non-LAPACK CPU kernels (integer/bool Matmul, algo/random helpers, non-HPTT Movemem), stripped of `Tensor.hpp`.
- `vendor_dense_host` / `kernel_dense_blas` (`ADAPTER`, OpenBLAS only): OpenBLAS **CBLAS Gemm** surface only (`gemm_f64`/`f32`/`c64`/`c128`). Legacy stem name may remain; **must not** include `<mkl.h>` or host LAPACKE decompose entry points.
- `vendor_dense_host` / `kernel_dense_lapack` (`ADAPTER`, OpenBLAS only): OpenBLAS **LAPACKE** dense surface (`Det`, `Gesvd`, `Sdd`/`Svd`, `Eigh`, `Eig`, `Qr`, `InvM`, `Lstsq`, …). **must not** include `<mkl.h>`; **must not** absorb CBLAS Gemm (that stays on `kernel_dense_blas`).
- `vendor_host_matrix` / `mkl_gemm_adapt` (+ lapack/batch sites): MKL-only paths including `Gemm_Batch`; **must not** include OpenBLAS headers.
- `vendor_hptt` / transpose adapter (`USE_HPTT`): HPTT Movemem path.
- `vendor_arpack` / sparse eigen adapter: `arpack_wrapper.hpp` and helpers.
- `vendor_cuda_native`: native GPU kernels from `linalg_internal_gpu/` / `utils_internal_gpu/` (`#988`, `#1229`).
- `vendor_device_matrix` / `vendor_cusolver`: cuBLAS/cuSOLVER/cuRAND/CUB + persistent handles (`#1144/#1146`).
- `vendor_cutensor`: cuTensordot / cuTNPerm (fracture under 800 LOC).
- `vendor_cuquantum`: cutensornet / cuQuantum SVD/QR on pure IR + Arena device pointers.

### 10.5 Boundary Connectors / Bindings and plane_law_pack Preview (`@P_kernel_backend`)
- **Connectors**: `conn_packaging_backend`, `conn_planner_backend`, `conn_memory_backend`, `conn_modeling_backend`.
- **SSOT bindings**: kernel_backend -> `@P_ssot` for schedules (incl. `VendorKind`), handles, error codes.
- **plane_law_pack (sections 0-6)**: Whitelists vendor headers **per vendor subplane** (`<cblas.h>`/`lapacke` only under `vendor_dense_host`; `<mkl.h>` only under `vendor_host_matrix`; `<cublas_v2.h>` only under `vendor_device_matrix`; `<cutensor.h>` only under `vendor_cutensor`; `<cutensornet.h>` only under `vendor_cuquantum`). Bans cross-vendor includes and vendor↔vendor PORT edges. Bans `*_ii` lookup tables and illegal device-side launches (`#1229`); section 4 enforces `#988`, `#1144/#1146`, and `cuda::std::complex<T>` rules; section 5 projects CPU + GPU kernel unit tests and `benchmarks/`.

---

## 11. Plane Chapter 8: `@P_persistence` (Wire-Format Codecs and File I/O)

### 11.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (Sec. 1.2.8)**: Distinct external contract boundary (backward-compatible binary/text on-disk formats `.cytnx`, `.cytn`, `.cyst`, `.cybd`, `.cysym`, `.net`) and distinct execution substrate (filesystem I/O streams).
- **In-Scope**: Consolidating all `_Save`/`_Load`/`Savefile`/`Fromfile`/`Tofile` logic scattered across 15+ baseline files, magic-number versioning (`555` legacy, `556` versioned v1), deprecated `SparseUniTensor` rejection, and direct streaming of raw tensor buffers without bouncing through `@P_modeling`.
- **Strictly Forbidden**: Any linear algebra, symmetry math, vendor math/CUDA headers, or holding long-lived tensor memory state.

### 11.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph persSpace ["@P_persistence (Wire-Format Codecs)"]
    cComp["codec_format_compose [ADAPTER]"]
    fVer["format_version_dispatch [DOMAIN_CORE]"]
    mPort["meta_stream_contract [PORT]"]
    bPort["buffer_io_contract [PORT]"]

    cBuf["buffer_stream_codec [ADAPTER]"]
    cArr["array_file_codec [ADAPTER]"]
    cBnd["bond_symmetry_codec [ADAPTER]"]
    cUt["unitensor_file_codec [ADAPTER]"]
    cNet["network_script_codec [ADAPTER]"]

    cComp --> fVer
    cComp --> cBuf
    cComp --> cArr
    cComp --> cBnd
    cComp --> cUt
    cComp --> cNet
    cBuf --> fVer
    cBuf --> bPort
    cArr --> fVer
    cArr --> mPort
    cArr --> bPort
    cBnd --> fVer
    cBnd --> mPort
    cUt --> fVer
    cUt --> cBnd
    cUt --> mPort
    cUt --> bPort
    cNet --> mPort
  end
```

### 11.3 Physical Directory Tree (SPACE 3-mirror)

```text
proto/persistence/
|-- persistence_codec_plane.prg
|-- codec_format_compose/...
|-- format_version_dispatch/...
|-- buffer_stream_codec/...
|-- array_file_codec/...
|-- bond_symmetry_codec/...
|-- unitensor_file_codec/...
|-- network_script_codec/...
|-- meta_stream_contract/...
`-- buffer_io_contract/...
impl/persistence/<sites>/...
test/persistence/<sites>/...           # golden .cytnx/.net round-trips
```

### 11.3b First-Level Baseline Directory Map

| Baseline first-level | `@P_persistence` |
|----------------------|------------------|
| Save/Load in `src/backend/Storage.cpp` | `buffer_stream_codec` |
| Save/Load in `src/Tensor.cpp` | `array_file_codec` |
| Save/Load in `src/Bond.cpp`, `src/Symmetry.cpp` | `bond_symmetry_codec` |
| `_Save`/`_Load` in UniTensor family | `unitensor_file_codec` |
| `.net` Fromfile/Savefile in Network/Gncon | `network_script_codec` |
| Magic/version checks in UniTensor.cpp | `format_version_dispatch` |
| `tests/test_data_base/`, `tests/testNet.net` | test mirrors / fixtures |

### 11.4 Site-by-Site Specification and Baseline Mapping (9 sites)

- `codec_format_compose` (`ADAPTER`): Dispatches save/load requests by file format and object kind.
- `format_version_dispatch` (`DOMAIN_CORE`): Enforces magic `555`/`556`, version `1`, endianness/header checks, and deprecated `SparseUniTensor` rejection (extracted from `src/UniTensor.cpp:15-43`).
- `buffer_stream_codec` (`ADAPTER`): `.cyst` binary codec and raw byte stream transfer (`src/backend/Storage.cpp` Save/Load/Tofile/Fromfile).
- `array_file_codec` (`ADAPTER`): `.cytn` unlabeled tensor codec and `Tofile`/`Fromfile` (`src/Tensor.cpp` Save/Load).
- `bond_symmetry_codec` (`ADAPTER`): `.cybd` and `.cysym` codecs (`src/Bond.cpp`, `src/Symmetry.cpp` Save/Load).
- `unitensor_file_codec` (`ADAPTER`): `.cytnx` Dense, Block, and BlockFermionic codecs (`src/UniTensor.cpp`, `DenseUniTensor.cpp`, `BlockUniTensor.cpp`, `BlockFermionicUniTensor.cpp` `_Save`/`_Load`).
- `network_script_codec` (`ADAPTER`): `.net` text file parser/writer (`src/RegularNetwork.cpp` `Fromfile`/`Savefile`, `Network_base.cpp`, `RegularGncon.cpp` if retained).
- `meta_stream_contract` (`PORT`): Boundary to `conn_modeling_persistence`.
- `buffer_io_contract` (`PORT`): Boundary to `conn_memory_persistence`.

### 11.5 Boundary Connectors / Bindings and plane_law_pack Preview (`@P_persistence`)
- **Connectors**: `conn_modeling_persistence` (metadata), `conn_memory_persistence` (raw buffer byte streaming).
- **SSOT bindings**: persistence -> `@P_ssot` for file header / meta DTOs.
- **plane_law_pack (sections 0-6)**: Whitelists `<fstream>` and `<filesystem>` strictly inside `@P_persistence`; section 4 guarantees bit-exact round-trip compatibility with all legacy `.cytnx`/`.net` fixtures in `cytnx_baseline_snapshot/tests/test_data_base/` and `tests/testNet.net`.

---

## 12. Connector Contract Catalog + SSOT Bindings (RFC 1.9)

### 12.1 Domain↔Domain Connector Planes (11)

Every behavioral Domain↔Domain edge is registered in `proto/root_space_bind.prg` under `[[cross_plane_connectors]]`, strictly 1-to-1, with its own Connector `PLANE_PRG` under `proto/connectors/<id>/`. Payloads are SSOT types / `OPAQUE_HANDLE`s only (protocol/ABI mediation; no domain business logic).

1. **`conn_packaging_backend`** (`@P_packaging` <-> `@P_kernel_backend`, Build-Time): Passes resolved vendor targets (`MKL`/`OpenBLAS`/`ARPACK`/`HPTT`/`CUDA`/`cuTENSOR`/`cuQuantum`) and private compile defs strictly into `@P_kernel_backend`. Forbidden: leaking `PUBLIC` vendor defs to sibling planes.
2. **`conn_packaging_presentation`** (`@P_packaging` <-> `@P_presentation`, Build/Package-Time): Stages C++ public headers for `find_package(Cytnx)` and packages Python extension + scripts + `.pyi` stubs into pip wheels and Conda artifacts.
3. **`conn_presentation_modeling`** (`@P_presentation` <-> `@P_modeling`, Cold + Warm API): Carries user API commands (`TensorMeta`, `NetworkIRSpec`, `OpRequestSpec`, `KrylovConfigSpec`, `BufferHandle`/`TensorHandle`), and registers `SolverCallbackHandle` for `PyLinOp::matvec`. Forbidden: raw `py::object` pointers crossing into `@P_modeling`.
4. **`conn_presentation_memory`** (`@P_presentation` <-> `@P_memory_layout`, Compatibility Boundary): Carries public `Storage` ops, `Device` topology queries, and NumPy zero-copy `BufferHandle` pin/unpin requests (`#941`). Forbidden: kernel dispatch.
5. **`conn_modeling_planner`** (`@P_modeling` <-> `@P_planner`, Control Plane -- Cold Path): Sends `NetworkIRSpec` / `OpRequestSpec` + input layout metadata; receives `PlanHandle` + output `TensorMeta` + required buffer binding table.
6. **`conn_planner_memory`** (`@P_planner` <-> `@P_memory_layout`, Control Plane -- Cold Path): Reads `LayoutCapabilityProfile` + `DeviceTopologySnapshot`; submits `MemoryArenaPlan` to reserve/materialize Workspace Arena.
7. **`conn_planner_backend`** (`@P_planner` <-> `@P_kernel_backend`, Control Plane -- Cold Path): Reads `KernelCapabilityProfile` (including preferred layouts per family); submits `KernelScheduleSpec` for binding.
8. **`conn_memory_backend`** (`@P_memory_layout` <-> `@P_kernel_backend`, Control Plane Materialization -- Cold Path Once): Transfers one pinned `ArenaLease` (base host/device pointers, slot offsets, alignment, device IDs, lease token) to bind `PlanHandle`, and revokes lease on plan teardown. Forbidden: per-op/per-GEMM hot-path round-trips.
9. **`conn_modeling_backend`** (`@P_modeling` <-> `@P_kernel_backend`, Data Plane -- Hot Path): Invokes `execute(PlanHandle, bound_BufferHandles)` or 1-op eager fast-path directly on leased memory. Zero replanning, zero multi-layer DTO marshaling.
10. **`conn_modeling_persistence`** (`@P_modeling` <-> `@P_persistence`, I/O Path): Transfers `TensorMeta`, `BondSpec`, `SymmetrySpec`, `NetworkIRSpec`, and `LayoutSpec` for metadata encoding/decoding.
11. **`conn_memory_persistence`** (`@P_memory_layout` <-> `@P_persistence`, I/O Streaming Path): Streams raw bytes directly between `BufferHandle` backing storage and disk streams without copying through `@P_modeling`.

**Removed vs 1.0:** `conn_packaging_ssot` (SSOT is not a Domain↔Domain behavioral edge).

### 12.2 `[[ssot_bindings]]` (read-only; no Connector directories)

Directed edges Domain/Connector -> `@P_ssot` for inert types (`PURE_DTO|ENUM|TYPE_ALIAS|OPAQUE_HANDLE|DESCRIPTOR`). Minimum set:

- `bind_packaging_ssot`, `bind_presentation_ssot`, `bind_modeling_ssot`, `bind_planner_ssot`,
  `bind_memory_ssot`, `bind_kernel_ssot`, `bind_persistence_ssot`,
  plus one bind per Connector Plane that projects wire DTOs.

Consumer site `.rg` uses `source_kind = "SSOT_TYPE_REF"` + `bond_id`.

### 12.3 Minimal Connector Site Census (stress-test floor)

Each Connector Plane `PLANE_PRG` censuses at least:

- `protocol_schema_define` (`PORT`): pure wire/ABI schema surface (SSOT-typed).
- `protocol_adapt_forward` (`ADAPTER`): endpoint A projection/transport.
- `protocol_adapt_reverse` (`ADAPTER`): endpoint B projection/transport (omit only if strictly unidirectional and documented).

Hot-path connector `conn_modeling_backend` must keep adaptation off the sweep critical path (bind once; execute uses opaque handles only).

---

## 13. End-to-End HPC Runtime Sequence Diagrams

### 13.1 Workflow A: Whole-Network Contraction (DMRG / TDVP / iTEBD -- Cold Compile Once, Hot Zero-DTO Sweep 1,000x)

```mermaid
sequenceDiagram
  participant User as "@P_presentation"
  participant Model as "@P_modeling"
  participant Plan as "@P_planner"
  participant Mem as "@P_memory_layout"
  participant Kern as "@P_kernel_backend"

  Note over User,Kern: COLD PATH (runs once per Network topology / shape signature)
  User->>Model: PutUniTensor(A, B, C, ...), Launch()
  Model->>Plan: compile(NetworkIRSpec) [conn_modeling_planner]
  Plan->>Mem: query LayoutCapabilities & DeviceTopology [conn_planner_memory]
  Plan->>Kern: query KernelCapabilities & PreferredLayouts [conn_planner_backend]
  Plan->>Plan: Lower sectors -> OptimalTreeSolver -> Layout x Backend -> Arena Liveness
  Plan->>Mem: materialize(MemoryArenaPlan) [conn_planner_memory]
  Mem->>Kern: issue pinned ArenaLease (1 contiguous slab) [conn_memory_backend]
  Plan->>Kern: bind(KernelScheduleSpec, ArenaLease) -> PlanHandle [conn_planner_backend]
  Plan-->>Model: return cached PlanHandle + output TensorMeta

  Note over User,Kern: HOT PATH (repeated 1,000+ DMRG sweeps -- ZERO multi-layer DTOs)
  loop Every Sweep with Updated Tensor Contents
    User->>Model: Launch()
    Model->>Kern: execute(PlanHandle, bound BufferHandles) [conn_modeling_backend]
    Kern->>Kern: Run all GEMM / BatchedGemm / cuTensordot / cuTensorNet directly on leased Arena
    Kern-->>Model: completion status (ErrorCode::Ok)
  end
```

### 13.2 Workflow B: Dynamic-Extent Truncated Decomposition (`Svd_truncate` / `Eigh_truncate`)

```mermaid
sequenceDiagram
  participant Model as "@P_modeling"
  participant Plan as "@P_planner"
  participant Mem as "@P_memory_layout"
  participant Kern as "@P_kernel_backend"

  Model->>Plan: plan(OpRequestSpec: Svd_truncate, chi_max, cutoff)
  Plan->>Mem: reserve upper-bound SVD workspace in Arena (target MemoryDomain fixed)
  Mem->>Kern: issue ArenaLease + DynamicOutputPolicy(target_domain)
  Plan-->>Model: PlanHandle
  Model->>Kern: execute(PlanHandle, input_BufferHandle, cutoff_params)
  Kern->>Kern: Run Gesvd/cuSvd in leased workspace -> evaluate singular values -> kept_chi
  Kern->>Mem: allocate exact truncated output BufferHandles in target_domain
  Kern-->>Model: output BufferHandles + kept_chi metadata
```

### 13.3 Workflow C: Reverse Callback Across Language Boundary (`PyLinOp` + Lanczos / Arnoldi)

```mermaid
sequenceDiagram
  participant PyUser as "@P_presentation (PyLinOp)"
  participant Model as "@P_modeling (krylov_solver_iterate)"
  participant Kern as "@P_kernel_backend (kernel_sparse_eigen / ARPACK)"

  PyUser->>Model: register SolverCallbackHandle + start Lanczos/Arnoldi [conn_presentation_modeling]
  loop Krylov Iteration
    Model->>PyUser: invoke(SolverCallbackHandle, vec_in_Handle) -> vec_out_Handle
    PyUser->>PyUser: Python subclass matvec(vec_in)
    PyUser-->>Model: return vec_out_Handle
    Model->>Kern: execute ARPACK/dense Arnoldi update on leased workspace [conn_modeling_backend]
  end
  Model-->>PyUser: eigenvalues + eigenvectors
```

### 13.4 Workflow D: Zero-Copy NumPy Sharing (`#941`) and Direct Persistence Streaming

```mermaid
sequenceDiagram
  participant PyUser as "@P_presentation (numpy_buffer_exchange)"
  participant Model as "@P_modeling"
  participant Mem as "@P_memory_layout"
  participant Pers as "@P_persistence"

  Note over PyUser,Mem: Zero-Copy NumPy View (#941 ruling 4)
  PyUser->>Mem: pin_host_buffer(BufferHandle) [conn_presentation_memory]
  Mem-->>PyUser: host_ptr, exact_size, dtype, release_token (wrapped in py::capsule)

  Note over Model,Pers: Multi-GB .cytnx Save without copying buffers through @P_modeling
  Model->>Pers: save_meta(TensorMeta, BondSpec, SymmetrySpec, block_BufferHandles) [conn_modeling_persistence]
  Pers->>Mem: stream_read(block_BufferHandles) [conn_memory_persistence]
  Mem-->>Pers: contiguous byte chunks -> written to .cytnx (magic 556, v1)
```

---

## 14. 29-Monolith (>800 LOC) Decomposition and Fracture Matrix

Every file exceeding Sec. 1.2.5 (`L_max = 800` LOC) in `cytnx_baseline_snapshot` has a deterministic decomposition target:

- `include/UniTensor.hpp` (6,339 LOC) -> Split across `@P_ssot/schema_tensor_define`, `@P_presentation/facade_tensor_expose`, and `@P_modeling` (`unitensor_identity_state`, `unitensor_dense_operate`, `unitensor_block_operate`, `unitensor_fermion_operate`).
- `include/linalg.hpp` (3,529 LOC) -> Split across `@P_presentation/facade_tensor_expose` and `@P_modeling` (`array_element_compute`, `array_matrix_multiply`, `array_factor_decompose`, `unitensor_block_decompose`, `krylov_solver_iterate`).
- `src/BlockFermionicUniTensor.cpp` (2,872 LOC) -> `@P_modeling/unitensor_fermion_operate` (`FermionUniTensorHub.cpp` + 4 `_topo_fermion_ut/` micro-contracted leaves).
- `pybind/unitensor_py.cpp` (2,735 LOC) -> `@P_presentation/binding_unitensor_export` (`UniTensorPyHub.cpp` + 4 `_topo_unitensor_py/` leaves).
- `src/BlockUniTensor.cpp` (2,127 LOC) -> `@P_modeling/unitensor_block_operate` (`BlockUniTensorHub.cpp` + 3 `_topo_block_ut/` leaves) + `unitensor_pair_contract` (`#ifdef UNI_MKL` moved to `@P_planner` + `@P_kernel_backend`).
- `include/Tensor.hpp` (1,841 LOC) -> `@P_presentation/facade_array_expose` + `@P_modeling/array_layout_index` + `@P_ssot/schema_layout_define`.
- `src/DenseUniTensor.cpp` (1,728 LOC) -> `@P_modeling/unitensor_dense_operate` (`DenseUniTensorHub.cpp` + 3 `_topo_dense_ut/` leaves).
- `cuSetElems_contiguous_gpu.cu` (1,712), `cuCast_gpu.cu` (1,559), `cuSetElems_gpu.cu` (1,534), `Cast_cpu.cpp` (1,421), `SetElems_contiguous_cpu.cpp` (1,343), `SetElems_cpu.cpp` (1,130) -> `@P_memory_layout/buffer_element_mutate` (`BufferMutateHub.cpp` + 5 templated C++20 `_topo_buffer_mutate/` leaves).
- `pybind/tensor_py.cpp` (1,566 LOC) -> `@P_presentation/binding_array_export` (`TensorPyHub.cpp` + 4 `_topo_tensor_py/` leaves).
- `cuTNPerm_gpu.cu` (1,507 LOC) -> `@P_kernel_backend/kernel_device_contraction` (split into `CuTnPerm.cu` + `_topo_cutensor/` leaves below 800 LOC).
- `Div.cpp` (1,261), `Sub.cpp` (1,228), `Mod.cpp` (1,208), `Mul.cpp` (930) -> `@P_modeling/array_element_compute` (unlabeled ops in `_topo_elementwise/`) + `@P_modeling/unitensor_block_decompose` (UniTensor overloads).
- `Rsvd.cpp` (1,179 LOC) -> `@P_modeling/array_factor_decompose` (`_topo_decompose/RsvdHosvdExp.cpp`) + `unitensor_block_decompose`.
- `RegularNetwork.cpp` (1,132 LOC) -> Split across `@P_modeling/network_slot_define`, `@P_modeling/network_graph_launch`, `@P_persistence/network_script_codec`, and `@P_kernel_backend/kernel_device_network`.
- `Storage.hpp` (1,025) and `StorageImplementation.cpp` (909) -> Split across `@P_memory_layout` (`layout_dense_contiguous`, `memory_host_allocate`, `memory_device_allocate`, `memory_peer_transfer`, `buffer_element_mutate`) and `@P_persistence/buffer_stream_codec`.
- `src/Tensor.cpp` (993 LOC) -> `@P_modeling/array_layout_index` + `@P_persistence/array_file_codec`.
- `utils_internal_interface.cpp` (885 LOC) -> Retired; replaced by `std::variant` dispatch in `@P_kernel_backend/backend_dispatch_compose`.
- `src/linalg/Arnoldi.cpp` (852 LOC) -> `@P_modeling/krylov_solver_iterate/ArnoldiDriver.cpp` + `@P_kernel_backend/kernel_sparse_eigen`.
- `src/UniTensor_base.cpp` (831 LOC) -> `@P_modeling/unitensor_identity_state` (serialization and diagram printing extracted to `@P_persistence` / `@P_presentation`).
- `pybind/linalg_py.cpp` (814 LOC) -> `@P_presentation/binding_linalg_export` (hub + 2 `_topo_linalg_py/` leaves).
- `include/backend/lapack_wrapper.hpp` (810 LOC) -> `@P_kernel_backend/vendor_dense_host` (and MKL-only pieces -> `vendor_host_matrix`; split into bridge + decomp files per vendor subplane).

---

## 15. HPC Extensibility Proof (4 Concrete Future Scenarios)

To demonstrate that this architecture scales cleanly beyond current baseline capabilities without cross-plane churn:

1. **Scenario 1 -- Adding Sparse Tensor Formats (CSR / COO / Block-CSR)**:
   - `@P_ssot`: Add `SparseCompressed` variant to `schema_layout_define`.
   - `@P_memory_layout`: Add one new `ADAPTER` site `layout_sparse_compressed` implementing `layout_format_contract`.
   - `@P_kernel_backend`: Add sparse BLAS/cuSPARSE ops in the matching vendor subplanes (`vendor_dense_host` / `vendor_device_matrix` / future sparse vendor) reporting `supports_sparse_compressed`.
   - `@P_planner`: Teach `layout_backend_negotiate` when to select `SparseCompressed`.
   - **Zero changes** to `@P_modeling` (`Network`, `UniTensor`, `Bond`, `Symmetry`) or `@P_persistence` metadata layers.

2. **Scenario 2 -- Adding a New Hardware Vendor Backend (e.g., AMD ROCm/HIP or Intel SYCL)**:
   - `@P_packaging`: Add discovery adapter under `vendor_accel_resolve`.
   - `@P_memory_layout`: Add device allocator/transfer adapter for the new memory domain.
   - `@P_kernel_backend`: Add new library-family `ADAPTER` sites implementing `kernel_family_contract` and publishing `KernelCapabilityProfile`.
   - **Zero changes** to `@P_modeling`, `@P_planner` core passes, `@P_presentation`, or `@P_persistence`.

3. **Scenario 3 -- Multi-GPU & Distributed Cluster Execution (MPI / NCCL)**:
   - `@P_planner`: Add a `partition_schedule_pass` inside `layout_backend_negotiate` + `memory_arena_plan` inserting `AllReduce`/`P2PTransfer` ops into `KernelScheduleSpec`.
   - `@P_memory_layout`: Add `layout_multidevice_sharded` adapter managing per-GPU shard arenas and P2P staging buffers.
   - `@P_kernel_backend`: Add a collective communication adapter family (NCCL/MPI) and multi-stream execution in `plan_schedule_execute`.
   - **Physics modeling (`@P_modeling`) remains untouched.**

4. **Scenario 4 -- Operator Fusion & Asynchronous CUDA Streams**:
   - `@P_planner`: Add fusion pass (e.g., fusing `permute + cast + scale` or `transpose + GEMM`) and stream dependency DAG annotations in `KernelScheduleSpec`.
   - `@P_kernel_backend`: `plan_schedule_execute` schedules independent block contractions concurrently across per-device CUDA streams inside the leased Arena.

---

## 16. Incremental Migration Strategy, Verification Protocol, and Professor Sign-Off Checklist

### 16.1 Why Incremental Strangler-Fig Migration (Never a Big-Bang Rewrite)

A 98k-LOC scientific library cannot be rewritten in a single pass without risking silent numerical regressions. After professor sign-off on this specification, implementation proceeds in **small, independently reviewable, benchmarked Strangler-Fig slices** strictly inside `cytnx_treatment_rg/` following Sec. 1.1.6–Sec. 1.1.8 / Part 2:

- **Gate 0 (Constitutional Bootstrap)**: Draft `proto/root_space_bind.prg` (`SPACE_PRG`, `state = DRAFT`), each top `PLANE_PRG` with embedded `plane_law_pack` sections 0-6, and register `[[planes]]` / `[[cross_plane_connectors]]` / `[[ssot_bindings]]` / `[[root_entry_hubs]]`. `A_draft` MUST NOT set `AUTHORIZED`. Pause for `TIER_0_HUMAN` authorization (Sec. 2.2).
- **Slice 1 (`@P_packaging` + `@P_ssot`)**: Build isolated per-plane CMake targets + `[[ssot_bindings]]` + `BuildManifest` (+ optional codegen tooling). Verify zero illegal Domain↔Domain includes at compile time.
- **Slice 2 (First Vertical HPC Slice -- CPU Unlabeled `Matmul` + Arena + `PlanHandle`)**: Stand up minimal `@P_memory_layout` (`Dense` + `WorkspaceArena` + `ArenaLease`), `@P_kernel_backend` control layer + `vendor_host_native` + `vendor_dense_host` (stems `kernel_host_native` / `kernel_dense_blas` / `kernel_dense_lapack` under those subplanes), `@P_planner` (1-op micro-plan), and `@P_modeling` (`dtype_promote_resolve` + `array_matrix_multiply`). Verify exact numerical parity against baseline `IntegerMatmul_test`, `DtypePromotion_test`, and `Zero_extent_test` (Matmul-relevant asserts first). **Owned Matmul result surface (Slice-2b strangler):** gtest observes SSOT POD `Dtype` + `LayoutDesc` + `BufferHandle`/`ArenaLease` (bytes owned by `@P_memory_layout`). Do **not** invent a modeling-local `Tensor` class; baseline `Tensor` facade stays `@P_presentation` / later slices. Zero-extent additive identity is **cold** arena materialize + zero-fill (no hot BLAS call). Hot path remains zero per-op DTO/alloc on PlanHandle repeat. Unlabeled LAPACK ops expand via `vendor_dense_host/kernel_dense_lapack` plus per-op modeling sites matching the Matmul/Det vertical pattern (not a forced early `array_factor_decompose` hub).
- **Slice 3 (Full Unlabeled Array Algebra & Eager Fast-Path)**: Complete `@P_modeling` Layers M1-M2 (including live per-op LAPACK modeling sites and later optional consolidation into `array_factor_decompose`), `@P_memory_layout` `buffer_element_mutate`, and CPU/HPTT/ARPACK adapters. Verify full baseline unlabeled `Tensor`/`linalg`/`algo`/`random`/`stat` gtest parity.
- **Slice 4 (Physical `UniTensor`, `Network`, Full `@P_planner`, and Arena Reuse Benchmark)**: Complete `@P_modeling` Layers M3-M4, `@P_planner` (`OptimalTreeSolver` + `BlockPacked` MKL `Gemm_Batch` negotiation + Arena liveness), and benchmark DMRG/TDVP/iTEBD sweeps against baseline via `cross-revision-benchmark`.
- **Slice 5 (`@P_persistence`, `@P_presentation`, and GPU Kernel Families)**: Complete all 6 file codecs, C++ compatibility facade, `<800`-LOC pybind11 bindings, NumPy zero-copy, `PyLinOp`, and CUDA/cuBLAS/cuSOLVER/cuRAND/CUB/cuTENSOR/cuQuantum adapters.
- **Slice 6 (Distribution & Packaging Release Gate)**: Verify `cmake --install` + `downstream_find_package`, `pip` wheel build + `artifact_smoke_test`, `.pyi` stub `mypy` check, and Conda/Pixi recipes.

### 16.2 Non-Negotiable Numerical and ABI Red Lines (Human Review Required on Any Suspect Delta)

1. Reverse dtype enum ordering (`ComplexDouble=1 < ... < Bool=11`) and `Type.type_promote(a, b)` (`#858`, `#982`).
2. Rank-0 scalar vs shape `{1}` semantics (`Tensor` vs `UniTensor`).
3. `OptimalTreeSolver` heuristic tie-breaking order (observable contraction order).
4. Fermionic swap signs and parity/number conservation in `BlockFermionicUniTensor`.
5. `#988`: GPU in-place `cuMul`/`cuDiv` non-contiguous guard and CPU-resident length-1 scalar RHS rule.
6. `#1229`: Absolute ban on CUDA device-side kernel launches and device-side `cudaMemcpy*`.
7. `#941`: Exact-size `Storage` allocation and zero-copy NumPy `py::capsule` lifetime guarantee.
8. `#1144/#1146`: Persistent per-device `cuLibraryHandle` reuse (no per-call create/destroy).

### 16.3 Professor Review and Decision Sign-Off Checklist

Before drafting `proto/root_space_bind.prg` and plane_law_pack sections 0-6, please ratify the following architectural decisions:

1. **8-Plane HPC Topology**: Confirm `@P_ssot`, `@P_packaging`, `@P_presentation`, `@P_modeling`, `@P_planner`, `@P_memory_layout`, `@P_kernel_backend`, and `@P_persistence`, together with the cold-path `ArenaLease` / hot-path `PlanHandle` zero-DTO execution split.
2. **Build Toolchain inside `@P_packaging`**: Confirm keeping modernized per-plane CMake + `scikit-build-core` (seamless `find_package(Cytnx)` continuity) vs evaluating an alternative build frontend (e.g., Meson + `meson-python`).
3. **`@P_presentation` Granularity**: Confirm keeping `@P_presentation` as one plane (14 sites) vs splitting native facade vs script binding via `[[subplanes]]` (`BUILD_PYTHON=OFF` drops the script subplane cleanly).
4. **SSOT access model**: Confirm Domain/Connector -> `@P_ssot` via `[[ssot_bindings]]` only (no `conn_packaging_ssot` Connector Plane). Optional `schema_codegen_run` remains packaging-local tooling, not a substitute for bindings.
5. **Public `Storage`, Raw Pointers, and NumPy Zero-Copy**: Confirm retaining `conn_presentation_memory` for full backward compatibility with public `Storage`, `Tensor::ptr()`/`gpu_ptr()`, and NumPy zero-copy (`#941`).
6. **Legacy and Stub Modules**: Confirm disposition (keep, deprecate, or remove) for `Gncon` (C++-only duplicate of `Network`), `FermionNetwork.cpp` (10-line empty stub), and the dead `"torch"` branch in `cytnx/__init__.py`.
7. **Connector cardinality**: Confirm 11 Domain↔Domain Connector Planes + SSOT bindings set in Sec. 12.
8. **Site stress-test counts**: Confirm 10/11/14/27/8/14/14/9 Domain/SSOT site cardinalities plus minimal connector site census.

### Living addenda (implementation continuity)

Phase A Meta/Layout/negotiate/Arena efficiency and Phase B1 thin-UniTensor
geometry-via-control-plane are tracked in:
`docs/refactoring/addendum_phase_ab_geometry_control_plane_v1.md`.
That addendum does not derogate Sec 7.4 / Sec 10 vendor topology; it records
enforcement choices (thin operate sites; hand-rolled Movemem under
vendor_host_native; HPTT deferred).

---

## Appendix A. v2 Change Log vs 1.0

- Rebased constitution cites and mount model to RFC 1.9 (SPACE 3-mirror, `proto/root_space_bind.prg`, legal roles, `plane_law_pack` in `PLANE_PRG`, `[[ssot_bindings]]`).
- Preserved HPC cold/hot Arena + zero-DTO hot path, packaging/version/env plane depth, fracture matrix, migration gates, numerical red lines.
- Dropped physical `conn_packaging_ssot`; catalog now 11 Domain connectors + SSOT bindings; added minimal connector site census.
- Added measured baseline evidence companion and per-plane first-level directory maps.
- Site stress test: unmerged presentation/planner/memory/persistence/kernel bullets; modeling reconciled to 27 = 1 ADAPTER + 4 PORT + 22 DOMAIN_CORE.
- Companion artifacts: `baseline_scan_evidence_v2.md`, `architecture_skeleton_v2.md`.
- Pre-sign-off bugfix: 3-segment top `PLANE_PRG` basenames (Sec. 1.2.3); Sec. 6.2 `[[subplanes]]` wording; V4 illegal-role restore; `arena_lease_issue` lifetime on `.rg`.
