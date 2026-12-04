---
name: Cytnx rg experiment plan
overview: "Consolidated English plan for the first real implementation of rg-framework on Cytnx: lay out a three-group experiment, draft the rule amendments only a human can approve, define the target topology, and deliver one runnable vertical slice (Krylov ground state) as proof."
todos:
  - id: phase0-layout
    content: "Execute the directory layout: branch, tag, move baseline, create control and treatment with guidance files only, register baseline submodules, move rules into treatment, organize docs, verify, commit without pushing"
    status: in_progress
  - id: phase1-rule-proposal
    content: Draft rule_amendment_proposal.md covering the conflicts in section 3 for human decision
    status: pending
  - id: phase2-contracts
    content: Draft plane registry, connectors, three-segment site names, and .prg/.rg for the first slice; wait for human AUTHORIZED
    status: pending
  - id: phase3-slice
    content: Implement the plain-array Lanczos ground-state slice in treatment, run the slice tests and the checker, and run the control equivalent from an empty directory
    status: pending
  - id: phase4-review
    content: Compare groups against the experiment protocol and decide the next expansion
    status: pending
isProject: false
---

# Cytnx x rg-framework: first implementation experiment (consolidated plan)

## 0. Purpose and status

- This is the first real implementation of rg-framework. The thought experiment is already published, so the evidence must be running code, not diagrams.
- The experiment has three groups. `cytnx_baseline_snapshot` is the repository to be modified: the current Cytnx at commit `e28145ac`, frozen. `cytnx_control_plain` and `cytnx_treatment_rg` start with no Cytnx code. Each receives a from-scratch re-implementation of the same functionality, written while reading baseline: the control without rg-framework, the treatment with it.
- rg-framework itself (the three rule files and, later, the `.prg`, `.rg` and `.trg` contracts) lives only in `cytnx_treatment_rg`. Nothing about it may appear in baseline, control, or the project root.
- All plans, notes, commit messages and code comments from now on are English only, ASCII only.
- This plan is a DRAFT. Contracts and rule text are owned by the human; an agent may only propose (rules 0.4 and 0.6).
- Earlier plan files in `~/.cursor/plans/` (suffixes `309edc6d`, `c9c06d06`, `f253e5f3`, `b556539b`, `66d2f847`) stay untouched. They are inputs, not instructions. This plan supersedes them where they disagree.

## 1. Verified facts about the current state

- Project root: `/home/cloud/workspace/Cytnx-RgFramework`. It is the git repository root. There is no outer container directory.
- Branch `master`, HEAD `e28145ac`, 1919 tracked files, clean working tree. The only untracked content is `.cursor/` (git-ignored), which holds the three aise rule files copied from `/home/cloud/workspace/antitrash_spec/.cursor/rules/`. All three have `alwaysApply: true` and match the originals byte for byte.
- Submodules `thirdparty/hptt`, `thirdparty/doxygen-awesome-css` and `cmake_modules/morse_cmake` are not initialized. No git hooks are installed.
- Size and shape of the code: 403 implementation files under `src/` and `include/`; 26 of them exceed 800 lines (`include/UniTensor.hpp` has 6339). In `src/linalg/` only 2 of 71 file names match the three-segment naming rule. 4 files contain non-ASCII characters.
- Krylov facts (callers, inputs, outputs, dependencies) are in section 6.

## 2. Phase 0: directory layout

### 2.1 Target layout

```
/home/cloud/workspace/Cytnx-RgFramework/       project root, git root (unchanged identity)
  .git/
  .gitmodules                  stays at root, rewritten (see 2.3 step 4)
  .gitignore                   new, contains only: build/ (matches in every subdirectory)
  AGENTS.md                    new, neutral directory guardrails only (section 8)
  README.md                    new, explains the three groups
  cytnx_experiment_docs/       plans, notes, protocol; belongs to no group
  cytnx_baseline_snapshot/     all current Cytnx content, frozen
  cytnx_control_plain/         starts with agent guidance files only; no Cytnx code, no rg-framework
  cytnx_treatment_rg/          starts with the same guidance files plus .cursor/rules (three aise files); no Cytnx code
```

- Only these four top-level directories may exist. New experiment groups are added side by side (for example `cytnx_control_plain_2`); existing ones are never renamed or moved.
- Each group is its own workspace, so groups never share build output.
- The guidance files that control and treatment both start with are copies of baseline's `AGENTS.md`, `CLAUDE.md`, `GEMINI.md`, `.agents/` (with its skills), `.claude/` (symlink to `../.agents/skills`), `.clang-format` and `.pre-commit-config.yaml`. Both groups get the identical set, so the only difference at the start is rg-framework. They contain no Cytnx source, so a group is empty in terms of code until its agent writes some. If you want the groups to start with no guidance files either, drop the copy in step 4.

### 2.2 Where current data goes

- Move with history (`git mv`): every tracked top-level entry except `.gitmodules` goes into `cytnx_baseline_snapshot/`. This includes `.agents`, `.claude` (its relative symlink `skills -> ../.agents/skills` survives because both move together), `.github`, `.gitignore`, `.idea`, `.pre-commit-config.yaml`, `AGENTS.md`, `CLAUDE.md`, `GEMINI.md`, `CMakeLists.txt`, `CMakePresets.json`, `include`, `src`, `pybind`, `cytnx`, `tests`, `pytests`, `example`, `docs`, `thirdparty`, `cmake_modules`, and the rest.
- Copy only the guidance files listed in 2.1 (not the code) from baseline into control and treatment, with `cp -a` so the `.claude/skills` symlink stays a symlink.
- Move (untracked): root `.cursor/rules/` goes to `cytnx_treatment_rg/.cursor/rules/`. After that the project root contains no aise rules.
- Copy into `cytnx_experiment_docs/` (originals stay where they are, because other workspaces cannot see `~/.cursor/plans/`): the five plan files as `plan_layering_inventory.md`, `plan_planes_connectors_v2.md`, `plan_rg_topology_v3.md`, `plan_rules_import.md`, `plan_directory_layout.md`, and `/home/cloud/notes/cytnx-rgf-architecture-discussion-2026-12-04.md` as `notes_architecture_discussion.md`.
- Do not touch: `/home/cloud/workspace/antitrash_spec/` (source of the rules) and unrelated plan files.

### 2.3 Steps (new branch, never on master, never pushed)

1. `git switch -c experiment/layout master`.
2. `git tag experiment-baseline e28145ac`.
3. `mkdir cytnx_baseline_snapshot`; `git mv` each entry from `git ls-tree --name-only HEAD` (except `.gitmodules`) into it.
4. Create `cytnx_control_plain/` and `cytnx_treatment_rg/` and copy into each the identical guidance files listed in 2.1 from `cytnx_baseline_snapshot/`. Do not copy any source, build, test, docs or example content.
5. Submodules: git reads only the root `.gitmodules`. Only baseline holds submodules now, so rewrite the three entries with the `cytnx_baseline_snapshot/` path prefix (same URLs). The gitlinks moved with `git mv` in step 3. `git ls-files -s | grep '^160000'` must show exactly three lines. Control and treatment have no submodules. Initialize baseline's only if baseline must be built, from the project root: `git submodule update --init cytnx_baseline_snapshot/thirdparty/hptt cytnx_baseline_snapshot/cmake_modules/morse_cmake` (morse_cmake is on gitlab, so network access is needed). Current commits for reference: `cmake_modules/morse_cmake` 8090b37305a01ea2321fb1856b0fc7ec3a70a6d2, `thirdparty/doxygen-awesome-css` 245c7c94c20eac22730ef89035967f78b77bf405, `thirdparty/hptt` c444619b7baeca6d7f74d45199142139349e0014.
6. `mkdir -p cytnx_treatment_rg/.cursor && mv .cursor/rules cytnx_treatment_rg/.cursor/rules`; remove the empty root `.cursor/`.
7. Do not copy baseline's `.gitignore` into the groups. The root `.gitignore` (`build/`) covers them, and no pattern anywhere ignores `.cursor/` outside baseline, so the rules in treatment are versioned without extra exceptions.
8. Create `cytnx_experiment_docs/` with the files from 2.2 plus `experiment_protocol.md` (section 7).
9. Create root `README.md`, root `AGENTS.md` (section 8.1 only, no rg content) and root `.gitignore` (`build/` only).
10. Commit as `chore(repo): lay out baseline, control and treatment experiment groups` with a `Co-Authored-By:` trailer (required by the existing AGENTS.md). Do not push.

### 2.4 Verification

- `git diff -M --summary experiment-baseline HEAD` shows baseline files only as 100 percent renames, plus the new root files, the two groups' guidance files, and the docs directory.
- `cytnx_control_plain` and `cytnx_treatment_rg` contain exactly the guidance files from 2.1 (treatment also has `.cursor/rules/`) and nothing else; `diff -r` of the two, ignoring `.cursor/`, is empty.
- Three gitlinks, all under `cytnx_baseline_snapshot/`.
- `cmp` confirms the three rule files in treatment equal the originals in `antitrash_spec`, and no aise file exists anywhere else in the repository.
- Do not build inside baseline. A configure smoke test of baseline is optional and, if done, uses the `build-test-workflow` skill on a scratch copy outside the repository.

### 2.5 Known layout risks

- `.github/workflows` becomes inactive once it lives in a subdirectory. This is intended; do not move it back.
- There is no root `.pre-commit-config.yaml` any more; inside a group run `pre-commit` with `--config <group>/.pre-commit-config.yaml`.
- Treatment starts with no code, so there is nothing to flag yet. From the first new directory on, every directory needs a `.prg` before any code is written (rules 0.3 and 2.2). The legacy Cytnx tree lives only in baseline, outside every governed tree.

## 3. Phase 1: rule amendment proposal (human-owned)

The ten-plane structure fits the system better than the rules allow. The rule text is the weak part, so the first deliverable of the treatment group is a written proposal, not code. The agent drafts `cytnx_experiment_docs/rule_amendment_proposal.md`; the human decides and edits the rules.

Conflicts to resolve, each with its evidence:

- Rule 0.2 says the global space is partitioned into exactly five planes. The working topology (section 4) uses about ten. Proposal: the root `.prg` declares a plane registry, and the rule says planes are bridged only by one-to-one connectors.
- Rule 1.5 requires file names and exported identifiers to be exactly three lowercase segments. The Cytnx public API is capitalized and two-segment (for example `Lanczos_Gnd`, `Svd`, `Matmul`, the classes `Tensor` and `UniTensor`). The rule does not say whether it applies to C++ public symbols.
- Rule 1.5 also bans high-entropy nouns such as Manager, Helper, Handler and Adapter in names, while the `.prg` role enumeration uses role words. Resolution: roles live in `.prg`, never in names.
- Rule 2.1 forbids imports across planes. The pybind layer imports the C++ classes directly, so it needs a handle-based binding or an explicit exemption.
- Rules 0.3 and 2.2 treat any code outside a contract as residual to be deleted and every directory as needing a `.prg`. Since treatment starts empty and baseline stays outside every governed tree, this is no longer a migration problem; it only means contracts must exist before code in treatment.
- Rule 1.3 caps files at 800 lines; 26 files exceed it.
- Rule 1.1 requires ASCII; 4 files do not comply.
- Rule 1.2 bans natural-language strings in core logic; the library's error messages are such strings.
- Precedence between the aise rules and the existing Cytnx `AGENTS.md` inside the same group is undefined.

## 4. Phase 2: target topology (working hypothesis, pending Phase 1)

Planes (provisional registry): ssot (DTO definitions only), presentation, network, tensor, placement, algebra, realization, memory, solver, persistence. Distribution is reserved with no code. An algorithm layer for DMRG, TDVP and ED workflows is open (section 10).

Principles that came out of the design discussion:

- Planes talk only through one-to-one connectors carrying DTOs and opaque handles. No class instances with methods cross a connector (rules 2.3 and 2.4).
- Every plane is checked on its own: the checker looks only at the inputs and outputs the plane registers on its connectors and never follows calls into other planes.
- Memory and device decisions are made after the physical declaration and before any operation is invoked. The placement plane produces a placement decision DTO; the memory plane only executes it. Operation outputs whose size is known only at run time follow the same decision.
- Realization is grouped by third-party library family, matching the existing build switches: native CPU (always), BLAS/LAPACK (MKL or OpenBLAS), HPTT, ARPACK (always linked), CUDA native, CUDA math libraries (cuBLAS, cuSOLVER, cuRAND, CUB), cuTENSOR, cuQuantum. Each family owns its build switch, capability record, library handles and error translation.
- Krylov is a solver with DTO-only input and output. It never calls the algebra plane directly; vector operations go through the tensor plane. The old `LinOp` class is not reused as a contract.

```mermaid
flowchart LR
  Pres["presentation"]
  Solv["solver"]
  Net["network"]
  Ten["tensor"]
  Plc["placement"]
  Alg["algebra"]
  Rea["realization (library families)"]
  Mem["memory"]
  Per["persistence"]
  Dto["ssot (DTO only)"]

  Pres ---|"conn_presentation_solver"| Solv
  Pres ---|"conn_presentation_network"| Net
  Pres ---|"conn_presentation_tensor"| Ten
  Net ---|"conn_network_tensor"| Ten
  Solv ---|"conn_solver_tensor"| Ten
  Ten ---|"conn_tensor_placement"| Plc
  Plc ---|"conn_placement_algebra"| Alg
  Plc ---|"conn_placement_memory"| Mem
  Alg ---|"conn_algebra_realization"| Rea
  Rea ---|"conn_realization_memory"| Mem
  Ten ---|"conn_tensor_persistence"| Per
  Dto -.->|"schema read"| Solv
  Dto -.->|"schema read"| Ten
  Dto -.->|"schema read"| Plc
  Dto -.->|"schema read"| Alg
  Dto -.->|"schema read"| Rea
  Dto -.->|"schema read"| Mem
```

The full inventory of what lives in each plane (every header, source file, backend directory, binding and test of the current repository) is in `cytnx_experiment_docs/plan_layering_inventory.md`. The final registry and connector list are fixed only after Phase 1.

## 5. Naming convention for everything new in treatment

- Every new file name and exported identifier is exactly three lowercase ASCII segments joined by underscores: context, component, action. Example: `krylov_lanczos_iterate`.
- Do not use architecture nouns in names: manager, helper, handler, adapter, port, core, root, broker, service, util. The role of a site (domain logic, interface, implementation, composition) is declared in its `.prg`, not in its name.
- Plane directory names and connector names follow the same three-segment form where possible.
- Comments and strings are English ASCII. No Chinese, no typographic quotes, no math symbols outside ASCII.
- No new file may exceed 800 lines. If one approaches it, fracture it as rule 1.4 describes.
- The previous plan's site names that contain the banned nouns are to be renamed under this convention in Phase 2.

## 6. Krylov facts that drive the first slice

- Callers: only user-level algorithms and tests. `example/DMRG/dmrg_two_sites_U1.py` (Lanczos ground state), `example/TDVP/tdvp1_dense.py` (`Lanczos_Exp`), `example/ED/ed_ising.py` (Lanczos ER), plus tests and docs. Nothing inside the library calls Krylov.
- Inputs: a `LinOp` (virtual `matvec`, implemented by the caller, often in Python), an initial `Tensor` or `UniTensor`, and parameters (method or which, tolerance, max iterations, k, vector flags, Krylov dimension, verbose).
- Outputs: a list of `Tensor` or `UniTensor` (eigenvalues, optional eigenvectors) or one vector for `Lanczos_Exp`. Convergence information is only printed, never returned.
- Dependencies by path: the plain path (`src/linalg/Lanczos_Gnd.cpp`, `Lanczos_ER.cpp`) uses vector dot, norm, scaling, clone, dtype cast and small tridiagonal or Hermitian solves. The labeled path (`Lanczos_Gnd_Ut.cpp`, `Lanczos_Exp.cpp`) uses `Contract` for inner products and inspects `is_diag` and fermionic twists. The ARPACK path (`Lanczos.cpp`, `Arnoldi.cpp`) takes raw pointers and a block layout helper.
- Why it does not pass the rules as it is: its inputs and outputs are classes with methods and its operator type is a class with methods (rules 2.3 and 2.4).

## 7. Experiment protocol (written to `experiment_protocol.md`)

- Same reference (baseline at `e28145ac`), same task text, same acceptance criteria, same agent and model for control and treatment. Both groups start with the identical guidance files and no code; the only difference is rg-framework.
- Baseline's `tests/` and `pytests/` are the frozen reference. Both groups may read them and derive expected values from them; each group writes its own tests in its own directory.
- Record per group: configure, build and test results; number of cross-module include edges; files over 800 lines; names violating the naming rule; checker findings (treatment only); elapsed time and cost.
- Before each session verify the injected always-apply rules: baseline and control must show no aise rules; treatment must show all three.

## 8. Guardrails for implementing agents

### 8.1 Root `AGENTS.md` (neutral; must not mention rg-framework, contracts or aise)

- The project root is `/home/cloud/workspace/Cytnx-RgFramework`. Only `cytnx_experiment_docs`, `cytnx_baseline_snapshot`, `cytnx_control_plain` and `cytnx_treatment_rg` may exist at the top level. Never create, rename or move top-level directories.
- Work only inside the assigned group directory.
- `cytnx_baseline_snapshot` is a read-only reference for every task. Reading it is allowed from any group; writing to it never is.
- Never read or write another group's directory, and never copy files from one group to another. New files are authored inside the assigned group; algorithms may be adapted by reading baseline.
- Branch off `master`, never push to `master`, keep commits small and Conventional, add the `Co-Authored-By:` trailer.
- Numerical behavior (convergence criteria, tie-breaking, fermion signs, dtype promotion) must not change; flag any suspected change for human review.

### 8.2 Treatment only

- No extra file is needed. The rules in `cytnx_treatment_rg/.cursor/rules/` already state the treatment-specific constraints: agents may not edit the rule files or any contract marked AUTHORIZED, may not mark a contract AUTHORIZED, and propose contracts only (rules 0.4 and 0.6).
- Precedence between those rules and the guidance files copied from baseline is resolved in Phase 1.

## 9. Phase 3: first vertical slice, with code to show

Scope: the plain-array Lanczos ground-state path (behavior of `src/linalg/Lanczos_Gnd.cpp`), implemented as new rg-governed sites in `cytnx_treatment_rg`, crossing every plane the slice needs and nothing more.

- Sites (three-segment names, roles in `.prg`): the Lanczos recurrence and Ritz solve in the solver plane; vector reduce, update and scale contracts in the tensor plane; one host-memory buffer site; one native CPU realization site and one BLAS realization site behind the placement decision; DTOs in the ssot plane (`krylov_request_dto`, `krylov_result_dto`, `krylov_config_dto`, `operator_request_dto`, `vector_handle_dto`, `placement_decision_dto`).
- The operator is a request and response pair: the solver emits "apply the operator to handle h" and receives a handle back. The test driver in the presentation plane answers it.
- New sites re-implement the algorithm by reading baseline `src/linalg/Lanczos_Gnd.cpp`. They never include or link anything from baseline, and files are never copied across groups.
- The slice builds as a small standalone project inside `cytnx_treatment_rg` (its own CMake and test target), not as the full Cytnx build.
- Acceptance: the new tests use the inputs and tolerances of baseline `tests/linalg_test/Lanczos_Gnd_test.cpp` and `Lanczos_Gnd_breakdown_test.cpp`, with expected eigenvalues taken from those tests as independent reference values (not from running another implementation). The agent drafts the tests and the human locks them.
- Delivered artifacts: the `.prg`, `.rg` and `.trg` files (DRAFT, then AUTHORIZED by the human), the implementation, the test results, and a checker run showing no violations.
- The control group performs the equivalent task from an empty directory, without rg-framework, with the same task text and acceptance criteria, for comparison.

## 10. Open decisions (human only)

- Rule amendments listed in section 3, including the final plane registry.
- Whether the re-implementations must eventually keep the public API of baseline (`Tensor`, `UniTensor`, `LinOp`, capitalized function names) through a declared compatibility surface, or may break it.
- Whether control and treatment should really start with the guidance files from baseline (current default, see 2.1) or with nothing at all.
- How the Python binding becomes handle-based under rule 2.1.
- Whether the library ships DMRG, TDVP and ED workflows or only the model and operator-building pieces, and if so under which plane.
- Whether automatic device selection, automatic transfer and distribution across GPUs or nodes are in scope. Today Cytnx only places a tensor on a user-chosen device and copies between GPUs; there is no partitioning or cluster code.
- Error message strings in core logic (rule 1.2).

## 11. Order of work

1. Phase 0: layout (section 2).
2. Phase 1: rule amendment proposal, human decision (section 3).
3. Phase 2: draft the registry, connectors, site names, `.prg` and `.rg` for the first slice only (sections 4 and 5), human authorizes.
4. Phase 3: implement and demonstrate the slice (section 9), run the control equivalent.
5. Review results against the protocol, then decide how to expand to labeled tensors, ARPACK, placement across devices and the remaining planes.
