# Deterministic State-Space Regularization: Cytnx Tensor-Network Instantiation & Evaluation Artifacts

<!--[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.XXXXXXX.svg)](https://doi.org/10.5281/zenodo.XXXXXXX)-->

This repository archives the refactored C++ implementation, architectural specifications, and reproducible evaluation artifacts for the Cytnx tensor-network case study in:

> **Deterministic State-Space Regularization for Autonomous Coding: Action-Space Limits, Architectural Control, and a Feasibility Instantiation**  
> Yun-Hsuan Chou (2026)

*(For the companion full-stack Python/FastAPI case study, see [`Yun-Hsuan/Fullstack-Fastapi-RgFramework`](https://github.com/Yun-Hsuan/Fullstack-Fastapi-RgFramework).)*

---

## 1. Case Study Role, Upstream Baseline & Scope

This instantiation complements the I/O-bound FastAPI web service study by evaluating whether strict modular state-space regularization ($\mathcal{H}_i$, $\mathcal{B}_{\text{space}} \cap \mathcal{B}_{\text{time}}$) remains viable in a **compute-bound, numerically sensitive C++ scientific library**. *(Note: Selecting a tensor-network library tests architectural generalization across numerical workloads; it does not claim a mathematical isomorphism with the tensor-network factorization analogy used in the paper.)*

The upstream baseline is [`Cytnx-dev/Cytnx`](https://github.com/Cytnx-dev/Cytnx) at commit `e28145ac` (tag `experiment-baseline`), preserved read-only under `cytnx_baseline_snapshot/`.

To keep claims strictly aligned with empirical evidence, we separate **implementation scope** from **evaluation scope**:

* **Implementation Scope (`cytnx_treatment_rg/`):** A from-scratch architectural reimplementation structured under a `Space > Plane > Site` topology with explicit contract definitions (`proto/root_space_bind.prg`) and isolated build/test boundaries. This feasibility instantiation targets the dense tensor and iTEBD execution slice rather than full upstream API parity.
* **Dynamic Evaluation Scope (Dense 1D TFIM iTEBD):** Native C++ drivers on both baseline and treatment execute the same 9-step contraction order for imaginary-time evolution of the 1D transverse-field Ising model ($J = H_x = 1$, $dt = 0.1$, normal initialization with $\mu = 0, \sigma = 0.2, \text{seed}=0$, stopping at $|\Delta E| < 10^{-10}$ or $10^4$ steps) across bond dimensions $\chi \in \{20, 40, 120, 360\}$. Each $(\text{subject}, \chi)$ cell runs as an isolated OS process (`-O3` driver against Release libraries and each environment's Pixi OpenBLAS, `OMP_NUM_THREADS=22`, $n = 1$) after system-load calibration (`load1 < 0.50`).

---

## 2. Headline Empirical Findings

Full environment logs, calibration records, and measurements are archived in [`cytnx_experiment_tools/itebd_dense_clock/out/compare.md`](cytnx_experiment_tools/itebd_dense_clock/out/compare.md) (run start `2026-12-18T01:55:44Z`).

| $\chi$ | Baseline / Treatment Energy | $\lvert\Delta E\rvert$ | Iter (Base / Treat) | Peak VmHWM (KiB, Base / Treat) | Mem Ratio | Descriptive `s/iter` (Base / Treat) | Strict Micro-Bench (`fair`) |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| 20 | `-2.07854515` / `-2.07854514` | `1.000e-08` | 172 / 79 | 16,844 / 14,324 | `0.850x` | `0.040` / `0.018` | `no` |
| 40 | `-2.07854514` / `-2.07854514` | `0.000e+00` | 78 / 84 | 17,132 / 15,012 | `0.876x` | `0.090` / `0.054` | `no` |
| 120 | `-2.07854514` / `-2.07854514` | `0.000e+00` | 79 / 84 | 21,892 / 21,004 | `0.959x` | `0.448` / `0.397` | `no` |
| 360 | `-2.07854514` / `-2.07854514` | `0.000e+00` | 84 / 61 | 77,756 / 82,932 | `1.067x` | `1.550` / `1.888` | `no` |

* **Numerical Reproduction:** Across all four bond dimensions, both implementations converge to consistent ground-state energies ($|\Delta E| \le 10^{-8}$), matching the published $\chi = 20$ reference constant (`-2.07854514`).
* **Order-of-Magnitude Non-Regression:** Peak memory remains within `0.85x–1.07x` of baseline across all scales, and descriptive per-step wall times stay within the same order of magnitude (`0.46x–1.22x`), confirming that strict modular fragmentation outside tight numerical kernels does not induce order-of-magnitude abstraction overhead.
* **No Speedup Claim (`fair=no`):** Because imaginary-time iTEBD convergence trajectories are inherently sensitive to random initial states, iterative SVD truncation, canonical-form drift, and multi-threaded floating-point non-associativity (see Orús & Vidal 2008; Orús 2014; Paeckel et al. 2019), iteration counts diverge across runs. All four rows are conservatively marked `fair=no`, and **no speedup or exact micro-benchmarking claim is made**.

---

## 3. Paper-to-Artifact Mapping

| Paper Section / Artifact | Description | Path in Repository |
| :--- | :--- | :--- |
| **Sec. III ($\mathcal{H}_i$ Topology & Specs)** | Root space census, architecture skeleton, and RFC specifications | `cytnx_treatment_rg/proto/root_space_bind.prg`, `cytnx_treatment_rg/docs/refactoring/architecture_skeleton_v2.md`, `cytnx_treatment_rg/docs/rfc/v2.0/aise_rfc_2.0.md` |
| **Sec. III ($\mathcal{B}_{\text{space}}$ Verification)** | Static `.rg`/`.trg` parity scanner, vendor BLAS isolation check, CMake link graph, and drift audit | `cytnx_treatment_rg/tools/pair_scan_rg_trg.sh`, `cytnx_treatment_rg/test/packaging/vendor_blas_resolve/vendor_isolation_check.sh`, `cytnx_treatment_rg/impl/packaging/build_graph_compose/CMakeLists.txt`, `cytnx_experiment_docs/record_028_treatment_rg_rule_architecture_drift.md` |
| **Sec. IV–V.B (iTEBD Schedule & Drivers)** | Locked 9-step contraction schedule and native C++ drivers | `cytnx_experiment_tools/itebd_dense_clock/OPERATOR.md`, `cytnx_experiment_tools/itebd_dense_clock/baseline/itebd_tfim_main.cpp`, `cytnx_experiment_tools/itebd_dense_clock/treatment/itebd_tfim_main.cpp` |
| **Sec. V.B (Upstream Reference Loop)** | Official Cytnx iTEBD reference script | `cytnx_baseline_snapshot/example/iTEBD/iTEBD.py` |
| **Sec. V.B (Main Comparison Archive)** | Environment specs, load calibration, and 4-$\chi$ results table | `cytnx_experiment_tools/itebd_dense_clock/out/compare.md` |
| **Sec. V.B ($\mathcal{B}_{\text{time}}$ Correctness Gate)** | End-to-end dense TFIM oracle test in treatment tree | `cytnx_treatment_rg/test/e2e/itebd_dense_tfim_test.cpp` |

---

## 4. Repository Structure & Treatment Topology

### 4.1 Top-Level Workspace Layout

```text
.
├── cytnx_baseline_snapshot/          # Frozen upstream Cytnx (commit e28145ac, read-only)
├── cytnx_treatment_rg/               # Refactored C++ library (Space > Plane > Site)
├── cytnx_experiment_tools/
│   └── itebd_dense_clock/            # Native C++ drivers, build scripts, and archived results
├── cytnx_experiment_docs/            # Numbered architectural audit records
└── cytnx_control_plain/              # Auxiliary prompt-only guidance workspace (not timed in Sec. V.B)
```

### 4.2 Isomorphic Three-Tree Layout Inside `cytnx_treatment_rg/`

`cytnx_treatment_rg/` instantiates the paper's localized-site topology ($\mathcal{H}_i$) and static spatial invariants ($\mathcal{B}_{\text{space}}$) through three structurally mirrored trees—`proto/` (declarative `.prg`/`.rg`/`.trg` contracts), `impl/` (C++ sources and CMake/Pixi definitions), and `test/` (per-site tests and end-to-end gates):

```text
cytnx_treatment_rg/
├── CMakeLists.txt, CMakePresets.json, pixi.toml, pixi.lock
├── proto/                            # Authoritative topology & site contracts (.prg / .rg / .trg)
│   ├── root_space_bind.prg           # Root space census binding all planes and connectors
│   ├── ssot/                         # 8 shared schema contracts (dtype, device, layout, tensor, ...)
│   ├── presentation/                 # Public C++ facade surface (24 facade sites + 12 _topo_* units)
│   ├── modeling/                     # Domain operators & UniTensor/Array logic (34 sites)
│   ├── planner/                      # Layout/backend negotiation & arena planning (6 sites)
│   ├── memory_layout/                # Contiguous layouts, host allocation & workspace arena (6 sites)
│   ├── kernel_backend/               # Dispatch fastpath + 4 isolated vendor sub-regions (9 sites)
│   ├── packaging/                    # CMake build graph, presets, Pixi env & BLAS resolution (6 sites)
│   └── connectors/                   # 8 explicit inter-plane protocol adapters (24 protocol sites)
│       └── conn_<src>_<dst>/         # Each bundle enforces forward / reverse / schema adapters
├── impl/                             # 1-to-1 C++ implementation mirror of proto/
│   ├── ssot/, presentation/, modeling/, planner/, memory_layout/, kernel_backend/, packaging/
│   └── connectors/                   # Compiled as separate static link boundaries (libcytnx_conn_*.a)
├── test/                             # Mirrored site tests + cross-boundary integration gates
│   ├── e2e/                          # itebd_dense_tfim_test.cpp, unitensor_integration_gates_test.cpp, arena_reuse_harness_test.cpp
│   ├── packaging/vendor_blas_resolve/vendor_isolation_check.sh
│   └── <plane>/<site>/               # Per-site test harnesses (or DUMMY.md for uninstantiated leaves)
├── tools/
│   └── pair_scan_rg_trg.sh           # Static .rg/.trg contract parity scanner
└── docs/
    ├── rfc/                          # v1.6/, v1.7/, v1.8/, v1.9/, v2.0/; checker_internal_spec.md only in v1.9 and v2.0
    └── refactoring/                  # Architecture skeleton, baseline scan & remediation records
```

### 4.3 Plane, Connector & Compiled Boundary Inventory

Rather than relying on directory naming conventions alone, `impl/packaging/build_graph_compose/CMakeLists.txt` compiles planes and cross-plane connectors into **12 distinct static library targets**, enforcing acyclic dependency boundaries at link time:

| Plane / Boundary Group | Plane Census (`.prg`) | Primary Sites (`_topo_*` sub-units) | Compiled CMake Target(s) | Responsibility |
| :--- | :--- | :---: | :--- | :--- |
| **`ssot`** | `ssot_schema_catalog.prg` | 8 | *(header-only)* | Single source of truth for dtype, device, layout, handle, error, tensor, network, and build schemas |
| **`presentation`** | `presentation_surface_admit.prg` / `facade_public_surface_region.prg` | 24 (+12) | `libcytnx_presentation.a` | Public C++ API surface (`UniTensor`, `Bond`, `Network`/`ncon`, `linalg`, `physics`, `random`, `storage`) |
| **`modeling`** | `modeling_domain_shell.prg` | 34 | `libcytnx_modeling.a` | Core dense/block/fermion tensor operations, linear algebra operators (`svd`, `gesvd`, `gemm`, `eigh`, `qr`, `exph`), and NCON/Krylov solvers |
| **`planner`** | `planner_control_path.prg` | 6 | `libcytnx_planner.a` | Execution pipeline composition, layout–backend negotiation, signature caching, and arena planning |
| **`memory_layout`** | `memory_layout_arena.prg` | 6 | `libcytnx_memory_layout.a` | Dense contiguous layout descriptors, host memory allocation, and workspace arena pooling/leasing |
| **`kernel_backend`** | `kernel_backend_dispatch.prg` (+ 4 vendor `.prg`) | 9 (+3) | `libcytnx_kernel_backend.a` | Fastpath dispatch table plus isolated vendor adapters (`vendor_dense_host` BLAS/LAPACK, `vendor_host_native`, `vendor_host_matrix`, `vendor_device_matrix`) |
| **`packaging`** | `packaging_build_graph.prg` | 6 | *(build/env definitions)* | Build graph composition, presets, Pixi lockfiles, version manifest, and vendor BLAS resolution |
| **`connectors`** (8 bundles) | `conn_<src>_<dst>.prg` ($\times 8$) | 24 ($8 \times 3$) | 7 `libcytnx_conn_*.a` + 1 header-only (`conn_memory_backend`) | Explicit inter-plane virtual bonds; every bundle exposes `protocol_adapt_forward`, `protocol_adapt_reverse`, and `protocol_schema_define` |

**Total architectural footprint:** **117 primary sites** (plus **15 internal `_topo_*` sub-units**) across 7 planes and 8 explicit inter-plane connectors. The dense iTEBD clock links `libcytnx_presentation.a`, `libcytnx_conn_presentation_modeling.a`, `libcytnx_modeling.a`, `libcytnx_conn_modeling_planner.a`, `libcytnx_planner.a`, `libcytnx_conn_planner_memory.a`, `libcytnx_conn_modeling_backend.a`, `libcytnx_kernel_backend.a`, `libcytnx_conn_presentation_memory.a`, and `libcytnx_memory_layout.a`. BLAS and LAPACK stay inside `kernel_backend/vendor_dense_host`. *(Note: local CMake build outputs under `build/` are excluded from version control and archival releases.)*

---

## 5. Quick Reproduction

> **Prerequisites:** Linux x86_64 environment, Pixi (each subject uses its own isolated Pixi environment and OpenBLAS), and pre-built Release libraries for both trees.

```bash
# 1. Inspect the archived comparison directly (read-only)
cat cytnx_experiment_tools/itebd_dense_clock/out/compare.md

# 2. Initialize required upstream submodules before rebuilding baseline
git submodule update --init \
  cytnx_baseline_snapshot/thirdparty/hptt \
  cytnx_baseline_snapshot/cmake_modules/morse_cmake

# 3. Rebuild the native C++ drivers inside each subject's Pixi environment
cytnx_experiment_tools/itebd_dense_clock/build_baseline.sh
cytnx_experiment_tools/itebd_dense_clock/build_treatment.sh
```

> **Note:** Running `run_all.sh` and `compare.py` will overwrite the archived per-$\chi$ logs and `out/compare.md`. Inspect the archived files before re-executing.

---

## 6. Provenance & Audit Notes

* **Host & Compiler Environment:** Archived logs retain verbatim host strings (`Linux 6.18.33.2-microsoft-standard-WSL2 x86_64`, `Intel Core Ultra 7 155H`, 22 logical CPUs, `gcc 14.4.0-1` on baseline vs. `gcc 14.4.0-7` on treatment, separate Pixi OpenBLAS builds).
* **Aborted Settle Record:** One treatment $\chi = 360$ pre-run calibration attempt hit a 180 s cap at `load1 = 0.76` and was aborted before starting the clock; the recorded $\chi = 360$ row reflects the subsequent clean calibration (`load1 = 0.25`). All raw records are preserved verbatim.
* **Declarative Rules vs. Deterministic Gates:** Files under `cytnx_treatment_rg/.cursor/rules/` serve as declarative design governance for coding agents and are **not** claimed as hard enforcement boundaries; deterministic verification is performed by compilation/build boundaries, static audits, and the native e2e numerical gate.

---

## 7. Licensing & Upstream Citation

* **Upstream Baseline (`cytnx_baseline_snapshot/`):** Preserves [`Cytnx-dev/Cytnx`](https://github.com/Cytnx-dev/Cytnx) (commit `e28145ac`) read-only under its original Apache-2.0 license.
* **Study Artifacts (`cytnx_treatment_rg/`, `cytnx_experiment_tools/`, `cytnx_experiment_docs/`):** All refactoring code, specifications, and evaluation harnesses added by this study are released under the **Apache-2.0 license** (see root `LICENSE`).

If you use the upstream Cytnx library, please cite:

Wu, K., Lin, C., Hsu, K., Hung, H., Schneider, M., Chung, C., Kao, Y., and Chen, P. (2025). The Cytnx library for tensor networks. *SciPost Physics Codebases*. https://doi.org/10.21468/SciPostPhysCodeb.53

```bibtex
@article{Wu2025Cytnx,
  author  = {Wu, K. and Lin, C. and Hsu, K. and Hung, H. and Schneider, M. and Chung, C. and Kao, Y. and Chen, P.},
  title   = {The Cytnx library for tensor networks},
  journal = {SciPost Physics Codebases},
  year    = {2025},
  doi     = {10.21468/SciPostPhysCodeb.53},
  url     = {[https://doi.org/10.21468/SciPostPhysCodeb.53](https://doi.org/10.21468/SciPostPhysCodeb.53)}
}
```