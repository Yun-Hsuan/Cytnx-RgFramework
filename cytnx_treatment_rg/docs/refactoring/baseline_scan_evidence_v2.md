# Baseline Source Scan Evidence (v2)

Read-only scan of `cytnx_baseline_snapshot/` for refactoring_plan_2.0.
Scan date context: RFC 1.9 dual-track upgrade. ASCII only.

## 1. Root manifests and packaging surfaces

| Path | LOC / note |
|------|------------|
| `CMakeLists.txt` | 726 |
| `CytnxBKNDCMakeLists.cmake` | 471 |
| `version.cmake` | 3 (`MAJOR=1 MINOR=1 PATCH=2`) |
| `CMakePresets.json` | 259 |
| `pyproject.toml` | 185 |
| `pixi.toml` | 418 (+ `pixi.lock` present) |
| `conda_build/` | `meta.yaml`, `build.sh`, `bld.bat`, `conda_build_config.yaml` (162 LOC yaml/sh) |
| `cmake/` | `CytnxConfig.cmake.in`, `CytnxDetectCCCL.cmake`, `Modules/` (FindCUTENSOR, FindCUQUANTUM, MKLConfig*) |
| `tools/` | 17 scripts (2291 LOC): cibuildwheel hooks, CUDA release, stubs, bump/check version, smoke test |
| `.github/workflows/` | ci-cmake_tests, ci-gpu_tests, ci-downstream-find-package, conda_build*, release_pypi*, version-consistency, docs, coverity, clang-format |

Generated pollution under `cytnx/`: `cxxflags.tmp`, `linkflags.tmp`, `vinfo.tmp` (empty placeholders in snapshot).

## 2. First-level directory inventory

### `include/` (52 files, ~20373 LOC code-ish)
Top leaves: `cytnx.hpp`, `UniTensor.hpp`, `Tensor.hpp`, `linalg.hpp`, `Bond.hpp`, `Symmetry.hpp`, `Network.hpp`, `Gncon.hpp`, `LinOp.hpp`, `Type.hpp`, `Device.hpp`, `cytnx_error.hpp`, `algo.hpp`, `random.hpp`, `stat.hpp`, `ncon.hpp`, `search_tree.hpp`, `contraction_tree.hpp`, `Generator.hpp`, `Physics.hpp`, `Accessor.hpp`, `intrusive_ptr_base.hpp`.
Subdirs: `backend/` (5), `utils/` (23).

### `src/` (~71127 LOC across 373 files)
Top leaves: UniTensor family (`BlockFermionicUniTensor`, `BlockUniTensor`, `DenseUniTensor`, `UniTensor`, `UniTensor_base`), `Tensor`, `Bond`, `Symmetry`, `Network*`, `Gncon*`, `RegularNetwork`, `FermionNetwork` (stub), `LinOp`, `Physics`, `Generator`, `Device*`, `Type`, `Accessor`, `ncon`, `search_tree`, `contraction_tree`.
Subdirs: `algo/`, `backend/`, `linalg/` (65 `.cpp`), `random/`, `stat/`, `utils/`.

### `src/backend/` first level
Storage/tensor: `Storage*.cpp`, `Tensor_impl.cpp`, `Scalar.cpp`.
Dispatch: `*_internal_interface.{hpp,cpp}` (linalg, utils, random).
Kernel trees: `utils_internal_{cpu,gpu}/`, `linalg_internal_{cpu,gpu}/`, `algo_internal_{cpu,gpu}/`, `random_internal_{cpu,gpu}/`, `boostraps/`.

| Backend subtree | Files | LOC |
|-----------------|------:|----:|
| `utils_internal_cpu` | 25 | 7099 |
| `utils_internal_gpu` | 32 | 10440 |
| `linalg_internal_cpu` | 64 | 5225 |
| `linalg_internal_gpu` | 76 | 8019 |
| `algo_internal_{cpu,gpu}` | 10 | 401 |
| `random_internal_{cpu,gpu}` | 8 | 332 |
| `boostraps` | 5 | 82 |

### `pybind/` (16 files, 7015 LOC)
`cytnx.cpp`, `unitensor_py.cpp` (2735), `tensor_py.cpp` (1566), `linalg_py.cpp` (814), `storage_py.cpp`, `network_py.cpp`, `linop_py.cpp`, `bond_py.cpp`, `symmetry_py.cpp`, `generator_py.cpp`, `algo_py.cpp`, `random_py.cpp`, `ncon_py.cpp`, `physics_related_py.cpp`, helpers.

### `cytnx/` Python package
`__init__.py`, `*_conti.py`, `utils.py`, `py.typed`, nested `cytnx/` stubs area, tmp flag files.

### Verification oracles
`tests/` 425 files (gtest, `gpu/`, `linalg_test/`, `downstream_find_package/`, `test_data_base/`).
`pytests/` 42 files. `example/` 152 (DMRG, ED, TDVP, iTEBD, ...). `benchmarks/` 26.

## 3. Pathology measurements

### Monoliths (`L_max` 800) -- 29 files >800 LOC
Top: `UniTensor.hpp` 6339, `linalg.hpp` 3529, `BlockFermionicUniTensor.cpp` 2872, `unitensor_py.cpp` 2735, `BlockUniTensor.cpp` 2127, `Tensor.hpp` 1841, `DenseUniTensor.cpp` 1728, GPU set/cast/perm kernels 1507-1712, elementwise Div/Sub/Mod, `RegularNetwork.cpp` 1132, `Storage.hpp` 1025, `utils_internal_interface.cpp` 885, `Arnoldi.cpp` 852, `lapack_wrapper.hpp` 810.

### Vendor / build-flag leakage (include+src+pybind+cytnx)
| Pattern | Files | Hits |
|---------|------:|-----:|
| `UNI_GPU` | 107 | 313 |
| `Device.cpu` | 91 | 396 |
| `is_diag` | 23 | 329 |
| `cutensornet` | 9 | 252 |
| `UNI_CUQUANTUM` | 13 | 28 |
| `UNI_CUTENSOR` | 9 | 24 |
| `UNI_MKL` | 8 | 13 |
| `<cutensor` | 11 | 17 |
| `<mkl.h>` | 5 | 5 |

`include/cytnx_error.hpp` pulls `cuda.h`, `cuda_runtime.h`, `cublas_v2.h`, `cusolverDn.h`, `curand.h`, `cutensor.h`.
`include/Type.hpp` pulls `<mkl.h>` and `<cuda/std/complex>`.

### Upward / cyclic include samples
- `include/utils/{print,bind,is}.hpp`, `vec_range.hpp` -> `Tensor`/`UniTensor`/`Network`/`Storage`
- `src/utils/{vec_erase,vec_map}.cpp`, `cutensornet.hpp` -> high-level headers
- Backend kernels (`Trace_internal`, `memcpyTruncation`, `cuQr`, `cuTensordot`, `cuTrace`, `cudaMemcpyTruncation`, `cuiArithmetic*`, `MvElems_blks_cpu`, `blocks_mvelems_cpu`) -> `Tensor.hpp`

## 4. Aggregate LOC (approx code trees scanned)
`include` ~20.4k + `src` ~71.1k + `pybind` ~7.0k + `cytnx` ~0.7k + cmake/tools/conda ~4.5k ≈ **103k** scanned lines (broader than 1.0's ~97.9k core claim depending on filter).

## 5. Implications for plane absorption (first-level map seed)

| Baseline first-level | Primary target plane(s) |
|----------------------|-------------------------|
| `include/` public API headers | `@P_presentation` (+ schema slices to `@P_ssot`, logic to `@P_modeling`) |
| `include/backend/` | `@P_memory_layout` / `@P_ssot` / `@P_kernel_backend` |
| `include/utils/` | `@P_modeling` (index/vec) + `@P_presentation` (print/diagram) |
| `src/` UniTensor/Network/Bond/... | `@P_modeling` |
| `src/linalg/` | `@P_modeling` (+ Krylov) / kernel ops stay in `@P_kernel_backend` |
| `src/backend/Storage*` | `@P_memory_layout` + `@P_persistence` |
| `src/backend/*_internal_*` | `@P_kernel_backend` (+ buffer mutate in memory) |
| `src/backend/boostraps` | `@P_packaging` codegen |
| `src/search_tree`, `contraction_tree` | `@P_planner` |
| `src/utils/cutensornet*` | `@P_kernel_backend` |
| `pybind/`, `cytnx/` | `@P_presentation` |
| Root CMake/pixi/pyproject/conda/tools/ci | `@P_packaging` + SPACE `[[root_entry_hubs]]` |
| `tests/`, `pytests/`, `example/`, `benchmarks/` | `test/` mirrors + e2e (not empty Domain planes) |
