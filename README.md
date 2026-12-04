# Cytnx re-implementation experiment

This repository holds three groups of the same experiment, side by side. The project root is the git root; there is no outer container directory.

| Directory | Purpose |
| --- | --- |
| `cytnx_baseline_snapshot/` | The repository to be modified: Cytnx at commit `e28145ac` (tag `experiment-baseline`), frozen. Read-only reference. |
| `cytnx_control_plain/` | Control group. Agent guidance files only; no code. |
| `cytnx_treatment_rg/` | Treatment group. The rg rules in `.cursor/rules/` plus `docs/` (RFCs and the refactoring plan); no copied guidance files and no code. |
| `cytnx_experiment_docs/` | Comparison experiment records only. Belongs to no group. |

Control and treatment each receive a from-scratch re-implementation of the same functionality, written while reading baseline. The treatment documents and their version index are in `cytnx_treatment_rg/docs/README.md`.

Each group is its own workspace: open a group directory, not the project root, when working on it. Build output goes to `<group>/build/` and is git-ignored.

Baseline submodules are registered in the root `.gitmodules` and are not initialized. Initialize only if baseline must be built:

```bash
git submodule update --init \
  cytnx_baseline_snapshot/thirdparty/hptt \
  cytnx_baseline_snapshot/cmake_modules/morse_cmake
```

In `cytnx_control_plain`, run pre-commit with `--config cytnx_control_plain/.pre-commit-config.yaml`. The baseline `.github/workflows` are inactive in the subdirectory by design.
