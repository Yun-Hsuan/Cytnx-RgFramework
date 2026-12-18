# Project layout guardrails

- The project root is `/home/cloud/workspace/Cytnx-RgFramework`. Only `cytnx_experiment_docs`, `cytnx_experiment_tools`, `cytnx_baseline_snapshot`, `cytnx_control_plain` and `cytnx_treatment_rg` may exist at the top level. Never create, rename or move top-level directories.
- `cytnx_experiment_tools` holds experiment clocks. It is not a product tree: it has no `proto/`, `impl/`, or `test/` law, and clocks there must not edit `cytnx_baseline_snapshot` or `cytnx_treatment_rg`.
- Work only inside the assigned group directory.
- `cytnx_baseline_snapshot` is a read-only reference for every task. Reading it is allowed from any group; writing to it never is.
- Never read or write another group's directory, and never copy files from one group to another. New files are authored inside the assigned group; algorithms may be adapted by reading baseline.
- Branch off `master`, never push to `master`, keep commits small and Conventional, add the `Co-Authored-By:` trailer.
- Numerical behavior (convergence criteria, tie-breaking, fermion signs, dtype promotion) must not change; flag any suspected change for human review.
- All plans, notes, commit messages and code comments are English only, ASCII only.
