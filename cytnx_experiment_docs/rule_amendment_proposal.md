# Rule amendment proposal (DRAFT)

Status: DRAFT. Author: draft agent. Decision owner: the human architect.

This document only proposes. It does not change any rule file. The rules in `cytnx_treatment_rg/.cursor/rules/` stay byte-identical to `antitrash_spec` until the human edits them (rules 0.4 and 0.6). Each item gives the rule text, evidence measured on `cytnx_baseline_snapshot` (commit `e28145ac`), the options, a recommendation, and an empty decision line for the human.

Evidence was re-measured for this document:

| Fact | Value |
| --- | --- |
| Implementation files under `src/` and `include/` (cpp, hpp, cu, cuh, h) | 403 |
| Of those, files longer than 800 lines | 26 (largest: `include/UniTensor.hpp` 6339, `include/linalg.hpp` 3529, `src/BlockFermionicUniTensor.cpp` 2872) |
| Entries in `src/linalg/` | 71; only 2 match the three-segment regex (`arpack_block_layout.hpp`, `block_truncation_helpers.hpp`) |
| Files under `src/`, `include/`, `pybind/` with non-ASCII bytes | 4 (`include/Gncon.hpp`, `include/Network.hpp`, `src/linalg/Lanczos_Exp.cpp`, `src/linalg/block_truncation_helpers.hpp`) |
| Uses of `cytnx_error_msg` under `src/` and `include/` | 2023 |
| pybind files | 18 under `pybind/`; the class-binding files (for example `linalg_py.cpp`, `linop_py.cpp`, `tensor_py.cpp`) include the C++ library classes directly |

## A. Conflicts listed in the plan (section 3)

### A1. Rule 0.2: exactly five planes versus the working topology

- Rule text: the global space is "rigidly partitioned into five absolutely orthogonal topological planes" (presentation, compute, persistence and ephemeral, connector, SSOT). Rule 2.1 then says "multiple Physical Planes" and gives two examples.
- Evidence: rule 0.2 and rule 2.1 disagree on whether the plane set is fixed. The Cytnx system separates into about ten planes: ssot, presentation, network, tensor, placement, algebra, realization, memory, solver, persistence (see `plan_experiment_consolidated.md` section 4).
- Options:
  1. Keep five planes and force Cytnx into them. The compute plane would then hold network, tensor, placement, algebra, realization, memory and solver together, which is exactly the monolith rule 0.1 wants to prevent.
  2. Make the plane set a declared registry in the root `.prg`, and state in rule 0.2 that planes are bridged only by one-to-one connectors, each connector being its own space.
- Recommendation: option 2. Suggested rule 0.2 wording: "The global space is partitioned into the planes registered in the root `.prg`. The registry must contain one SSOT plane and may contain any number of further planes. Any two planes communicate only through one registered, one-to-one connector."
- Decision: ______

### A2. Rule 1.5: three lowercase segments for names and exported identifiers

- Rule text: file names and exported identifiers must match `^[a-z0-9]+_[a-z0-9]+_[a-z0-9]+(\.[a-z0-9]+)?$`.
- Evidence: the Cytnx public API is capitalized and two-segment or one-segment: `Lanczos_Gnd`, `Svd`, `Matmul`, the classes `Tensor`, `UniTensor`, `Storage`. The rule is written around TypeScript `ExportNamedDeclaration` nodes and does not say what an exported identifier is in C++ (global functions, class names, member functions, macros, namespace members).
- Open points the rule leaves undefined:
  - whether class members and methods are "exported identifiers";
  - whether the extension part counts toward the three segments (`krylov_lanczos_iterate.cpp` is 3 segments plus extension; `.hpp` and `.cpp` of the same name are two files);
  - whether files that are not implementation (`CMakeLists.txt`, test files, `.gitignore`) are exempt;
  - whether the contract files themselves (named `.prg`, `.rg`, `.trg`, no stem) are exempt.
- Options: (1) apply to every file and every symbol; (2) apply to implementation file names and to namespace-level exported functions and types only; list exempt file kinds explicitly.
- Recommendation: option 2. Exempt `CMakeLists.txt`, `.clang-format`, guidance files, and contract files by name. State that class member names follow the same lowercase underscore style but are not checked against the three-segment arity.
- Decision: ______

### A3. Rule 1.5 banned nouns versus the `.prg` role enumeration

- Rule text: rule 1.5 forbids high-entropy nouns such as Manager, Helper, Handler, Adapter in names. Rule 2.2 defines the role enumeration `{DOMAIN_CORE, PORT, ADAPTER, UI_SHELL, COMPOSITION_ROOT}`.
- Evidence: the role values are architecture nouns, and `ADAPTER` is one of the nouns that rule 1.5 bans. Earlier plan files used names such as `_adapter`, `_port`, `_core`, `_root`, `_broker`; all of these are renamed in Phase 2.
- Proposal: roles live only in the `role` field of `.prg` and never in file or identifier names. Add to rule 1.5 an explicit banned list: manager, helper, handler, adapter, port, core, root, broker, service, util.
- Decision: ______

### A4. Rule 2.1: no cross-plane imports versus the Python binding

- Rule text: inter-plane `Import` is prohibited and must cross through a connector schema.
- Evidence: the class-binding files under `pybind/` include C++ class headers directly and bind classes with methods (`py::class_`). A binding that exposes `Tensor` and `UniTensor` as objects with methods is by construction a cross-plane import of behavior.
- Options:
  1. Exempt the binding layer from rule 2.1 and 2.4 by declaring it an `UI_SHELL`-like site.
  2. Make the binding handle-based: Python holds opaque handles and DTOs; every operation is a function taking handles and DTOs and returning handles and DTOs.
- Recommendation: option 2 for the new code, because it is the only variant that keeps the checker's single-site guarantee. This changes the Python user experience (no `t.permute(...)` method style) unless a pure-Python wrapper layer re-creates it above the handle API. Decision on the user-facing style belongs to the human.
- Decision: ______

### A5. Rules 0.3 and 2.2: every directory needs a contract; unmapped AST is annihilated

- Rule text: a directory without `.prg` throws `ERR_TOPOLOGICAL_ADDRESSING_INVALID`; code outside the contracts is removed by the annihilation operator.
- Evidence: treatment starts with no code, and baseline stays outside every governed tree, so there is no migration problem. The practical consequence is ordering: contracts must exist before code, even for the build files and test directories.
- Open points: whether `build/` output, `CMakeLists.txt` and test fixture data directories need a `.prg`; whether third-party headers pulled by a realization site count as unmapped AST.
- Proposal: contract-before-code is kept as written. State that generated output (`build/`) is outside governance and that data fixtures are declared in the `.trg` of the test site.
- Decision: ______

### A6. Rule 1.3: 800-line cap

- Rule text: a single implementation file longer than 800 lines throws `ERR_ENTROPY_OVERFLOW_800`; contract files are excluded.
- Evidence: 26 baseline files exceed the cap, 5 of them headers (`UniTensor.hpp`, `linalg.hpp`, `Tensor.hpp`, `Storage.hpp`, `lapack_wrapper.hpp`) and 7 of them per-dtype element kernels (`Cast`, `SetElems`, `SetElems_contiguous`, `TNPerm` in the CPU and GPU backends).
- Open points: headers and sources are separate files in C++, so a public header can hold at most 800 lines of declarations; test files and generated code are not mentioned.
- Proposal: keep 800 for every hand-written implementation file in C++ including headers and test files. State that generated files are excluded only if they are listed in the `.trg` as generated and the generator is itself a governed site.
- Decision: ______

### A7. Rule 1.1: ASCII only

- Rule text: identifiers, string literals and comments must be ASCII, else `ERR_NON_ENGLISH_LEXEME_DETECTED`.
- Evidence: 4 baseline files contain non-ASCII bytes; they are baseline code and are not copied (treatment re-writes). No conflict for new code.
- Open point: the rule says "standard operator set"; typographic characters in comments (curly quotes, math symbols) are unspecified. Plan section 5 forbids them in treatment.
- Proposal: no amendment needed beyond naming the exact set (bytes 0x20 to 0x7E plus newline and tab).
- Decision: ______

### A8. Rule 1.2: no natural-language strings in core logic

- Rule text: natural language text must be extracted to an i18n dictionary. The checker rule only inspects UI nodes (`JSXText`, `textContent`).
- Evidence: 2023 uses of `cytnx_error_msg` embed English sentences in library code. The checker sentence limits itself to UI nodes, so for a non-UI library the rule is silent; the ontology sentence ("direct binding ... in core logic is strictly prohibited") says the opposite.
- Options: (1) error sites emit error codes plus structured fields and the presentation plane renders messages; (2) declare error text exempt outside the presentation plane.
- Recommendation: option 1 for new code. An error DTO (`code`, `site`, `fields`) is returned across connectors, and the presentation site owns the text. This also fits the DTO-only rule.
- Decision: ______

### A9. Precedence between aise rules and the guidance files in the same group

- Evidence: treatment holds both `.cursor/rules/aise-*.mdc` (always apply) and the copied baseline `AGENTS.md`. Examples of direct conflict: `AGENTS.md` mandates error raising through `cytnx_error_msg` with a message string (see A8) and keeps `PascalCase` for type names (see A2); the aise rules restrict both.
- Proposal: the aise rules win in treatment for anything they cover. State this in the first lines of `cytnx_treatment_rg/AGENTS.md` through a human-authored edit; the draft agent will not edit that file unprompted.
- Decision: ______

## B. Additional conflicts found while drafting

### B1. Contract acronyms differ between rule 0.3 and rule 2.2

- Rule 0.3 expands `.prg` as "Plane Rule Grammar / Topological Blueprint", `.rg` as "Rule Grammar / Semantic Contract" holding `<C, K, A>` and Hoare logic, `.trg` as "Topology Resource Graph / Dependency Tree" holding resource and capability deprivation.
- Rule 2.2 expands `.prg` as "Protocol Routing Graph" (namespaces and role), `.rg` as "Rule/Restriction Graph" (`allowed_imports` whitelist), `.trg` as "Traceability Record Graph" (scenario to port links).
- The content assigned to `.rg` and `.trg` is different in the two rules: 0.3 puts I/O signatures and resource permissions there; 2.2 puts import whitelists and traceability there.
- Proposal: pick one expansion and one content assignment per file. Until then the draft contracts in Phase 2 contain a union of both: `.prg` holds directory namespace, role, plane and DAG; `.rg` holds I/O signatures, Hoare conditions and `allowed_imports`; `.trg` holds resources, capabilities and traceability links, each in its own section.
- Decision: ______

### B2. The rules use TypeScript AST vocabulary; Cytnx is C++ and CUDA

- Evidence: the checker conditions name `ImportDeclaration`, `ExportNamedDeclaration`, `InterfaceDeclaration`, `TypeAliasDeclaration`, `ClassDeclaration`, `MethodSignatures`, `IfStatement`, `JSXText`.
- Needed mapping for C++ (proposal): import edge = `#include` of a project header; third-party include is registered separately (B3); pure interface = abstract class with only pure virtual functions or a concept; DTO = `struct` with data members only and no member functions except constructors; exported identifier = name declared in a header outside an unnamed namespace; hub file = a source with only declarations, includes and forwarding calls (no `if`, `for`, `while`, `switch`, no non-initializing assignment).
- Decision: ______

### B3. Third-party libraries are not covered

- Evidence: realization sites must include BLAS/LAPACK, ARPACK, HPTT, CUDA, cuBLAS, cuSOLVER, cuTENSOR and cuQuantum headers. Rule 2.2 whitelists imports but does not say whether an external header is an import edge, and rule 0.3 mentions ambient capability deprivation only for network and filesystem.
- Proposal: external headers are import edges and must appear in `allowed_imports` of the site; each realization family site lists its libraries in `.trg`. Only realization sites for that family may list the library.
- Decision: ______

### B4. Rule 2.4: PORT signatures with method members versus a port that is itself an interface

- Rule text: PORT function signatures must not take or return object structures containing method members.
- Evidence: in C++ a port is an abstract class whose members are methods. The rule means the parameter and return types, not the port type itself, but this is not stated. Opaque handles (an integer id or a pointer-sized token) must be allowed as primitives, otherwise tensor data can never cross a connector without copying.
- Proposal: add to rule 2.4 "A handle is a primitive: a value type with no member functions that identifies an object owned by one site. A port may receive and return DTOs, primitives and handles only." Define when a handle is valid (owner site, lifetime in `.trg`).
- Decision: ______

### B5. Rule 0.5 versus test authoring by agents

- Rule text: the test lattice is initially empty and all verification suites are immutable protocol assets with zero write permission for generative agents.
- Evidence: plan section 9 has the agent draft new slice tests and the human lock them (state machine 0.4). Also rule 0.4 triggers the checker only after AUTHORIZED, so there is no checker run on a DRAFT.
- Proposal: tests are protocol assets in `DRAFT` while drafted by the draft agent and become read-only at `AUTHORIZED`, same as contracts. Clarify that the draft agent may write tests only in `DRAFT`.
- Decision: ______

### B6. Rule 1.4: hub files and C++ headers

- Rule text: when a file nears the cap it becomes a hub with no control flow, delegating to `_topo_<name>` directory.
- Evidence: rule 1.4 requires the directory name to start with an underscore, which also conflicts with the repository's own C++ guidance (no leading underscore in new C++ names, `AGENTS.md`). It also conflicts with rule 1.5 (`_topo_krylov_lanczos_iterate` has more than three segments when it is split at underscores, and the name begins with an empty segment).
- Proposal: keep the `_topo_` prefix as a directory marker only, and exempt directory names with this prefix from rule 1.5 and from the C++ leading-underscore guidance (the latter applies to identifiers, not directories).
- Decision: ______

### B7. Rule 1.5 file-name regex and file-extension forms

- Evidence: the regex's optional extension is a single `[a-z0-9]+`; C++ files commonly use `.hpp`, `.cpp`, `.cu`, `.cuh`, `.inl`; `.tar.gz`-style double extensions are not used. The regex rejects any file whose stem has more than two underscores, for example `krylov_lanczos_iterate_test.cpp`, which means test files need a different naming rule.
- Proposal: tests are named `<context>_<component>_<action>` of the site they test and live in the test lattice directory of that site, with the suffix carried by the directory (`tests/`) rather than by the name.
- Decision: ______

## C. Order of decisions

1. A1 (plane registry) and B1 (contract expansions), because Phase 2 drafts depend on them.
2. A2, A3, B2, B3, B4 (naming and C++ mapping).
3. A4 and A8 (binding style and error text) can wait until the first slice passes; they affect later slices, not the Lanczos slice.
4. A5, A6, A7, A9, B5, B6, B7 can be taken together in one editing pass.

Until decisions arrive, Phase 2 uses the recommendations as working defaults and marks every contract `DRAFT`.
