# Cytnx HPC Architecture and Refactoring Specification (rg-framework Edition)

Version: 1.0
Document Status: DRAFT -- Architecture and Refactoring Specification for Academic and Engineering Review (No Implementation Code Written)
Target Group Directory: `cytnx_treatment_rg/`
Read-Only Reference Baseline: `cytnx_baseline_snapshot/`
Governing Constitution: `.cursor/rules/rg-01-supreme-invariants.mdc`, `.cursor/rules/rg-02-constitutional-norms.mdc`, `.cursor/rules/rg-03-delegation-ordinance.mdc`, and workspace `AGENTS.md`.

---

## 1. Executive Summary and Architectural Motivation

Cytnx is a C++20 / CUDA 20 / Python tensor-network library targeting quantum many-body physics workloads (DMRG, ED, TDVP, iTEBD). An audit of `cytnx_baseline_snapshot` (~97,881 LOC across `include/`, `src/`, `pybind/`, and `cytnx/`, plus ~1,500 LOC of CMake/packaging/release scripts) reveals that the current codebase behaves as an eager, layer-by-layer interpreter compiled into a single monolithic CMake target. While functional, this architecture imposes severe friction on HPC performance, hardware extensibility, compiler build hygiene, and autonomous-agent maintainability.

This specification defines an enterprise-grade HPC refactoring architecture strictly conforming to `rg-framework` (`rg-01`, `rg-02`, `rg-03`). Its purpose is twofold:

1. Give professors, physics/HPC researchers, and systems engineers a complete, reviewable blueprint of every architectural layer, boundary, memory lifecycle, and migration gate before any code is refactored.
2. Eliminate "infinite free-space improvisation" for human contributors and future AI coding agents by specifying not only top-level planes, but the exact **internal dependency DAG, physical `impl/` + `proto/` directory tree, site-by-site baseline file mapping, connector payload contracts, and numerical invariants** of every plane.

Core architectural transformation:

- **Monolithic Build -> Dedicated `@P_packaging` Plane**: Compiles every space as an isolated build target so `rg-01 A.2` (zero cross-space AST imports) is enforced physically by the C++/CUDA compiler and linker, while unifying C++ SDK (`find_package(Cytnx)`), PyPI `pip` wheel, and Conda/Pixi distribution.
- **Eager Ad-Hoc Interpretation -> Control Plane vs Data Plane Split**:
  - **Control Plane (Cold Path)**: `@P_modeling` declares physical tensor networks (`Network`, `UniTensor`, `Bond`, `Symmetry`, `LinOp`); `@P_planner` lowers physics into block-algebra IR, negotiates `Memory Layout x Compute Backend` capabilities, runs `OptimalTreeSolver`, and computes a global intermediate-liveness `MemoryArenaPlan`.
  - **Data Plane (Hot Path)**: `@P_memory_layout` materializes ONE contiguous Workspace Arena and issues a pinned `ArenaLease` once across `conn_memory_backend`; `@P_kernel_backend` binds a `PlanHandle` whose `PlanExecutor` runs all scheduled kernels directly on that single leased memory region with **zero per-op DTO crossings and zero per-op allocations** across thousands of DMRG/TDVP/iTEBD sweeps.
- **Coupled Storage + Vendor Math -> Two Orthogonal Extensibility Axes**: Physical memory representations (`@P_memory_layout`: Dense, Diagonal, Block-Segmented, Block-Packed, External NumPy Borrow, future CSR/COO, future Multi-GPU Sharded) are cleanly separated from pluggable vendor compute substrates (`@P_kernel_backend`: Native CPU, OpenBLAS/MKL, HPTT, ARPACK, CUDA Native, cuBLAS/cuSOLVER/cuRAND/CUB, cuTENSOR, cuQuantum, future Multi-GPU/ROCm).

---

## 2. Baseline Codebase Audit (`cytnx_baseline_snapshot`)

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
3. **29 Monolithic Files Violating `rg-02 B.5` (`L_max = 800` LOC)**: Full file-by-file fracture matrix is specified in Section 14.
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

- **Precedence (`rg-01 H.0`)**: `rg-01 > rg-02 > rg-03 > AUTHORIZED contracts > Tier 3 Space Laws > bootstrap manifest`. No lower tier may waive `rg-01 A.2` or `rg-02 B.2`.
- **Space Admission (`rg-02 B.8`)**: Every registered space possesses a distinct state owner, execution substrate, or external contract boundary. Zero empty placeholder spaces exist (`P_Distribution` is excluded until concrete distributed code is added; `@P_test` is not registered as an empty runtime space under `rg-01 A.9`).
- **Space Naming (`rg-02 B.8`)**: All 8 space IDs take `@P_<space_id>` in ASCII `snake_case` with zero technology names: `@P_ssot`, `@P_packaging`, `@P_presentation`, `@P_modeling`, `@P_planner`, `@P_memory_layout`, `@P_kernel_backend`, `@P_persistence`.
- **Vertex vs Edge Split (`rg-01 A.2, A.3`, `rg-02 B.1`)**: Orthogonal spaces are vertices in `#[space_registry]`; inter-space connectors are strictly pairwise 1-to-1 edges in `#[connector_registry]`. Connectors never carry `PORT`/`ADAPTER` roles, never act as multi-space buses, and never absorb pluggable memory-format or backend-dispatch logic.
- **Intra-Space Virtual Bond & DTO Barrier (`rg-01 A.1, A.4`)**: Within each space, cross-site dependencies from `{DOMAIN_CORE, PORT}` target ONLY `{PURE_INTERFACE, TYPE_ALIAS}`; `PORT` signatures accept ONLY `{PURE_DTO, PRIMITIVE, OPAQUE_HANDLE}`; only `COMPOSITION_ROOT` imports concrete `ADAPTER`s.
- **Uniform Layout & Naming (`rg-02 B.2, B.3`)**: Every leaf space root directly contains ONLY lowercase `impl/` and `proto/` (banned segments `include`, `headers`, `Impl`, `Proto`, `AST`, `Prg`, `Protocol`, `Implementation` never appear under any space). Every site stem strictly matches 3-segment CKA (`^[a-z0-9]+_[a-z0-9]+_[a-z0-9]+$`) with zero banned camouflage nouns (`manager`, `helper`, `handler`, `adapter`, `port`, `core`, `root`, `broker`, `service`, `util`).
- **`@P_ssot` Zero-AST-Import Realization (`rg-01 A.2, H.0`)**: Domain spaces NEVER directly `#include ../ssot/impl/...`. Instead, `@P_packaging` (`schema_codegen_run`) projects pure-POD DTO headers from `@P_ssot` into each connector boundary at build time, preserving single-source schema authority with zero cross-space AST imports.

### 3.2 Level-1 Global Topology (8 Spaces + 12 Pairwise Connectors)

```mermaid
flowchart TB
  subgraph buildPlane ["Build, Install and Packaging Plane (Compile / Package Time)"]
    pkg["@P_packaging: Modular Targets, Vendor Probe, SDK Export, Pip Wheel"]
  end

  ssot["@P_ssot: Pure DTO, IR, LayoutSpec, ArenaLease, PlanHandle, BuildManifest"]

  subgraph runtimePlanes ["Runtime Planes (Control Plane vs Data Plane)"]
    pres["@P_presentation: C++ Facade, Script Bindings, Diagram, NumPy"]
    model["@P_modeling: Network, UniTensor, Tensor, Bond, Symmetry, Krylov"]
    plan["@P_planner: Lowering, Order, Layout x Backend Strategy, Arena Plan"]
    mem["@P_memory_layout: Dense/Diag/Block-Sparse/Packed Arenas & Device Mem"]
    kern["@P_kernel_backend: Bound PlanExecutor & 8 Library-Family Adapters"]
    pers["@P_persistence: .cytnx, .cytn, .cyst, .cybd, .cysym, .net Codecs"]
  end

  cPkgS{{"conn_packaging_ssot"}}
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

  pkg ---|"Build-time DTO projection & manifest"| cPkgS --- ssot
  pkg ---|"Vendor deps & build flags only"| cPkgK --- kern
  pkg ---|"Stage C++ SDK headers, pip wheel, stubs"| cPkgPr --- pres

  pres ---|"API calls & PyLinOp callback handle"| cPM --- model
  pres ---|"Public Storage, Device, NumPy zero-copy"| cPMem --- mem

  model ---|"Cold: NetworkIRSpec -> PlanHandle"| cMPl --- plan
  plan ---|"Cold: LayoutCap <-> MemoryArenaPlan"| cPlMem --- mem
  plan ---|"Cold: KernelCap <-> KernelSchedule"| cPlK --- kern
  mem ---|"Cold once: ArenaLease -> bind PlanHandle"| cMemK --- kern

  model ---|"Hot zero-DTO: execute(PlanHandle, bound buffers)"| cMK --- kern

  model ---|"Metadata serialization"| cMPe --- pers
  mem ---|"Direct raw buffer streaming"| cMemPe --- pers
```

### 3.3 Physical Top-Level Repository Directory Layout

```text
cytnx_treatment_rg/
|-- cytnx_treatment_rg.prg                # Root SPACE_PRG (GLOBAL_PRG, state=DRAFT -> TIER_0_HUMAN)
|-- CMakeLists.txt                        # Thin root shim -> packaging/impl/build_graph_compose/
|-- CMakePresets.json                     # Thin preset entry -> includes packaging presets
|-- pyproject.toml                        # PEP 517 entry -> delegates to packaging wheel flow
|-- pixi.toml                             # Dev environment entry -> delegates to packaging recipes
|-- .cursor/
|   |-- rules/                            # rg-01, rg-02, rg-03 (always loaded)
|   `-- skills/                           # Per-space Tier 3 Space Laws (Slots 0-6, on-demand)
|       |-- law_ssot/SKILL.md
|       |-- law_packaging/SKILL.md
|       |-- law_presentation/SKILL.md
|       |-- law_modeling/SKILL.md
|       |-- law_planner/SKILL.md
|       |-- law_memory_layout/SKILL.md
|       |-- law_kernel_backend/SKILL.md
|       |-- law_persistence/SKILL.md
|       `-- law_connector/SKILL.md
|-- docs/
|   |-- rfc/                              # aise_rfc_1.6.md, aise_rfc_1.7.md
|   `-- refactoring/
|       `-- refactoring_plan_1.0.md       # This specification
|-- ssot/{impl,proto}/                    # @P_ssot (10 sites)
|-- packaging/{impl,proto}/               # @P_packaging (11 sites)
|-- presentation/{impl,proto}/            # @P_presentation (14 sites)
|-- modeling/{impl,proto}/                # @P_modeling (27 sites)
|-- planner/{impl,proto}/                 # @P_planner (8 sites)
|-- memory_layout/{impl,proto}/           # @P_memory_layout (14 sites)
|-- kernel_backend/{impl,proto}/          # @P_kernel_backend (14 sites)
|-- persistence/{impl,proto}/             # @P_persistence (9 sites)
`-- connectors/                           # 12 pairwise 1-to-1 connectors ({impl,proto}/ each)
    |-- conn_packaging_ssot/
    |-- conn_packaging_backend/
    |-- conn_packaging_presentation/
    |-- conn_presentation_modeling/
    |-- conn_presentation_memory/
    |-- conn_modeling_planner/
    |-- conn_planner_memory/
    |-- conn_planner_backend/
    |-- conn_memory_backend/
    |-- conn_modeling_backend/
    |-- conn_modeling_persistence/
    `-- conn_memory_persistence/
```

---

## 4. Plane Chapter 1: `@P_ssot` (Shared Schema and Handle Dictionary)

### 4.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (`rg-02 B.8`)**: `REQUIRED_SPACE` (multiple runtime and build spaces share DTO/IR/handle definitions).
- **In-Scope**: Pure, method-free POD structs, enums, tagged value structs, IR descriptors, capability profiles, wire-format header constants, build manifest schemas, and method-free `OPAQUE_HANDLE` types (`rg-01 A.4`).
- **Strictly Forbidden**: Any executable domain logic, member methods with behavior (`Scalar` arithmetic belongs in `@P_modeling`; `Type.type_promote` belongs in `@P_modeling`), any vendor headers (`<mkl.h>`, `<cuda*.h>`, `<cutensor*.h>`), any heap-owning smart pointers (`boost::intrusive_ptr`, `std::shared_ptr`), and any direct runtime calls from other spaces.

### 4.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph ssotSpace ["@P_ssot (Pure Acyclic Schema Graph)"]
    sDtype["schema_dtype_define [DATA_SCHEMA]"]
    sDev["schema_device_define [DATA_SCHEMA]"]
    sErr["schema_error_define [DATA_SCHEMA]"]
    sHnd["schema_handle_define [DATA_SCHEMA]"]
    sSca["schema_scalar_define [DATA_SCHEMA]"]
    sLay["schema_layout_define [DATA_SCHEMA]"]
    sTen["schema_tensor_define [DATA_SCHEMA]"]
    sNet["schema_network_define [DATA_SCHEMA]"]
    sFile["schema_file_define [DATA_SCHEMA]"]
    sBld["schema_build_define [DATA_SCHEMA]"]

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

### 4.3 Physical Directory Tree (`./ssot/`)

```text
ssot/
|-- proto/
|   |-- schema_dtype_define/schema_dtype_define.{prg,rg,trg}
|   |-- schema_device_define/schema_device_define.{prg,rg,trg}
|   |-- schema_error_define/schema_error_define.{prg,rg,trg}
|   |-- schema_handle_define/schema_handle_define.{prg,rg,trg}
|   |-- schema_scalar_define/schema_scalar_define.{prg,rg,trg}
|   |-- schema_layout_define/schema_layout_define.{prg,rg,trg}
|   |-- schema_tensor_define/schema_tensor_define.{prg,rg,trg}
|   |-- schema_network_define/schema_network_define.{prg,rg,trg}
|   |-- schema_file_define/schema_file_define.{prg,rg,trg}
|   `-- schema_build_define/schema_build_define.{prg,rg,trg}
`-- impl/
    |-- schema_dtype_define/DTypeSchema.hpp
    |-- schema_device_define/DeviceSchema.hpp
    |-- schema_error_define/ErrorSchema.hpp
    |-- schema_handle_define/OpaqueHandleSchema.hpp
    |-- schema_scalar_define/ScalarSchema.hpp
    |-- schema_layout_define/LayoutArenaSchema.hpp
    |-- schema_tensor_define/TensorMetaSchema.hpp
    |-- schema_network_define/NetworkPlanSchema.hpp
    |-- schema_file_define/WireFormatSchema.hpp
    `-- schema_build_define/BuildManifestSchema.hpp
```

### 4.4 Site-by-Site Specification and Baseline Mapping

- `schema_dtype_define` (`DATA_SCHEMA`): Absorbs dtype enum constants and `typeSize` table from `include/Type.hpp` (561 LOC; strips `<mkl.h>` and `<cuda/std/complex>`). Preserves exact reverse precision ordering (`ComplexDouble=1 < ComplexFloat=2 < Double=3 < Float=4 < Int64=5 < Uint64=6 < Int32=7 < Uint32=8 < Int16=9 < Uint16=10 < Bool=11`). Allowed imports: none.
- `schema_device_define` (`DATA_SCHEMA`): Absorbs `cpu = -1`, `cuda >= 0`, `MemoryDomain` (`Host`, `DeviceGpu`, future `MultiDevice`), and `DeviceTopologySnapshot` from `include/Device.hpp`. Allowed imports: none.
- `schema_error_define` (`DATA_SCHEMA`): Absorbs canonical `ErrorCode` values and `ErrorRecord` from `include/cytnx_error.hpp` (strips all 6 CUDA/cuTENSOR headers and vendor error-string switches). Allowed imports: none.
- `schema_handle_define` (`DATA_SCHEMA`): Defines method-free `OPAQUE_HANDLE` structs: `BufferHandle` (owned by `@P_memory_layout`), `ArenaLease` (issued by `@P_memory_layout`), `PlanHandle` (owned by `@P_kernel_backend`), `ExecutionSessionHandle` (owned by `@P_kernel_backend`), `SolverCallbackHandle` (registered by `@P_presentation`). Allowed imports: none.
- `schema_scalar_define` (`DATA_SCHEMA`): Value-only tagged union of primitive scalar values from `include/backend/Scalar.hpp` (methods moved to `@P_modeling`). Allowed imports: `schema_dtype_define`.
- `schema_layout_define` (`DATA_SCHEMA`): Defines `LayoutFormatId` (`DenseContiguous`, `StridedView`, `DiagonalCompact`, `BlockSegmented`, `BlockPacked`, `ExternalBorrow`, extensible for `SparseCompressed` and `MultiDeviceSharded`), `LayoutSpec` (`shape`, `strides`, `mapper`, `invmapper`, `is_contiguous`), `SliceSpec` (`Accessor` ranges), and `MemoryArenaPlan` (arena size, slot offsets, alignment, liveness reuse slots, dynamic post-truncation flags). Allowed imports: `schema_dtype_define`, `schema_device_define`, `schema_handle_define`.
- `schema_tensor_define` (`DATA_SCHEMA`): Defines `SymmetrySpec` (`U1`, `Zn`, `FermionParity`, `FermionNumber`), `BondSpec` (`KET`/`BRA`/`REGULAR`, qnums, degeneracies), `TensorMeta` (`labels`, `rowrank`, `is_diag`, `is_braket_form`, block sector table, fermion parity flags). Absorbs data-only descriptors from `Symmetry.hpp`, `Bond.hpp`, `UniTensor.hpp`, and `PseudoUniTensor`. Allowed imports: `schema_dtype_define`, `schema_layout_define`.
- `schema_network_define` (`DATA_SCHEMA`): Defines `NetworkIRSpec`, `OpRequestSpec`, `KernelScheduleSpec`, `KrylovConfigSpec`, `LayoutCapabilityProfile`, and `KernelCapabilityProfile`. Allowed imports: `schema_tensor_define`, `schema_layout_define`, `schema_handle_define`, `schema_error_define`.
- `schema_file_define` (`DATA_SCHEMA`): Defines wire header structs, magic numbers (`555` legacy, `556` versioned v1), version constants, and deprecated `SparseUniTensor` marker from `src/UniTensor.cpp`, `src/Tensor.cpp`, `src/backend/Storage.cpp`. Allowed imports: `schema_dtype_define`.
- `schema_build_define` (`DATA_SCHEMA`): Defines `BuildManifest` (version major/minor/patch/tag, backend capability bitmask, ABI metadata -- replacing `linkflags.tmp`, `cxxflags.tmp`, `vinfo.tmp`). Allowed imports: `schema_device_define`.

### 4.5 Boundary Connectors and Tier 3 Space Law Preview (`law_ssot`)
- **Connectors**: `conn_packaging_ssot` (build-time DTO projection into all connector headers + `BuildManifest` generation).
- **Tier 3 Law (Slots 0-6)**: Slot 0 selects `DATA_SCHEMA`-only `.prg` profile and bans function bodies/methods in `.rg`; Slot 1 authorizes PascalCase `*Schema.hpp` leaves; Slot 2 maps `PURE_DTO` to trivially-copyable/aggregate C++20 structs with zero virtual functions; Slot 3 allows only C++20 standard fixed-width headers (`<cstdint>`, `<cstddef>`, `<array>`, `<vector>`, `<string_view>`); Slot 4 enforces exact dtype enum numerical stability and ABI-safe handle layout; Slot 5 projects `static_assert` ABI/enum layout tests.

---

## 5. Plane Chapter 2: `@P_packaging` (Build, Install, and Distribution Plane)

### 5.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (`rg-02 B.8`)**: Distinct execution substrate (configure/compile/link/install/package time) and distinct external contract boundaries (PyPI pip wheels, C++ `find_package(Cytnx)` SDK, Conda/Pixi packages).
- **In-Scope**: Modular per-space build targets physically enforcing `rg-01 A.2`, build preset matrices, single-source version management, build-time codegen (`@P_ssot` DTO projection + `boostraps`), external vendor library discovery, C++ SDK export (`CytnxConfig.cmake`), Python pip wheel assembly (`scikit-build-core` + `cibuildwheel`), `.pyi` stub generation, Conda/Pixi environment definitions.
- **Strictly Forbidden**: Any runtime tensor computation, any `PUBLIC` propagation of `UNI_GPU`/`UNI_MKL`/`<cuda*.h>` to non-backend targets, and any un-governed `.tmp` metadata files dumped into `cytnx/`.

### 5.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph pkgSpace ["@P_packaging (Build and Distribution Plane)"]
    bComp["build_graph_compose [COMPOSITION_ROOT]"]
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

### 5.3 Physical Directory Tree (`./packaging/`)

```text
packaging/
|-- proto/<site_cka>/<site_cka>.{prg,rg,trg}   # 11 mirrored site trinities
`-- impl/
    |-- build_graph_compose/BuildGraph.cmake
    |-- build_preset_define/PresetsCatalog.json
    |-- version_manifest_sync/{VersionAuthority.cmake,BumpVersion.py,CheckConsistency.py}
    |-- schema_codegen_run/{ProjectSsotDto.py,GenKronOuter.py}
    |-- vendor_probe_contract/VendorProbeInterface.cmake
    |-- vendor_blas_resolve/{ResolveBlasArpack.cmake,MklConfig.cmake}
    |-- vendor_accel_resolve/{ResolveHpttCuda.cmake,FindCutensor.cmake,FindCuquantum.cmake}
    |-- sdk_install_export/{ExportSdk.cmake,CytnxConfig.cmake.in}
    |-- wheel_package_assemble/{WheelHooks.py,CibwLinux.sh,CibwCuda.sh,CibwMacos.sh,CudaRelease.py,SmokeTest.py}
    |-- stub_type_generate/GenerateStubs.py
    `-- env_recipe_define/{CondaMeta.yaml,CondaBuild.sh,CondaBld.bat,PixiTasks.toml}
```

### 5.4 Site-by-Site Specification and Baseline Mapping

- `build_graph_compose` (`COMPOSITION_ROOT`): Replaces monolithic `CMakeLists.txt` (727 LOC). Creates isolated targets `cytnx_ssot`, `cytnx_modeling`, `cytnx_planner`, `cytnx_memory_layout`, `cytnx_kernel_backend`, `cytnx_persistence`, `cytnx_presentation`, plus connector interface targets. Explicitly withholds cross-space include paths so illegal `#include` fails at compile time.
- `build_preset_define` (`DOMAIN_CORE`): Absorbs `CMakePresets.json` (`openblas-cpu`, `mkl-cpu`, `openblas-cuda`, `mkl-cuda`, `openblas-apple`, debug/ASan, coverage, benchmark presets).
- `version_manifest_sync` (`DOMAIN_CORE`): Absorbs `version.cmake`, `tools/bump_version.py`, `tools/check_release_consistency.py`. Emits `BuildManifest` into `@P_ssot` (eliminating `linkflags.tmp`/`cxxflags.tmp`/`vinfo.tmp`).
- `schema_codegen_run` (`DOMAIN_CORE`): Generates connector-local pure-POD DTO headers from `@P_ssot` at configure/build time, and absorbs `src/backend/boostraps/gen_{Kron,Outer,cuKron,cuOuter}_internal.py` + `cy_type.py`.
- `vendor_probe_contract` (`PORT`): Uniform contract returning private link/compile properties exclusively for `cytnx_kernel_backend`.
- `vendor_blas_resolve` (`ADAPTER`): Absorbs `CytnxBKNDCMakeLists.cmake` (472 LOC) BLAS/LAPACKE/MKL/ARPACK logic, `cmake/Modules/MKLConfig*.cmake`, and the `ldd`/`otool -L` ARPACK OpenBLAS threading-variant dedup check.
- `vendor_accel_resolve` (`ADAPTER`): Absorbs HPTT ISA options (`HPTT_ENABLE_ARM/AVX/IBM`), CUDA toolkit fat-binary arch defaults (SM 70/75..90-virtual), `cmake/Modules/FindCUTENSOR.cmake`, and `FindCUQUANTUM.cmake`.
- `sdk_install_export` (`ADAPTER`): Absorbs `CMakeLists.txt` install/export section and `cmake/CytnxConfig.cmake.in`. Stages public C++ headers from `@P_presentation` into install-tree `include/` (obeying `rg-02 B.2` inside the repo) and retires `CytnxDetectCCCL.cmake` once CUDA headers no longer leak into public headers.
- `wheel_package_assemble` (`ADAPTER`): Absorbs `pyproject.toml` wheel/`cibuildwheel` tables and `tools/{cibuildwheel_before_all*.sh,cibuildwheel_before_build.py,prepare_cuda_layout.sh,prepare_cuda_release.py,prepare_nightly_release.py,prepare_windows_import_libraries.py,prune_nightly_wheels.py,artifact_smoke_test.py,strip_coverage_launcher.sh,validate_ccache_stats.py}`. Enforces `libraries`-only wheel component install.
- `stub_type_generate` (`ADAPTER`): Absorbs `tools/generate_stubs.py` (pinned `pybind11 == 3.0.4`, `pybind11-stubgen == 2.5.5`, `mypy` check).
- `env_recipe_define` (`ADAPTER`): Absorbs `conda_build/{meta.yaml,build.sh,bld.bat,conda_build_config.yaml}` and `pixi.toml` dependency/task definitions (`tools/activate_windows.bat`, `tools/run_pytest.py`).

### 5.5 Boundary Connectors and Tier 3 Space Law Preview (`law_packaging`)
- **Connectors**: `conn_packaging_ssot` (DTO projection + `BuildManifest`), `conn_packaging_backend` (private vendor targets + build flags), `conn_packaging_presentation` (C++ SDK header staging + pip wheel / `.pyi` stubs).
- **Tier 3 Law (Slots 0-6)**: Enforces per-space CMake target isolation (`PRIVATE` vendor defs only on `cytnx_kernel_backend`), reproducible version pinning, root-shim thinness (<60 LOC each), and `downstream_find_package` + `artifact_smoke_test` projection in Slot 5.

---

## 6. Plane Chapter 3: `@P_presentation` (Public API Facades and Script Bindings)

### 6.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (`rg-02 B.8`)**: Distinct external contract boundaries (C++ public API headers and Python `cytnx` package + `.pyi` stubs) and distinct execution substrate (CPython GIL, pybind11, NumPy buffer ABI, Graphviz).
- **In-Scope**: Thin C++ backward-compatibility facade classes/functions, `<800`-LOC split pybind11 binding modules, `PyLinOp` callback trampoline, NumPy zero-copy buffer pinning, Python `*_conti.py` glue, startup BLAS ABI check, text/Graphviz diagram rendering.
- **Strictly Forbidden**: Any tensor math algorithms, any symmetry/contraction logic, any direct CUDA/MKL/LAPACK headers, any direct access to `@P_planner` or `@P_kernel_backend`, and any dead `"torch"` backend branches.

### 6.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph presSpace ["@P_presentation (Public Facades and Script Bindings)"]
    pComp["facade_entry_compose [COMPOSITION_ROOT]"]
    fArr["facade_array_expose [UI_SHELL]"]
    fTen["facade_tensor_expose [UI_SHELL]"]
    fNet["facade_network_expose [UI_SHELL]"]
    bSto["binding_storage_export [UI_SHELL]"]
    bArr["binding_array_export [UI_SHELL]"]
    bUT["binding_unitensor_export [UI_SHELL]"]
    bLin["binding_linalg_export [UI_SHELL]"]
    bNet["binding_network_export [UI_SHELL]"]
    npEx["numpy_buffer_exchange [ADAPTER]"]
    pyGl["script_glue_extend [UI_SHELL]"]
    diag["diagram_graph_render [UI_SHELL]"]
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

*(Note: Under Decision 3 in Section 16, `@P_presentation` may optionally be promoted to a recursive container `SPACE_PRG` holding child spaces `@P_native_facade` and `@P_script_binding` so `BUILD_PYTHON=OFF` drops the entire script subspace.)*

### 6.3 Physical Directory Tree (`./presentation/`)

```text
presentation/
|-- proto/<site_cka>/<site_cka>.{prg,rg,trg}   # 14 mirrored site trinities (+ _topo_* micro-contracts)
`-- impl/
    |-- facade_entry_compose/{CytnxFacade.hpp,PyModuleInit.cpp}
    |-- facade_array_expose/{TensorFacade.hpp,StorageFacade.hpp,ArrayOpsFacade.hpp}
    |-- facade_tensor_expose/{UniTensorFacade.hpp,BondSymFacade.hpp,LinalgFacade.hpp}
    |-- facade_network_expose/{NetworkFacade.hpp,LinOpFacade.hpp}
    |-- binding_storage_export/{StoragePy.cpp,PyIntDispatch.hpp,ComplexArg.hpp}
    |-- binding_array_export/
    |   |-- TensorPyHub.cpp                    # Control-flow-free hub (<800 LOC)
    |   `-- _topo_tensor_py/{TensorInitPy.cpp,TensorOpsPy.cpp,TensorSlicePy.cpp,AlgoRandomGenPy.cpp}
    |-- binding_unitensor_export/
    |   |-- UniTensorPyHub.cpp                 # Control-flow-free hub (<800 LOC)
    |   `-- _topo_unitensor_py/{UniTensorInitPy.cpp,UniTensorOpsPy.cpp,UniTensorBlockPy.cpp,BondSymPhysPy.cpp}
    |-- binding_linalg_export/
    |   |-- LinalgPyHub.cpp
    |   `-- _topo_linalg_py/{LinalgElemProdPy.cpp,LinalgDecompKrylovPy.cpp}
    |-- binding_network_export/{NetworkPy.cpp,NconPy.cpp,LinOpPy.cpp}
    |-- numpy_buffer_exchange/NumpyExchange.cpp
    |-- script_glue_extend/{__init__.py,StorageConti.py,TensorConti.py,UniTensorConti.py,NetworkConti.py,LinalgConti.py,BondSymConti.py,Utils.py}
    |-- diagram_graph_render/{DiagramRender.cpp,NetworkDiagram.py}
    |-- modeling_api_contract/ModelingApiPort.hpp
    `-- memory_api_contract/MemoryApiPort.hpp
```

### 6.4 Site-by-Site Specification and Baseline Mapping

- `facade_entry_compose` (`COMPOSITION_ROOT`): Replaces `include/cytnx.hpp` and `pybind/cytnx.cpp`.
- `facade_array_expose`, `facade_tensor_expose`, `facade_network_expose` (`UI_SHELL`): Thin C++ public API facades preserving source compatibility for C++ callers and `find_package(Cytnx)` consumers while delegating through `modeling_api_contract` and `memory_api_contract`.
- `binding_storage_export` (`UI_SHELL`): Absorbs `pybind/storage_py.cpp` (603), `pybind/pyint_dispatch.hpp` (137), `pybind/complex_arg.hpp` (61). Preserves keep-set overload ordering (`numpy_scalar` before `py::int_`/`double`/`complex128`).
- `binding_array_export` (`UI_SHELL`): Fractures `pybind/tensor_py.cpp` (1,566 LOC -> hub + 4 `_topo_tensor_py/` leaves under 500 LOC each) and absorbs `generator_py.cpp`, `algo_py.cpp`, `random_py.cpp`.
- `binding_unitensor_export` (`UI_SHELL`): Fractures `pybind/unitensor_py.cpp` (2,735 LOC -> hub + 4 `_topo_unitensor_py/` leaves under 700 LOC each) and absorbs `bond_py.cpp`, `symmetry_py.cpp`, `physics_related_py.cpp`.
- `binding_linalg_export` (`UI_SHELL`): Splits `pybind/linalg_py.cpp` (814 LOC -> hub + 2 `_topo_linalg_py/` leaves).
- `binding_network_export` (`UI_SHELL`): Absorbs `pybind/network_py.cpp`, `ncon_py.cpp`, and `linop_py.cpp` (`PyLinOp` registers a `SolverCallbackHandle` through `modeling_api_contract` so C++ Krylov invokes Python `matvec` without touching pybind11).
- `numpy_buffer_exchange` (`ADAPTER`): Implements zero-copy `Storage.numpy()`, `Tensor.numpy()`, and `from_numpy` using `py::capsule` holding a pinned `BufferHandle` token (`#941 ruling 4`).
- `script_glue_extend` (`UI_SHELL`): Absorbs `cytnx/__init__.py` (185), `*_conti.py`, `cytnx/utils.py`; retains `_validate_blas_runtime()` calling public `Dot`/`Matmul`/`Eigh`/`Gesdd`; deletes dead `"torch"` branch.
- `diagram_graph_render` (`UI_SHELL`): Absorbs `print_diagram`, `print_block`, `PrintNet`, `Network.Diagram` (graphviz optional extra), and presentation printers from `include/utils/print.hpp`.
- `modeling_api_contract` (`PORT`) and `memory_api_contract` (`PORT`): Pure DTO/Handle interfaces to `conn_presentation_modeling` and `conn_presentation_memory`.

### 6.5 Boundary Connectors and Tier 3 Space Law Preview (`law_presentation`)
- **Connectors**: `conn_packaging_presentation` (header staging + wheel), `conn_presentation_modeling`, `conn_presentation_memory`.
- **Tier 3 Law (Slots 0-6)**: Authorizes Google C++ style (no leading `_` in C++) and Google Python style (leading `_` permitted in Python); bans direct `#include` of vendor math/CUDA headers; mandates `<800` LOC fracture hubs; projects `pytests/` and `downstream_find_package/` in Slot 5.

---

## 7. Plane Chapter 4: `@P_modeling` (Physical and Mathematical Tensor Semantics)

### 7.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (`rg-02 B.8`)**: Distinct state owner of logical mathematical and physical objects (`Symmetry`, `Bond`, `UniTensor`, `Tensor` logical views, `Network` slot graphs, `LinOp`, `Krylov` iteration states).
- **In-Scope**: Strictly acyclic 4-layer domain semantics (M1 foundations -> M2 unlabeled arrays -> M3 labeled symmetric/fermionic `UniTensor` + `Physics` -> M4 `Network`, `ncon`, `LinOp`/Krylov). Preserves all physics/numerical invariants (`type_promote`, rank-0 scalar vs `{1}`, fermion swap signs, `cacheL`/`cacheR` contract semantics).
- **Strictly Forbidden**: Any raw host/GPU pointers (`void*`, `StorageImplementation`), any vendor headers (`<mkl.h>`, `<cuda*.h>`, `<cutensor*.h>`, `<cutensornet.h>`), any `UNI_*` build flags, any contraction-order cost tuning or arena byte-offset math (owned by `@P_planner`), and any file stream I/O (owned by `@P_persistence`).

### 7.2 Internal Layered Dependency DAG (Strict Acyclic M4 -> M3 -> M2 -> M1)

```mermaid
flowchart TB
  subgraph modelSpace ["@P_modeling (Acyclic 4-Layer Domain Space)"]
    mComp["modeling_graph_compose [COMPOSITION_ROOT]"]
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

### 7.3 Physical Directory Tree (`./modeling/`)

```text
modeling/
|-- proto/<site_cka>/<site_cka>.{prg,rg,trg}   # 27 mirrored site trinities (+ _topo_* micro-contracts)
`-- impl/
    |-- modeling_graph_compose/ModelingCompose.cpp
    |-- planner_submit_contract/PlannerSubmitPort.hpp
    |-- backend_launch_contract/BackendLaunchPort.hpp
    |-- codec_meta_contract/CodecMetaPort.hpp
    |-- solver_matvec_contract/SolverMatvecPort.hpp
    |-- dtype_promote_resolve/DTypePromote.cpp
    |-- scalar_value_operate/ScalarOps.cpp
    |-- index_vector_compute/{VecOps.cpp,Cartesian.cpp,StrUtils.cpp,DynamicArgResolver.cpp}
    |-- array_layout_index/{TensorView.cpp,AccessorSlice.cpp}
    |-- array_element_compute/
    |   |-- ElementwiseHub.cpp
    |   `-- _topo_elementwise/{BinaryArith.cpp,InplaceArith.cpp,UnaryMath.cpp,CompareMod.cpp}
    |-- array_matrix_multiply/{MatmulGemm.cpp,TensordotKron.cpp,Reductions.cpp}
    |-- array_factor_decompose/
    |   |-- DecompHub.cpp
    |   `-- _topo_decompose/{SvdQr.cpp,EigenInvLstsq.cpp,RsvdHosvdExp.cpp,Truncate.cpp}
    |-- array_shape_transform/{Generator.cpp,AlgoConcatSplit.cpp,Histogram.cpp}
    |-- array_random_sample/RandomSample.cpp
    |-- symmetry_rule_validate/SymmetryRules.cpp
    |-- bond_space_validate/BondRules.cpp
    |-- unitensor_identity_state/UniTensorIdentity.cpp
    |-- unitensor_dense_operate/
    |   |-- DenseUniTensorHub.cpp
    |   `-- _topo_dense_ut/{DenseInitShape.cpp,DenseAccessOps.cpp,DenseContractDiag.cpp}
    |-- unitensor_block_operate/
    |   |-- BlockUniTensorHub.cpp
    |   `-- _topo_block_ut/{BlockInitSectors.cpp,BlockPermuteCombine.cpp,BlockAccessGroup.cpp}
    |-- unitensor_fermion_operate/
    |   |-- FermionUniTensorHub.cpp
    |   `-- _topo_fermion_ut/{FermionInitSectors.cpp,FermionSwapSign.cpp,FermionPermuteCombine.cpp,FermionAccess.cpp}
    |-- unitensor_pair_contract/{PairwiseContract.cpp,FermionContract.cpp}
    |-- unitensor_block_decompose/{UtElementwise.cpp,UtDecompose.cpp,UtBlockTruncate.cpp}
    |-- physics_operator_build/PhysicsCatalog.cpp
    |-- network_slot_define/NetworkSlots.cpp
    |-- network_graph_launch/NetworkLaunch.cpp
    |-- network_ncon_compile/NconCompile.cpp
    `-- krylov_solver_iterate/{LinOpBase.cpp,LanczosFamily.cpp,ArnoldiDriver.cpp}
```

### 7.4 Site-by-Site Specification and Baseline Mapping

- **Layer M1 (3 sites)**:
  - `dtype_promote_resolve`: Absorbs `Type.type_promote` from `include/Type.hpp` and `src/Type.cpp` (`#858/#982` real/complex precision rules; strips `sizeof(MKL_INT)`).
  - `scalar_value_operate`: Absorbs `src/backend/Scalar.cpp` (513) and arithmetic methods of `include/backend/Scalar.hpp` (759).
  - `index_vector_compute`: Absorbs `include/utils/*` and `src/utils/{cartesian,dynamic_arg_resolver,str_utils,utils,vec2d_col_sort,vec_argsort,vec_concatenate,vec_erase,vec_intersect,vec_io,vec_map,vec_print,vec_range,vec_sort,vec_unique,vec_where}.cpp` stripped of `UniTensor`/`Tensor`/`Network`/`Storage` includes.
- **Layer M2 (6 sites -- unlabeled arrays only)**:
  - `array_layout_index`: Absorbs `src/Tensor.cpp` (993, minus Save/Load), `src/backend/Tensor_impl.cpp` (471), `include/Tensor.hpp` (1,841, split into logical view API), `src/Accessor.cpp`, and `is_void()`/`is_scalar()`/`rank()` predicates (`include/utils/is.hpp` array predicates).
  - `array_element_compute`: Fractures unlabeled `Add`, `Sub` (1,228), `Mul` (930), `Div` (1,261), `Mod` (1,208), `Pow`, `Pow_`, `Cpr`, `Abs`, `Abs_`, `Conj`, `Conj_`, `Exp`, `Exp_`, `Expf`, `Expf_`, `Inv`, `Inv_`, `iAdd`, `iSub`, `iMul`, `iDiv`, `Arithmetic_shape.hpp`, `iArithmetic_visit.hpp` into 4 `<800`-LOC `_topo_elementwise/` leaves.
  - `array_matrix_multiply`: Absorbs unlabeled `Matmul`, `Matmul_dg`, `Gemm`, `Gemm_Batch`, `Ger`, `Dot`, `Vectordot`, `Outer`, `Kron`, `Tensordot`, `Tensordot_dg`, `Directsum`, `Sum`, `Max`, `Min`, `Norm`, `Trace`, `Det`.
  - `array_factor_decompose`: Fractures unlabeled `Svd`, `Gesvd`, `Rsvd` (1,179), `Hosvd`, `Qr`, `Qdr`, `Eig`, `Eigh`, `InvM`, `InvM_`, `Lstsq`, `ExpH`, `ExpM`, `Tridiag`, `Diag`, `Rand_isometry`, `Svd_truncate`, `Gesvd_truncate`, `Eigh_truncate` into 4 `<800`-LOC `_topo_decompose/` leaves.
  - `array_shape_transform`: Absorbs `src/Generator.cpp`, `src/algo/{Concatenate,Hsplit,Vsplit,Hstack,Vstack,Matric,Sort}.cpp`, and `src/stat/histogram.cpp`.
  - `array_random_sample`: Absorbs `src/random/{normal,normal_,uniform,uniform_,random_tensor}.cpp`.
- **Layer M3 (9 sites -- physical/symmetric tensors)**:
  - `symmetry_rule_validate`: Absorbs `src/Symmetry.cpp` and `Symmetry.hpp` (`U1`, `Zn`, `FermionParity`, `FermionNumber`).
  - `bond_space_validate`: Absorbs `src/Bond.cpp` and `Bond.hpp` (`KET`/`BRA`/`REGULAR`, qnums, degeneracies).
  - `unitensor_identity_state`: Absorbs `src/UniTensor_base.cpp` (831 -> trimmed under 600 LOC after removing serialization/printing) and `src/UniTensor.cpp` delegation layer (minus `_Save`/`_Load`).
  - `unitensor_dense_operate`: Fractures `src/DenseUniTensor.cpp` (1,728 LOC -> hub + 3 `_topo_dense_ut/` leaves).
  - `unitensor_block_operate`: Fractures `src/BlockUniTensor.cpp` (2,127 LOC -> hub + 3 `_topo_block_ut/` leaves; removes `#ifdef UNI_MKL` block at line 1083).
  - `unitensor_fermion_operate`: Fractures `src/BlockFermionicUniTensor.cpp` (2,872 LOC -> hub + 4 `_topo_fermion_ut/` leaves; isolates fermion swap-sign invariants).
  - `unitensor_pair_contract`: Consolidates pairwise `Contract` (`cacheL`/`cacheR`) for Dense, Block, and BlockFermionic forms, emitting `OpRequestSpec` to `@P_planner`/`@P_kernel_backend`.
  - `unitensor_block_decompose`: Consolidates all 35 `UniTensor` overloads removed from `src/linalg/` plus `src/linalg/block_truncation_helpers.hpp`.
  - `physics_operator_build`: Absorbs `src/Physics.cpp` (`spin`, `pauli`, `qgates`).
- **Layer M4 (4 sites -- networks and Krylov)**:
  - `network_slot_define`: Absorbs `src/Network.cpp`, `src/Network_base.cpp`, and slot/label wiring from `src/RegularNetwork.cpp` (1,132 LOC -> split cleanly; removes `std::shared_ptr<cutensornet>` and file I/O). (`Gncon` and `FermionNetwork` gated by Decision 6.)
  - `network_graph_launch`: Cold-path emits `NetworkIRSpec` to `@P_planner`, caches returned `PlanHandle`, and hot-path launches directly via `backend_launch_contract`.
  - `network_ncon_compile`: Absorbs `src/ncon.cpp`.
  - `krylov_solver_iterate`: Absorbs `src/LinOp.cpp`, `src/linalg/{Lanczos,Lanczos_ER,Lanczos_Exp,Lanczos_Gnd,Lanczos_Gnd_Ut,Arnoldi}.cpp` (852 LOC split cleanly across `LanczosFamily.cpp` and `ArnoldiDriver.cpp`), and `Lanczos_Gnd_breakdown.hpp`.

### 7.5 Boundary Connectors and Tier 3 Space Law Preview (`law_modeling`)
- **Connectors**: `conn_presentation_modeling`, `conn_modeling_planner`, `conn_modeling_backend`, `conn_modeling_persistence`.
- **Tier 3 Law (Slots 0-6)**: Strict `.rg` banned-include predicate forbidding `<mkl.h>`, `<cuda*.h>`, `<cutensor*.h>`, `<cutensornet.h>`, `<pybind11/*>`, `<fstream>`, and `UNI_*` macros; Slot 4 locks `type_promote`, rank-0 scalar vs `{1}`, and fermion swap signs; Slot 5 projects `tests/linalg_test/`, `UniTensor`, `Network`, and `example/` parity tests.

---

## 8. Plane Chapter 5: `@P_planner` (Control-Plane Lowering, Strategy, and Arena Planning)

### 8.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (`rg-02 B.8`)**: Distinct state owner of compiled block-algebra IR, contraction trees, `Layout x Backend` cost models, global liveness and Workspace Arena offset tables, and the compiled plan signature cache.
- **In-Scope**: Turning declarative `NetworkIRSpec` or `OpRequestSpec` + hardware/layout capability snapshots into a frozen `MemoryArenaPlan` (for `@P_memory_layout`) and `KernelScheduleSpec` (for `@P_kernel_backend`), caching `PlanHandle`s across repeated sweeps, and providing a lightweight 1-op eager fast-path.
- **Strictly Forbidden**: Direct memory allocation (`malloc`/`cudaMalloc`), direct kernel invocation (GEMM/cuBLAS/cuTensorNet execution), vendor headers, or mutating user tensor data.

### 8.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph planSpace ["@P_planner (Control-Plane Compiler and Strategy Space)"]
    plComp["planner_pipeline_compose [COMPOSITION_ROOT]"]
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

### 8.3 Physical Directory Tree (`./planner/`)

```text
planner/
|-- proto/<site_cka>/<site_cka>.{prg,rg,trg}   # 8 mirrored site trinities
`-- impl/
    |-- planner_pipeline_compose/PlannerPipeline.cpp
    |-- symbol_sector_lower/SectorLowerPass.cpp
    |-- contraction_order_solve/{SearchTree.cpp,OptimalTreeSolver.cpp,ContractionTree.cpp}
    |-- layout_backend_negotiate/CapabilityNegotiator.cpp
    |-- memory_arena_plan/{LivenessAnalyzer.cpp,ArenaOffsetPlanner.cpp,PlacementPolicy.cpp}
    |-- plan_signature_cache/{PlanCache.cpp,EagerMicroPlan.cpp}
    |-- layout_plan_contract/LayoutPlanPort.hpp
    `-- backend_plan_contract/BackendPlanPort.hpp
```

### 8.4 Site-by-Site Specification and Baseline Mapping

- `planner_pipeline_compose` (`COMPOSITION_ROOT`): Entry pipeline receiving `NetworkIRSpec` / `OpRequestSpec`; checks `plan_signature_cache` first, else runs lowering -> order -> negotiation -> arena planning -> cold materialization across `layout_plan_contract` and `backend_plan_contract`.
- `symbol_sector_lower` (`DOMAIN_CORE`): Lowers symmetry sector tables, fermion swap signs, `is_diag` flags, and `type_promote` outputs into flat block-algebra IR nodes. Eliminates the 322 scattered `is_diag` checks in baseline.
- `contraction_order_solve` (`DOMAIN_CORE`): Absorbs `src/search_tree.cpp`, `include/search_tree.hpp` (`OptimalTreeSolver`, `PseudoUniTensor`), and `src/contraction_tree.cpp` (`ContractionTree`). Strictly preserves exact heuristic tie-breaking order (`AGENTS.md` physics guardrail). Also evaluates whole-network offload eligibility (all operands on one GPU + `cuQuantum` capability present).
- `layout_backend_negotiate` (`DOMAIN_CORE`): Queries `LayoutCapabilityProfile` and `KernelCapabilityProfile` to pick both the physical memory representation and the backend family per IR node:
  - Example 1 (MKL present, fp/complex block contraction): selects `BlockPacked` (or grouped pointer array) + `kernel_dense_blas::Gemm_Batch` (replaces `#ifdef UNI_MKL` in `BlockUniTensor.cpp:1083`).
  - Example 2 (OpenBLAS only, or integer/bool dtype): selects `BlockSegmented` + per-block `kernel_dense_blas::Gemm` or `kernel_host_native::Matmul`.
  - Example 3 (Single GPU + cuTENSOR): selects `DenseContiguous`/`BlockPacked` device slab + `kernel_device_contraction::cuTensordot` (avoiding explicit transpose scratchpad).
  - Example 4 (Single GPU + cuQuantum whole-network): lowers whole graph to `kernel_device_network::cutensornet` descriptor.
  - Extension hooks: future operator-fusion pass and multi-GPU sharding/collective pass live cleanly inside this site.
- `memory_arena_plan` (`DOMAIN_CORE`): Computes exact liveness intervals `[birth_step, death_step]` of every intermediate block and transpose buffer across the lowered schedule, packs non-overlapping intervals into ONE contiguous Workspace Arena (`MemoryArenaPlan` with byte offsets and alignment), enforces baseline device placement policy (explicit user device first, same-device error on mismatch, output follows input), honors `cacheL`/`cacheR` and view aliasing, and marks truncated decompositions (`Svd_truncate`, `Eigh_truncate`) with upper-bound workspace + `DYNAMIC_EXTENT_POST_TRUNCATE` output allocation policy.
- `plan_signature_cache` (`DOMAIN_CORE`): LRU/signature cache keyed by `(graph_topology, block_shapes, dtypes, devices, capability_hash)` so repeated DMRG/TDVP/iTEBD sweeps pay zero replanning cost; includes `EagerMicroPlan.cpp` for O(1) single-op lowering (`Add`, `Matmul`, `at`).
- `layout_plan_contract` (`PORT`) and `backend_plan_contract` (`PORT`): Pure DTO boundaries to `conn_planner_memory` and `conn_planner_backend`.

### 8.5 Boundary Connectors and Tier 3 Space Law Preview (`law_planner`)
- **Connectors**: `conn_modeling_planner`, `conn_planner_memory`, `conn_planner_backend`.
- **Tier 3 Law (Slots 0-6)**: Zero vendor headers or raw pointer casts; Slot 4 enforces `OptimalTreeSolver` tie-break invariance and non-overlapping live-interval proofs for Arena slot reuse; Slot 5 projects contraction-order golden tests and DMRG sweep planning benchmarks.

---

## 9. Plane Chapter 6: `@P_memory_layout` (Physical Memory Representations and Arenas)

### 9.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (`rg-02 B.8`)**: Distinct state owner -- sole owner of physical host/GPU byte allocations, pluggable memory representation layouts, Workspace Arenas, peer-to-peer device transfers, device topology registry, external borrowed NumPy buffers, and `ArenaLease` lifetimes.
- **In-Scope**: Physical allocation (`Alloc_cpu`, `cuAlloc_gpu`), exact-size `Storage` invariants (`#941`), pluggable layout adapters (Dense, Diagonal, Block-Segmented, Block-Packed, External Borrow, future CSR/COO and Multi-GPU Sharded), Workspace Arena pooling, cold-path `ArenaLease` issuance/revocation, typed element mutation/casting (`Cast`, `GetElems`, `SetElems`).
- **Strictly Forbidden**: Any linear-algebra compute kernels (GEMM, SVD, QR, Eigh, cuTENSOR, cuQuantum), any contraction ordering, any `UniTensor`/`Network` metadata, or any persistent vendor math handles (`cuLibraryHandle` belongs in `@P_kernel_backend`).

### 9.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph memSpace ["@P_memory_layout (Memory Representations and Workspace Arenas)"]
    mComp["memory_layout_compose [COMPOSITION_ROOT]"]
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

### 9.3 Physical Directory Tree (`./memory_layout/`)

```text
memory_layout/
|-- proto/<site_cka>/<site_cka>.{prg,rg,trg}   # 14 mirrored site trinities (+ _topo_* micro-contracts)
`-- impl/
    |-- memory_layout_compose/MemoryLayoutCompose.cpp
    |-- layout_format_contract/LayoutFormatPort.hpp
    |-- layout_dense_contiguous/DenseBuffer.cpp
    |-- layout_diagonal_compact/DiagonalBuffer.cpp
    |-- layout_block_segmented/SegmentedBlockBuffer.cpp
    |-- layout_block_packed/PackedBlockSlab.cpp
    |-- layout_external_borrow/ExternalBorrowBuffer.cpp
    |-- arena_workspace_pool/WorkspaceArenaPool.cpp
    |-- arena_lease_issue/ArenaLeaseIssuer.cpp
    |-- buffer_element_mutate/
    |   |-- BufferMutateHub.cpp
    |   `-- _topo_buffer_mutate/{HostCast.cpp,HostGetSetElems.cpp,DeviceCast.cu,DeviceGetSetElems.cu,StorageResizeFill.cpp}
    |-- memory_host_allocate/HostAlloc.cpp
    |-- memory_device_allocate/DeviceAlloc.cu
    |-- memory_peer_transfer/PeerTransfer.cu
    `-- device_topology_query/{DeviceRegistry.cpp,DeviceProps.cu}
```

### 9.4 Site-by-Site Specification and Baseline Mapping

- `memory_layout_compose` (`COMPOSITION_ROOT`) and `layout_format_contract` (`PORT`): Uniform internal contract allowing new memory formats (e.g., `layout_sparse_compressed`, `layout_multidevice_sharded`) to plug in without changing upstream callers.
- `layout_dense_contiguous` (`ADAPTER`): Contiguous/strided dense buffer ownership (`StorageImplementation<T>` core).
- `layout_diagonal_compact` (`ADAPTER`): Compact 1D diagonal representation (`is_diag`), isolating diagonal memory layout from dense ops.
- `layout_block_segmented` (`ADAPTER`): Independent per-sector block storage (backward-compatible with `get_block`/`put_block` and OpenBLAS per-block loops).
- `layout_block_packed` (`ADAPTER`): Packs multiple symmetry sector blocks into ONE contiguous host/device slab with an offset/pointer table -- directly accelerating MKL `Gemm_Batch` and GPU `cublasGemmStridedBatchedEx`.
- `layout_external_borrow` (`ADAPTER`): Manages zero-copy external buffer ownership and exact-size invariants for NumPy (`#941 ruling 2 & 4`; `Storage_base` borrow/capsule semantics).
- `arena_workspace_pool` (`DOMAIN_CORE`): Allocates and recycles contiguous host/GPU Workspace Arenas per `MemoryArenaPlan` plus thread-local scratch arenas for eager ops.
- `arena_lease_issue` (`DOMAIN_CORE`): Issues pinned `ArenaLease` DTOs (base addresses, byte extents, slot offsets, device IDs, generation/lease tokens) across `conn_memory_backend` during cold plan materialization, and enforces revocation before arena reclamation (lifetime declared in `arena_lease_issue.trg` per `rg-01 A.4`).
- `buffer_element_mutate` (`DOMAIN_CORE`): Fractures the 6 >800-LOC baseline element/cast monoliths -- `Cast_cpu.cpp` (1,421), `SetElems_contiguous_cpu.cpp` (1,343), `SetElems_cpu.cpp` (1,130), `cuCast_gpu.cu` (1,559), `cuSetElems_contiguous_gpu.cu` (1,712), `cuSetElems_gpu.cu` (1,534), plus `GetElems_*`, `SetZeros_*`, `SetArange_*`, `Complexmem_*`, `Storage_base.cpp`, `StorageImplementation.cpp` -- into 5 typed `<800`-LOC `_topo_buffer_mutate/` leaves using C++20 templates/variant dispatch.
- `memory_host_allocate` (`ADAPTER`): Absorbs `src/backend/utils_internal_cpu/Alloc_cpu.hpp`.
- `memory_device_allocate` (`ADAPTER`): Absorbs `src/backend/utils_internal_gpu/cuAlloc_gpu.{hpp,cu}`.
- `memory_peer_transfer` (`ADAPTER`): Absorbs host<->device and `cudaMemcpyPeer` paths from `StorageImplementation.cpp`.
- `device_topology_query` (`ADAPTER`): Absorbs `src/Device.cpp` and `src/Device_gpu.cu` (`Ngpus`, `CanAccessPeer`, `getname`, `Print_Property`).

### 9.5 Boundary Connectors and Tier 3 Space Law Preview (`law_memory_layout`)
- **Connectors**: `conn_presentation_memory`, `conn_planner_memory`, `conn_memory_backend`, `conn_memory_persistence`.
- **Tier 3 Law (Slots 0-6)**: Allows CUDA runtime memory headers (`<cuda_runtime_api.h>`) ONLY in `memory_device_allocate`, `memory_peer_transfer`, `device_topology_query`, and GPU `_topo_buffer_mutate/` leaves; bans all math library headers (`<mkl.h>`, `<cublas_v2.h>`, `<cutensor.h>`, `<cutensornet.h>`); Slot 4 locks `#941` exact-size allocation and `ArenaLease` lifetime safety.

---

## 10. Plane Chapter 7: `@P_kernel_backend` (Zero-DTO Data-Plane Executor and 8 Library Families)

### 10.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (`rg-02 B.8`)**: Distinct execution substrate -- sole owner of CUDA compute kernels, external C/Fortran/GPU vendor math libraries (OpenBLAS, MKL, HPTT, ARPACK, cuBLAS, cuSOLVER, cuRAND, CUB, cuTENSOR, cuQuantum), persistent vendor handles, `std::variant` kernel dispatch, and the compiled hot-path `PlanExecutor`.
- **In-Scope**: Binding `KernelScheduleSpec` + `ArenaLease` into an executable `PlanHandle`; executing entire contraction/algebra schedules directly on leased memory with zero per-op DTOs; 8 pluggable library-family adapters publishing `KernelCapabilityProfile` and translating vendor errors into `@P_ssot.ErrorCode`.
- **Strictly Forbidden**: Direct inclusion of `Tensor.hpp`, `UniTensor.hpp`, or `Network.hpp` (eliminates all baseline upward backend coupling!); direct user-facing allocation policy; any global `*_ii` function-pointer lookup tables (all dispatch uses C++20 `std::variant` per `AGENTS.md` `#650/#938`).

### 10.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph kernSpace ["@P_kernel_backend (Zero-DTO Data-Plane Execution Space)"]
    kComp["backend_dispatch_compose [COMPOSITION_ROOT]"]
    kPort["kernel_family_contract [PORT]"]

    subgraph execCore ["Compiled Plan Executor and Session Core"]
      pBind["plan_schedule_bind [DOMAIN_CORE]"]
      pExec["plan_schedule_execute [DOMAIN_CORE]"]
      eFast["op_fastpath_execute [DOMAIN_CORE]"]
      sHold["session_graph_retain [DOMAIN_CORE]"]
    end

    subgraph famAdapters ["8 Pluggable Library-Family Adapters"]
      fNat["kernel_host_native [ADAPTER]"]
      fBlas["kernel_dense_blas [ADAPTER]"]
      fHptt["kernel_tensor_transpose [ADAPTER]"]
      fArp["kernel_sparse_eigen [ADAPTER]"]
      fCuN["kernel_device_native [ADAPTER]"]
      fCuM["kernel_device_math [ADAPTER]"]
      fCuT["kernel_device_contraction [ADAPTER]"]
      fCuQ["kernel_device_network [ADAPTER]"]
    end

    kComp --> pBind
    kComp --> pExec
    kComp --> eFast
    kComp --> kPort
    pBind --> kPort
    pBind --> sHold
    pExec --> kPort
    pExec --> sHold
    eFast --> kPort
    fNat --> kPort
    fBlas --> kPort
    fHptt --> kPort
    fArp --> kPort
    fCuN --> kPort
    fCuM --> kPort
    fCuT --> kPort
    fCuQ --> kPort
  end
```

### 10.3 Physical Directory Tree (`./kernel_backend/`)

```text
kernel_backend/
|-- proto/<site_cka>/<site_cka>.{prg,rg,trg}   # 14 mirrored site trinities (+ _topo_* micro-contracts)
`-- impl/
    |-- backend_dispatch_compose/VariantDispatch.cpp
    |-- kernel_family_contract/KernelFamilyPort.hpp
    |-- plan_schedule_bind/PlanBinder.cpp
    |-- plan_schedule_execute/PlanExecutor.cpp
    |-- op_fastpath_execute/EagerFastPath.cpp
    |-- session_graph_retain/SessionRetainer.cpp
    |-- kernel_host_native/{HostLinalg.cpp,HostAlgoRandom.cpp,HostTranspose.cpp}
    |-- kernel_dense_blas/{LapackBridge.hpp,BlasGemmBatch.cpp,LapackDecomp.cpp}
    |-- kernel_tensor_transpose/HpttTranspose.cpp
    |-- kernel_sparse_eigen/{ArpackBridge.hpp,ArpackBlockLayout.cpp}
    |-- kernel_device_native/{CuUnaryBinary.cu,CuReduceFill.cu,CuDispatchGuards.cuh}
    |-- kernel_device_math/{CuLibraryHandle.cu,CuScopedResource.hpp,CuBlasSolver.cu,CuRandCub.cu}
    |-- kernel_device_contraction/{CuTensorHandle.cu,CuTensordot.cu,CuTnPerm.cu}
    `-- kernel_device_network/{CuQuantumDecomp.cu,CuTensorNetSession.cu}
```

### 10.4 Site-by-Site Specification and Baseline Mapping

- `backend_dispatch_compose` (`COMPOSITION_ROOT`): Replaces `linalg_internal_interface.{hpp,cpp}`, `utils_internal_interface.{hpp,cpp}` (885), and `random_internal_interface.{hpp,cpp}`. Publishes aggregated `KernelCapabilityProfile` (including per-family preferred memory layouts) to `@P_planner`.
- `kernel_family_contract` (`PORT`): Pure internal interface implemented by every backend family (and future ROCm/SYCL/Multi-GPU NCCL families). Operates on typed buffer spans derived from `ArenaLease` -- zero `Tensor`/`UniTensor` types.
- `plan_schedule_bind` (`DOMAIN_CORE`): Cold-path binder taking `KernelScheduleSpec` + `ArenaLease`, resolving concrete `std::variant` kernel entries and pre-computing slot pointer offsets + vendor handle bindings, returning opaque `PlanHandle`.
- `plan_schedule_execute` (`DOMAIN_CORE`): **Zero-DTO Hot-Path Runner**. Given `(PlanHandle, bound_input_output_BufferHandles)`, patches input/output base pointers and walks the flat instruction array over the leased Workspace Arena. Handles `DYNAMIC_EXTENT_POST_TRUNCATE` outputs (e.g., `Svd_truncate`) directly inside the target memory domain.
- `op_fastpath_execute` (`DOMAIN_CORE`): Executes 1-op eager descriptors (`Matmul`, `Add`, `Svd`) with minimal overhead over the same `std::variant` dispatch.
- `session_graph_retain` (`DOMAIN_CORE`): Holds `ExecutionSessionHandle` lifetime for stateful whole-network plans (replaces `Network_base::optimal_order_session`).
- 8 Pluggable Library-Family Adapters:
  - `kernel_host_native` (`ADAPTER`, always built): Absorbs non-LAPACK CPU kernels from `linalg_internal_cpu/` (including integer/bool `Matmul_driver`), `algo_internal_cpu/`, `random_internal_cpu/`, `blocks_mvelems_cpu`, `MvElems_blks_cpu`, and non-HPTT `Movemem_cpu` (stripped of `Tensor.hpp` includes!).
  - `kernel_dense_blas` (`ADAPTER`, `USE_MKL` or OpenBLAS): Absorbs `include/backend/lapack_wrapper.hpp` (810 LOC -> split cleanly across bridge + decomp files), `Gemm_Batch_internal.hpp` (MKL capability flag), `Gemm`/`Gesvd`/`Sdd`/`Eigh`/`Eig`/`QR`/`Det`/`InvM`/`Lstsq`/`Tridiag`, and `blas_int` width reporting (`src/Type.cpp`).
  - `kernel_tensor_transpose` (`ADAPTER`, `USE_HPTT`): Absorbs HPTT path of `Movemem_cpu.cpp` and `HPTT_NUM_THREADS`.
  - `kernel_sparse_eigen` (`ADAPTER`, always linked): Absorbs `include/backend/arpack_wrapper.hpp` and `src/linalg/arpack_block_layout.hpp`.
  - `kernel_device_native` (`ADAPTER`, `USE_CUDA`): Absorbs native GPU kernels from `linalg_internal_gpu/` and `utils_internal_gpu/` (`cuReduce`, `cuFill`, `cuUnaryDispatch`, `cuArithmeticDispatch`, `cuCpr`, `cuMaxMin`, `cuTrace`, `cudaMemcpyTruncation` -- stripped of `Tensor.hpp`!). Strictly enforces `#988` (contiguous-ize non-contiguous `cuMul`/`cuDiv`, CPU-resident length-1 scalar RHS) and `#1229` (zero device-side kernel launches or device-side `cudaMemcpy*`).
  - `kernel_device_math` (`ADAPTER`, `USE_CUDA`): Absorbs cuBLAS/cuSOLVER/cuRAND/CUB kernels (`cuGemm`, `cuMatmul`, `cuSvd`, `cuGeSvd`, `cuEigh`, `cuQr`, `cuDet`, `cuNormal`, `cuUniform`, `cuSort`) plus persistent per-device `cuLibraryHandle_gpu.{hpp,cu}` and `cuScopedResource_gpu.hpp` (`#1144/#1146`), and CUDA/cuBLAS/cuSOLVER/cuRAND error translation (removed from `cytnx_error.hpp`).
  - `kernel_device_contraction` (`ADAPTER`, `USE_CUTENSOR`): Absorbs `cuTensordot_internal`, `cuTNPerm_gpu.cu` (1,507 LOC -> split/fractured under 800 LOC), cuTENSOR path of `cuMovemem_gpu.cu`, `cuTensorHandle_gpu.{hpp,cu}`, and cuTENSOR error translation.
  - `kernel_device_network` (`ADAPTER`, `USE_CUQUANTUM`): Absorbs `cuQuantumGeSvd_internal`, `cuQuantumQr_internal`, and `src/utils/cutensornet.{hpp,cu}` (576 LOC, rewritten to consume pure `NetworkIRSpec` + `ArenaLease` device pointers instead of `UniTensor.hpp`!).

### 10.5 Boundary Connectors and Tier 3 Space Law Preview (`law_kernel_backend`)
- **Connectors**: `conn_packaging_backend`, `conn_planner_backend`, `conn_memory_backend`, `conn_modeling_backend`.
- **Tier 3 Law (Slots 0-6)**: Whitelists vendor headers strictly per matching family site (`<mkl.h>` only in `kernel_dense_blas`, `<cutensor.h>` only in `kernel_device_contraction`, `<cutensornet.h>` only in `kernel_device_network`); bans `*_ii` lookup tables and device-side kernel launches (`#1229`); Slot 4 enforces `#988`, `#1144/#1146`, and `cuda::std::complex<T>` device complex rules; Slot 5 projects CPU + GPU kernel unit tests and `benchmarks/`.

---

## 11. Plane Chapter 8: `@P_persistence` (Wire-Format Codecs and File I/O)

### 11.1 Charter, Admission Proof, and Strict Boundaries
- **Admission (`rg-02 B.8`)**: Distinct external contract boundary (backward-compatible binary/text on-disk formats `.cytnx`, `.cytn`, `.cyst`, `.cybd`, `.cysym`, `.net`) and distinct execution substrate (filesystem I/O streams).
- **In-Scope**: Consolidating all `_Save`/`_Load`/`Savefile`/`Fromfile`/`Tofile` logic scattered across 15+ baseline files, magic-number versioning (`555` legacy, `556` versioned v1), deprecated `SparseUniTensor` rejection, and direct streaming of raw tensor buffers without bouncing through `@P_modeling`.
- **Strictly Forbidden**: Any linear algebra, symmetry math, vendor math/CUDA headers, or holding long-lived tensor memory state.

### 11.2 Internal Dependency DAG

```mermaid
flowchart TB
  subgraph persSpace ["@P_persistence (Wire-Format Codecs)"]
    cComp["codec_format_compose [COMPOSITION_ROOT]"]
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

### 11.3 Physical Directory Tree (`./persistence/`)

```text
persistence/
|-- proto/<site_cka>/<site_cka>.{prg,rg,trg}   # 9 mirrored site trinities
`-- impl/
    |-- codec_format_compose/CodecCompose.cpp
    |-- format_version_dispatch/FormatVersion.cpp
    |-- meta_stream_contract/MetaStreamPort.hpp
    |-- buffer_io_contract/BufferIoPort.hpp
    |-- buffer_stream_codec/StorageCodec.cpp
    |-- array_file_codec/TensorCodec.cpp
    |-- bond_symmetry_codec/{BondCodec.cpp,SymmetryCodec.cpp}
    |-- unitensor_file_codec/UniTensorCodec.cpp
    `-- network_script_codec/NetworkFileCodec.cpp
```

### 11.4 Site-by-Site Specification and Baseline Mapping

- `codec_format_compose` (`COMPOSITION_ROOT`): Dispatches save/load requests by file format and object kind.
- `format_version_dispatch` (`DOMAIN_CORE`): Enforces magic `555`/`556`, version `1`, endianness/header checks, and deprecated `SparseUniTensor` rejection (extracted from `src/UniTensor.cpp:15-43`).
- `buffer_stream_codec` (`ADAPTER`): `.cyst` binary codec and raw byte stream transfer (`src/backend/Storage.cpp` Save/Load/Tofile/Fromfile).
- `array_file_codec` (`ADAPTER`): `.cytn` unlabeled tensor codec and `Tofile`/`Fromfile` (`src/Tensor.cpp` Save/Load).
- `bond_symmetry_codec` (`ADAPTER`): `.cybd` and `.cysym` codecs (`src/Bond.cpp`, `src/Symmetry.cpp` Save/Load).
- `unitensor_file_codec` (`ADAPTER`): `.cytnx` Dense, Block, and BlockFermionic codecs (`src/UniTensor.cpp`, `DenseUniTensor.cpp`, `BlockUniTensor.cpp`, `BlockFermionicUniTensor.cpp` `_Save`/`_Load`).
- `network_script_codec` (`ADAPTER`): `.net` text file parser/writer (`src/RegularNetwork.cpp` `Fromfile`/`Savefile`, `Network_base.cpp`, `RegularGncon.cpp` if retained).
- `meta_stream_contract` (`PORT`) and `buffer_io_contract` (`PORT`): Boundaries to `conn_modeling_persistence` and `conn_memory_persistence`.

### 11.5 Boundary Connectors and Tier 3 Space Law Preview (`law_persistence`)
- **Connectors**: `conn_modeling_persistence` (metadata), `conn_memory_persistence` (raw buffer byte streaming).
- **Tier 3 Law (Slots 0-6)**: Whitelists `<fstream>` and `<filesystem>` strictly inside `@P_persistence`; Slot 4 guarantees bit-exact round-trip compatibility with all legacy `.cytnx`/`.net` fixtures in `cytnx_baseline_snapshot/tests/test_data_base/` and `tests/testNet.net`.

---

## 12. Complete 12-Connector Contract Catalog

Every inter-space edge is registered in root `cytnx_treatment_rg.prg` under `#[connector_registry]`, strictly 1-to-1, carrying ONLY `@P_ssot`-projected POD DTOs and `OPAQUE_HANDLE`s:

1. **`conn_packaging_ssot`** (`@P_packaging` <-> `@P_ssot`, Build-Time): Reads schema descriptors from `@P_ssot`; emits projected connector DTO headers and `BuildManifest`. Forbidden: runtime execution.
2. **`conn_packaging_backend`** (`@P_packaging` <-> `@P_kernel_backend`, Build-Time): Passes resolved vendor targets (`MKL`/`OpenBLAS`/`ARPACK`/`HPTT`/`CUDA`/`cuTENSOR`/`cuQuantum`) and private compile defs strictly into `@P_kernel_backend`. Forbidden: leaking `PUBLIC` vendor defs to sibling spaces.
3. **`conn_packaging_presentation`** (`@P_packaging` <-> `@P_presentation`, Build/Package-Time): Stages C++ public headers for `find_package(Cytnx)` and packages Python extension + scripts + `.pyi` stubs into pip wheels and Conda artifacts.
4. **`conn_presentation_modeling`** (`@P_presentation` <-> `@P_modeling`, Cold + Warm API): Carries user API commands (`TensorMeta`, `NetworkIRSpec`, `OpRequestSpec`, `KrylovConfigSpec`, `BufferHandle`/`TensorHandle`), and registers `SolverCallbackHandle` for `PyLinOp::matvec`. Forbidden: raw `py::object` pointers crossing into `@P_modeling`.
5. **`conn_presentation_memory`** (`@P_presentation` <-> `@P_memory_layout`, Compatibility Boundary): Carries public `Storage` ops, `Device` topology queries, and NumPy zero-copy `BufferHandle` pin/unpin requests (`#941`). Forbidden: kernel dispatch.
6. **`conn_modeling_planner`** (`@P_modeling` <-> `@P_planner`, Control Plane -- Cold Path): Sends `NetworkIRSpec` / `OpRequestSpec` + input layout metadata; receives `PlanHandle` + output `TensorMeta` + required buffer binding table.
7. **`conn_planner_memory`** (`@P_planner` <-> `@P_memory_layout`, Control Plane -- Cold Path): Reads `LayoutCapabilityProfile` + `DeviceTopologySnapshot`; submits `MemoryArenaPlan` to reserve/materialize Workspace Arena.
8. **`conn_planner_backend`** (`@P_planner` <-> `@P_kernel_backend`, Control Plane -- Cold Path): Reads `KernelCapabilityProfile` (including preferred layouts per family); submits `KernelScheduleSpec` for binding.
9. **`conn_memory_backend`** (`@P_memory_layout` <-> `@P_kernel_backend`, Control Plane Materialization -- Cold Path Once): Transfers one pinned `ArenaLease` (base host/device pointers, slot offsets, alignment, device IDs, lease token) to bind `PlanHandle`, and revokes lease on plan teardown. Forbidden: per-op/per-GEMM hot-path round-trips!
10. **`conn_modeling_backend`** (`@P_modeling` <-> `@P_kernel_backend`, Data Plane -- Hot Path): Invokes `execute(PlanHandle, bound_BufferHandles)` or 1-op eager fast-path directly on leased memory. Zero replanning, zero multi-layer DTO marshaling.
11. **`conn_modeling_persistence`** (`@P_modeling` <-> `@P_persistence`, I/O Path): Transfers `TensorMeta`, `BondSpec`, `SymmetrySpec`, `NetworkIRSpec`, and `LayoutSpec` for metadata encoding/decoding.
12. **`conn_memory_persistence`** (`@P_memory_layout` <-> `@P_persistence`, I/O Streaming Path): Streams raw bytes directly between `BufferHandle` backing storage and disk streams without copying through `@P_modeling`.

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

Every file exceeding `rg-02 B.5` (`L_max = 800` LOC) in `cytnx_baseline_snapshot` has a deterministic decomposition target:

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
- `include/backend/lapack_wrapper.hpp` (810 LOC) -> `@P_kernel_backend/kernel_dense_blas` (split into `LapackBridge.hpp` + `LapackDecomp.cpp`).

---

## 15. HPC Extensibility Proof (4 Concrete Future Scenarios)

To demonstrate that this architecture scales cleanly beyond current baseline capabilities without cross-plane churn:

1. **Scenario 1 -- Adding Sparse Tensor Formats (CSR / COO / Block-CSR)**:
   - `@P_ssot`: Add `SparseCompressed` variant to `schema_layout_define`.
   - `@P_memory_layout`: Add one new `ADAPTER` site `layout_sparse_compressed` implementing `layout_format_contract`.
   - `@P_kernel_backend`: Add sparse BLAS/cuSPARSE ops in `kernel_dense_blas` / `kernel_device_math` reporting `supports_sparse_compressed`.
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

A 98k-LOC scientific library cannot be rewritten in a single pass without risking silent numerical regressions. After professor sign-off on this specification, implementation proceeds in **small, independently reviewable, benchmarked Strangler-Fig slices** strictly inside `cytnx_treatment_rg/` following `rg-01 A.6-A.8`:

- **Gate 0 (Constitutional Bootstrap)**: Draft `cytnx_treatment_rg.prg` (`state = DRAFT`) and all Tier 3 Space Law skills (`Slots 0-6`). Pause for `TIER_0_HUMAN` `AUTHORIZED` lock.
- **Slice 1 (`@P_packaging` + `@P_ssot`)**: Build isolated per-space CMake targets + DTO projection + `BuildManifest`. Verify zero cross-space includes at compile time.
- **Slice 2 (First Vertical HPC Slice -- CPU Unlabeled `Matmul` + Arena + `PlanHandle`)**: Stand up minimal `@P_memory_layout` (`Dense` + `WorkspaceArena` + `ArenaLease`), `@P_kernel_backend` (`PlanExecutor` + `kernel_host_native` + `kernel_dense_blas`), `@P_planner` (1-op micro-plan), and `@P_modeling` (`dtype_promote_resolve` + `array_matrix_multiply`). Verify exact numerical parity against baseline `IntegerMatmul_test`, `DtypePromotion_test`, and `Zero_extent_test`.
- **Slice 3 (Full Unlabeled Array Algebra & Eager Fast-Path)**: Complete `@P_modeling` Layers M1-M2, `@P_memory_layout` `buffer_element_mutate`, and CPU/HPTT/ARPACK adapters. Verify full baseline unlabeled `Tensor`/`linalg`/`algo`/`random`/`stat` gtest parity.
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

Before drafting `cytnx_treatment_rg.prg` and Tier 3 Space Laws, please ratify the following 6 architectural decisions:

1. **8-Space HPC Topology**: Confirm `@P_ssot`, `@P_packaging`, `@P_presentation`, `@P_modeling`, `@P_planner`, `@P_memory_layout`, `@P_kernel_backend`, and `@P_persistence`, together with the cold-path `ArenaLease` / hot-path `PlanHandle` zero-DTO execution split.
2. **Build Toolchain inside `@P_packaging`**: Confirm keeping modernized per-space CMake + `scikit-build-core` (seamless `find_package(Cytnx)` continuity) vs evaluating an alternative build frontend (e.g., Meson + `meson-python`).
3. **`@P_presentation` Granularity**: Confirm keeping `@P_presentation` as one space (14 sites) vs promoting it to a recursive `SPACE_PRG` container with child spaces `@P_native_facade` and `@P_script_binding` (`BUILD_PYTHON=OFF` drops the script subspace cleanly).
4. **`@P_ssot` Zero-AST-Import Projection**: Confirm build-time POD DTO projection from `@P_ssot` into connector boundaries via `@P_packaging/schema_codegen_run` to strictly uphold `rg-01 A.2 / H.0`.
5. **Public `Storage`, Raw Pointers, and NumPy Zero-Copy**: Confirm retaining `conn_presentation_memory` for full backward compatibility with public `Storage`, `Tensor::ptr()`/`gpu_ptr()`, and NumPy zero-copy (`#941`).
6. **Legacy and Stub Modules**: Confirm disposition (keep, deprecate, or remove) for `Gncon` (C++-only duplicate of `Network`), `FermionNetwork.cpp` (10-line empty stub), and the dead `"torch"` branch in `cytnx/__init__.py`.
