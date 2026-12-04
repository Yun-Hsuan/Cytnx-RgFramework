# Cytnx re-implementation experiment

This repository holds three groups of the same experiment, side by side. The project root is the git root; there is no outer container directory.

| Directory | Purpose |
| --- | --- |
| `cytnx_baseline_snapshot/` | The repository to be modified: Cytnx at commit `e28145ac` (tag `experiment-baseline`), frozen. Read-only reference. |
| `cytnx_control_plain/` | Control group. Starts with agent guidance files only and no code. |
| `cytnx_treatment_rg/` | Treatment group. Starts with the same guidance files plus `.cursor/rules/`, and no code. |
| `cytnx_experiment_docs/` | Plans, notes and the experiment protocol. Belongs to no group. |

Control and treatment each receive a from-scratch re-implementation of the same functionality, written while reading baseline. See `cytnx_experiment_docs/experiment_protocol.md` for the protocol and `cytnx_experiment_docs/plan_experiment_consolidated.md` for the full plan.

Each group is its own workspace: open a group directory, not the project root, when working on it. Build output goes to `<group>/build/` and is git-ignored.

Baseline submodules are registered in the root `.gitmodules` and are not initialized. Initialize only if baseline must be built:

```bash
git submodule update --init \
  cytnx_baseline_snapshot/thirdparty/hptt \
  cytnx_baseline_snapshot/cmake_modules/morse_cmake
```

Inside a group, run pre-commit with `--config <group>/.pre-commit-config.yaml`. The baseline `.github/workflows` are inactive in the subdirectory by design.
