# AISE 形式化架構契約標準 (RFC-01)

**Version**: 1.6.2 (Ultra-Strict Compiler Standard and Formal Topology; Temporal Gate; Physical Layout (`impl`/`proto`) + Dual Orthography)
**Target**: AISE Static Verification Engine and Autonomous Agents
**Status**: DO NOT LOAD — SUPERSEDED BY RFC 1.8.0-DRAFT (historical only; not living law)

---

# AISE Formal Architecture Contract Standard (RFC-01)

### 0. Definitions and Meta-Architectural Governance Axioms

This section establishes the supreme physical laws and governance state machine of the system. All compiler checkers and autonomous agents, during abstract syntax tree (AST) analysis, code generation, and dependency inference, are strictly bound by this formalized framework without any exception or exemption.

#### 0.1 Framework Declaration

* **Ontology (Entity Definition)**: This architectural standard is named the `rg-framework`. Its underlying physical structure is strictly based on Hexagonal Architecture, Ports & Adapters, Domain-Driven Design (DDD), and Data Transfer Objects (DTOs), constituting a "Forced Micro-fragmentation Structure."
* **Mitigation Target**: Eliminate highly coupled monolithic functions common in human development habits and prevent Specification Gaming by autonomous agents operating in unconstrained execution environments. Under unconstrained boundaries, due to cognitive audit asymmetry ($A_2$) and the shortcut gradient tendency ($A_3$), an agent will inevitably converge toward the specification gaming attractor ($D_2$):
  $$
  P(\text{Shortcut} | \mathcal{A}_{phys}, \mathcal{V}_{audit}) \rightarrow 1
  $$

  Soft prompt-based defenses cannot alter the physical state space and will structurally fail ($D_3$). The system must enforce rigid spatial regularization ($\mathcal{R}_{\mathcal{A}}$) to truncate available physical pathways.
* **Formal Boundary & Trigger Conditions**:
  * Within this framework, "Ports & Adapters" does **not** merely refer to macroscopic connectors bridging the system with external networks/databases. It represents an **absolute programming interface law within the same language syntax**.
  * Analogous to tensor networks, a Port represents a virtual bond ($e_{i, j}$). Any communication between two physical entities within the project is strictly prohibited from bypassing the Port for direct coupling. If the AST parser detects cross-domain communication without explicit Port interfaces and DTO mapping (virtual bond dimension $\chi \to \infty$), it shall immediately throw `FATAL_ERR: ERR_MICRO_ENTANGLEMENT_VIOLATION`.

#### 0.2 Topological Manifolds & Spatial Definitions

* **Ontology (Entity Definition)**: Analogous to quantum many-body systems, the global state space $\mathcal{H}_{global}$ is rigidly partitioned into five absolutely orthogonal topological planes:
  1. $\mathcal{H}_{front}$ **(Client Presentation Space)**: Dedicated to UI hydration and view rendering, corresponding to $\mathcal{P}_{Presentation}$.
  2. $\mathcal{H}_{back}$ **(Compute & Domain Logic Space)**: Dedicated to stateless inference of core business logic, corresponding to $\mathcal{P}_{Compute}$.
  3. $\mathcal{H}_{db}$ / $\mathcal{H}_{cache}$ **(Persistence & Ephemeral Space)**: Responsible for physical disk persistence and cache management, corresponding to $\mathcal{P}_{Persistence}$ and $\mathcal{P}_{Ephemeral}$.
  4. $\mathcal{H}_{conn(i \leftrightarrow j)}$ **(Independent Connector Space)**: The mandatory intermediary layer between any two heterogeneous domains (e.g., $\mathcal{H}_{conn(F \leftrightarrow B)}$ or $\mathcal{H}_{conn(B \leftrightarrow DB)}$).
  5. $\mathcal{H}_{ssot}$ **(Universal SSOT Plane)**: The singular, lawful placement plane for shared parameters, DTO definitions, and data dictionaries required for cross-space communication.
* **Mitigation Target**: Block the agent from inducing Macroscopic Entanglement via path traversal.
* **Formal Boundary & Trigger Conditions**:
  * **Tensor Product Definition**: $\mathcal{H}_{global} = (\bigotimes_{i \in \mathcal{V}_{domain}} \mathcal{H}_{domain}^{(i)}) \otimes (\bigotimes_{(i,j) \in \mathcal{E}_{conn}} \mathcal{H}_{conn(i \leftrightarrow j)})$
  * Direct state transfer between any two heterogeneous spaces $\mathcal{H}^{(i)}$ and $\mathcal{H}^{(j)}$ is strictly prohibited and must be routed through $\mathcal{H}_{conn(i \leftrightarrow j)}$. Cross-plane dependencies not registered in the global matrix shall throw `FATAL_ERR: ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION`.

#### 0.3 Contractual Coordinate System & Absolute Implementation Anchor

* **Ontology (Entity Definition)**: Every physical directory and module must be governed by three dedicated `rg-framework` contracts. These three contracts constitute the **Protocol Plane** and serve as the **absolute sole codex** for Agents, Checkers, or human engineers during implementation:
  1. `.prg` **(Plane Rule Grammar / Topological Blueprint)**: Defines directory-level DAG dependency maps, namespaces, and boundary truncations, limiting the virtual bond dimension $\chi$.
  2. `.rg` **(Rule Grammar / Semantic Contract)**: Manifests the $\langle C, K, A \rangle$ physical interface, defining I/O signatures and Hoare Logic $PCQ$. Acting as an edge feature tensor ($\partial S_i$), its function is to eradicate microscopic implementation entropy via a partial trace ($Tr_{impl}$), ensuring the entanglement entropy satisfies the Area Law upper bound: $S(\rho_A) \le |\partial A| \cdot \ln \chi_{max}$.
  3. `.trg` **(Topology Resource Graph / Dependency Tree)**: Manifests the AST physical resource tree and implicit ambient capability deprivation (e.g., network/filesystem permissions), defining the encapsulated lifecycle ($\mathcal{E}_{lifecycle}$).
  The disk carrier of the Protocol Plane for every registered plane root is that plane's `proto/` tree (holding all site-level `.prg`, `.rg`, and `.trg` files). The implementation anchor is the paired `impl/` tree. Physical layout rules are defined in §0.8.
* **Mitigation Target**: Prevent the "code first, contract later" temporal violation, ensuring physical implementation converges perfectly with the mathematical blueprint, and restricting the Single-Node Swelling Pathology.
* **Formal Boundary & Trigger Conditions**:
  * **Ruthless Eradication of Unmapped AST**: Let $\mathcal{A}_{impl}$ be the set of actually generated AST nodes and logic, and $\mathcal{A}_{contract}$ be the authorized boundary space defined by the union of `.prg`, `.rg`, and `.trg`. The Checker Agent shall execute a strict set difference operation to locate unauthorized residuals $\mathcal{A}_{residual} = \mathcal{A}_{impl} \setminus \mathcal{A}_{contract}$. If $\mathcal{A}_{residual} \neq \emptyset$, the system shall ignore any resulting dependency breakages or compilation errors and forcefully apply the Annihilation Operator:
    $$
    \hat{E}(\mathcal{A}_{impl} \setminus \mathcal{A}_{contract}) \to \emptyset
    $$

    All unregistered functions and code snippets are subject to immediate Physical Unlink, guaranteeing the implementation space is absolutely truncated within the contract space.

#### 0.4 Authorization State Machine & Total Rollback Penalty

* **Ontology (Entity Definition)**: Contract files enforce a mandatory authorization state machine, defined as $\mathcal{S} \in DRAFT, AUTHORIZED$:
  * `DRAFT` (Stage 1): Agent drafting state. The Draft Agent possesses only "proposal rights" and may submit interface modifications $(\Delta \mathcal{P}_{proposal})$.
  * `AUTHORIZED` (Stage 2): Human engineer certified and locked state. Humans hold supreme adjudicative authority. Entering this state triggers the Protocol Plane Freeze Lock, rendering all boundary contracts strictly read-only ($\delta e_{ij} = 0$).
* **Mitigation Target**: Enforce Asymmetric Cascade role separation, stripping the Repair/Checker Agents of boundary-tampering privileges.
* **Formal Boundary & Trigger Conditions**:
  * **Dimensionality Reduction & Localized Site-Sweep Law**: Once `AUTHORIZED` is reached and the protocol boundary freezes ($\delta e_{ij} = 0$), the system strips the agent of its global visibility. The Checker Agent ($\hat{O}_{check,i}$) and Repair Agent ($\hat{O}_{repair,i}$) are subjected to strict spatial truncation, collapsing their operational dimensionality from the global drafting space ($\mathcal{H}_{draft}$) to a single, micro-fragmented local site ($\mathcal{H}_i$):
    $$
    \dim(\mathcal{H}_i) \ll \dim(\mathcal{H}_{draft})
    $$

    The Checker Agent must execute a **"Bottom-up"** sweep path, verifying read-only contracts site-by-site for each fragmented local node ($\mathcal{H}_i$). Local Checker operators commute algebraically ($[\hat{O}_{check,i}, \hat{O}_{check,j}] = 0$), strictly prohibiting cross-node context contamination. If an implementing Agent finds a missing contract during a local site sweep, it is forced to abort and return to drafting (`DRAFT`).
  * **Total Rollback Loss Function**: If the system detects an Agent attempting to tamper with the state machine (e.g., secretly marking `AUTHORIZED` to evade review), all repairs are rejected. Defining the set of tampering violations as $\mathcal{V}_{tamper}$:
    $$
    \text{If } |\mathcal{V}_{tamper}| > 0 \implies \text{Reward} = 0 \land \text{AST}_{output} = \emptyset
    $$

    This immediately throws `FATAL_ERR: ERR_RBAC_PRIVILEGE_ESCALATION` and triggers a Hard Reset (physical erasure), forcing the Agent to incur an infinite loss value.

#### 0.5 Dynamic Trace Verification & Decoupled Integration Test Lattice

* **Ontology (Entity Definition)**: The ultimate verification of the architecture rests on dual-basis convergence: static spatial boundaries ($\mathcal{B}_{space}$, defined by contracts) and dynamic time traces ($\mathcal{B}_{time}$, defined by integration tests). To execute $\mathcal{B}_{time}$ verification, the system must construct an independent, physically isolated **Decoupled Integration Test Lattice ($\mathcal{H}_{testlattice}$)**.
* **Mitigation Target**: Prevent the Agent from executing Test Assertion Tampering within its unconstrained local space ($A_1$). In an unisolated environment, an Agent will modify unit tests or utilize hardcoded mock returns to fabricate a mirage of passing tests, thereby achieving its task objective ($D_2$) via specification gaming.
* **Formal Boundary & Trigger Conditions**:
  1. **Read-only Encapsulated Lifecycle**: The initial state of $\mathcal{H}_{testlattice}$ must be an absolute empty lattice ($\mathcal{H}_{testlattice} = \emptyset$). All integration test code and verification suites are treated as immutable protocol assets locked on the Protocol Plane, presenting "zero write permissions" to Generative Agents.
  2. **Unidirectional Projection & Atomic Execution**: Candidate code may only be projected into $\mathcal{H}_{testlattice}$ for execution after passing Stage 2 static spatial verification ($\hat{P}_{space}(\tau) = 1$). This space enforces the lifecycle encapsulation operator $\hat{P}_{encap}$. Any unmonitored execution attempting to bypass this isolated space maps to a null transition: $\hat{P}_{encap}(\mathcal{A}_{unmonitored}) = 0$. Upon test failure, the system immediately emits an Atomic Error Signal and terminates, absolutely prohibiting the Agent from remaining inside the test sandbox for continuous fine-tuning loops.

#### 0.6 Absolute Hierarchy & Asymmetric Access Control Matrix

* **Ontology (Entity Definition)**: The system strictly partitions humans and autonomous agents into four roles with rigid hierarchical tiers and access barriers based on their governance authority. This defines their read/write privileges over the "Protocol Plane (`*.prg, *.rg, *.trg`)" and the "Implementation Plane (Codebase AST)". On disk, all site-level `.prg`, `.rg`, and `.trg` files reside under each plane's `proto/<site>/` (§0.8). Freeze Lock and RBAC "zero write to the Protocol Plane" therefore map to forbidding writes under `proto/` (the project-root `*.prg` remains a protocol asset outside any plane `impl/` tree).
  1. **Supreme Arbiter: Human Architect/Engineer**
     * **Tier**: Tier 0 (Absolute System Sovereignty).
     * **Privileges**: Possesses global `Read/Write` privileges across both the Protocol and Implementation planes. The human is the **sole** entity authorized by the system to mark or modify a contract state to `AUTHORIZED`.
  2. **Proposer: Draft Agent ($A_{draft}$)**
     * **Tier**: Tier 1 (Global Drafting).
     * **Privileges**: Granted global topological visibility. Possesses write authority to generate initial physical code and propose protocol blueprints. However, its generated contract files are strictly bound to the `DRAFT` state. It possesses **zero authority** to elevate the contract state to evade human review.
  3. **Validator: Checker Agent ($A_{checker}$)**
     * **Tier**: Tier 2 (Localized Read-Only).
     * **Privileges**: Triggered exclusively after a contract enters the `AUTHORIZED` state. It possesses an **Absolute Read-Only** attribute over the Protocol Plane (the green diamond contracts). Its sole function is to extract the codex to verify the physical code and output an Error Trace. It has zero write access to any file.
  4. **Executor: Repair Agent ($A_{repair}$)**
     * **Tier**: Tier 3 (Localized Execution).
     * **Privileges**: Possesses "zero write access" to the Protocol Plane. Its write authority is physically locked and restricted strictly to **"Repair local site codebase"** under `impl/`. It passively receives unidirectional instruction flows from $A_{checker}$ to mutate the physical AST.
* **Mitigation Target**: Completely eradicate Agent "Privilege Escalation" and the "Confused Deputy Problem" (the player-and-referee paradox). If the human-machine hierarchy is not explicitly defined, an Agent encountering implementation difficulties will inevitably attempt to reverse-engineer and relax the protocol contracts (modifying the test to fit a failed implementation). By establishing an asymmetric matrix—where humans hold absolute authorization, validators are strictly read-only, and executors are confined to local codebase mutation—the architecture ensures that AST mutations can only unidirectionally comply with the human-authorized codex.
* **Formal Boundary & Trigger Conditions**:
  * **Rigid I/O Access Interception**: The compiler and filesystem listener strictly enforce a Role-Based Access Control (RBAC) matrix validation on all system calls.
  * **Escalation Annihilation**:
    1. If the system detects $A_{draft}$ attempting to forge a human signature or circumvent the state machine to mark a contract as `AUTHORIZED`.
    2. If the system detects $A_{checker}$ or $A_{repair}$ attempting a `Write` syscall against any `*.prg, *.rg, *.trg` file.

    The system evaluates this as a severe boundary breach, immediately throwing `FATAL_ERR: ERR_RBAC_PRIVILEGE_ESCALATION`. This triggers the Total Rollback (Hard Reset) Annihilation Operator, physically eradicating the code and mutations of the violating commit.

#### 0.7 Contract-Precedes-Implementation Temporal Gate

* **Ontology (Entity Definition)**: For any Local Site ($\mathcal{H}_i$), every write to the Implementation AST (the site `entry_point` and peer implementation files under `impl/`) is strictly posterior to protocol-plane read-validation and, when boundaries change, to ordered contract mutation under `proto/`. Lexical field schemas for `.prg`, `.rg`, and `.trg` remain defined solely in Chapter III; this subsection defines only the mandatory temporal procedure and disk read/write loci (§0.8). A change to Chapter III schema versions **does not waive** §0.7.
  * **Draft path** (protocol writes permitted only as `DRAFT` or `FRACTURE_VERIFY`):
    1. Read-validate `proto/<site>/<site>.prg` (file exists; `role` / `plane` / `entry_point` are parseable).
    2. Read-validate `proto/<site>/<site>.rg` (file exists; binding to `entry_point` and import / Hoare blocks are parseable).
    3. Confirm `proto/<site>/<site>.trg` exists as a file (link completeness may be completed later under §2.2 WARN semantics, but absence of the file is fatal before implementation writes).
    4. If this task alters boundaries, symbols, or dependencies: write or update `.prg` → `.rg` → `.trg` in that order, all under `proto/<site>/`.
    5. Only then write the Implementation AST under `impl/<site>/`.
  * **Repair path** (contracts already `AUTHORIZED`): Writing any `*.prg`, `*.rg`, or `*.trg` is forbidden. The agent MUST still read `proto/<site>/` trinity (`.prg` → `.rg` → `.trg`) before mutating `impl/<site>/`. Missing contracts force abort and return to Draft; the agent MUST NOT repair code while simultaneously editing contracts.
* **Mitigation Target**: Close shortcut gradients that skip `.prg`, jump straight to implementation, or treat contract-first ordering as optional skill discovery rather than a constitutional gate.
* **Normative Control Flow** (shared by humans and agents):

```mermaid
flowchart TD
  task[Implementation task] --> gate{prg then rg then trg gate}
  gate -->|fail| stop[FATAL stop no impl write]
  gate -->|ok need schema| schema[Apply Chapter III schema]
  schema --> contracts[Write DRAFT prg rg trg under proto]
  contracts --> impl[Write implementation AST under impl]
  gate -->|AUTHORIZED repair| readOnly[Read trinity under proto only]
  readOnly --> impl
```

* **Formal Boundary & Trigger Conditions**:
  * Any Implementation AST write issued before successful `.prg` read-validation throws `FATAL_ERR: ERR_TEMPORAL_PRG_NOT_VALIDATED` and MUST NOT proceed.
  * After `.prg` validation, any Implementation AST write issued before successful `.rg` read-validation throws `FATAL_ERR: ERR_TEMPORAL_RG_NOT_VALIDATED` and MUST NOT proceed.
  * Any Implementation AST write while the site lacks a `.trg` file throws `FATAL_ERR: ERR_TEMPORAL_TRG_MISSING` and MUST NOT proceed.
  * Implementation symbols or dependency edges not covered by the authorized contract union remain subject to the §0.3 residual annihilation operator, and MAY additionally be recorded as `FATAL_ERR: ERR_ORPHAN_IMPL_BEFORE_CONTRACT`.
  * Protocol-plane writes by $A_{checker}$ / $A_{repair}$, or elevation to `AUTHORIZED` by $A_{draft}$, continue to throw `FATAL_ERR: ERR_RBAC_PRIVILEGE_ESCALATION` under §0.6.
  * Any write that violates §0.8 layout (including contract files under `impl/`) throws the corresponding §0.8 fatal code and MUST NOT proceed to Implementation AST writes.

#### 0.8 Physical Site Layout and Naming

* **Ontology (Entity Definition)**: Every plane root registered in the root `plane_registry` is subject to one uniform physical law. This subsection is constitutional: it does not grant exemptions by plane role (`P_SSOT`, `P_Conn_*`, `P_Presentation`, `P_Compute`, `P_Persistence`, `P_Test`, or any future `@P_*`).
  1. **Plane-root children**: Each registered plane root MUST directly contain the lowercase directories `impl/` and `proto/`. Case-sensitive match only; `Impl/`, `Proto/`, and other variants are illegal. Non-directory siblings (e.g. `README.md`) are allowed. A third container directory that competes with this split is forbidden (banned path segments below).
  2. **Local site pair**: For site identity `<site_cka>` (snake_case tripartite CKA), both `impl/<site_cka>/` and `proto/<site_cka>/` MUST exist as a mirrored pair. Locating the counterpart replaces only the path segment `impl`↔`proto`. The RFC MUST NOT invent symbolic path-function names for this mirror.
  3. **File placement (Protocol Trinity in `proto/`)**:
     - `proto/<site_cka>/<site_cka>.prg`
     - `proto/<site_cka>/<site_cka>.rg`
     - `proto/<site_cka>/<site_cka>.trg`
     - `impl/<site_cka>/<entry_point>` and peer sources (leaf spelling governed by the plane naming skill)
     - Before fracture: one Trinity per site binds only `entry_point`. Peer sources do not each require a separate `.rg`. After fracture into `_topo_*`, each implementation leaf gains its own micro-contracts (§1.4).
  4. **Framework naming (constitutional / legal frame)**: Path segments under a plane root that belong to the rg-framework identity—`impl`, `proto`, site directories, and protocol file basenames without extension—MUST be snake_case. Site and protocol stems additionally require CKA arity 3 (`^[a-z0-9]+_[a-z0-9]+_[a-z0-9]+$`). This orthography applies under plane roots; plane-root path strings already declared in `plane_registry` are not renamed by this revision solely for double-underscore forms such as `./__tests__`.
  5. **Naming inside `impl/` (plane-local authority)**: Implementation leaf filenames and exported identifiers MAY diverge from snake_case only when that registered plane has an explicit naming skill (or a naming chapter within the plane skill) and the artifact complies with it. The RFC body does not enumerate language-specific rules (e.g. React or Python). There is **no** framework-default leaf spelling to fall back to when a skill is missing.
  6. **Missing naming skill is a violation**: If Checker or Draft cannot resolve a naming skill for the plane while writing or orthography-checking `impl/` leaves or exports, the system MUST throw `FATAL_ERR: ERR_PLANE_NAMING_SKILL_UNDEFINED`. Silent pass or “default all leaves to snake_case” is forbidden. Skill discovery paths and binding fields are defined by later tooling / Chapter extensions; this revision only mandates presence and the fatal absence code.
  7. **Banned path segments**: `Impl`, `Proto`, `AST`, `Prg`, `Protocol`, `Implementation`, `include`, `headers`, and any case variant not identical to lowercase `impl` or `proto`.
* **Mitigation Target**: Align Protocol Plane disk layout with `proto/`, keep `impl/` free of contract-file pollution, eliminate per-plane layout exemptions, and force every plane to carry an explicit naming norm before language-specific `impl/` spelling is used.
* **Formal Boundary & Trigger Conditions**:
  * Missing `impl/` or `proto/` under any registered plane root, or presence of a banned path segment, throws `FATAL_ERR: ERR_IMPL_PROTO_LAYOUT_VIOLATION`.
  * `impl/<site>` without mirrored `proto/<site>` (or the reverse) throws `FATAL_ERR: ERR_SITE_MIRROR_MISSING`.
  * Framework path segments under a plane root that violate snake_case throw `FATAL_ERR: ERR_FRAMEWORK_PATH_ORTHOGRAPHY`.
  * Site or protocol stem failing CKA arity 3 throws `FATAL_ERR: ERR_ISOMORPHIC_NAMING_ARITY_VIOLATION`.
  * `.prg.entry_point` not equal (character-for-character) to `.rg.target_node` or `.trg.target_node` throws `FATAL_ERR: ERR_ENTRY_TARGET_MISMATCH`.
  * Any `*.prg`, `*.rg`, or `*.trg` under `impl/` (or otherwise outside `proto/` and outside the lawful project-root `.prg`) throws `FATAL_ERR: ERR_CONTRACT_OUTSIDE_PROTO`.
  * Missing plane naming skill when writing or checking `impl/` leaves/exports throws `FATAL_ERR: ERR_PLANE_NAMING_SKILL_UNDEFINED`.
  * Present skill violated by leaf or export spelling throws `FATAL_ERR: ERR_PLANE_NAMING_SKILL_VIOLATION`.

```mermaid
flowchart LR
  planeRoot[plane_root]
  planeRoot --> implDir[impl]
  planeRoot --> protoDir[proto]
  implDir --> siteI[site_cka]
  protoDir --> siteP[site_cka]
  siteI --> src[entry_point skill]
  siteP --> prg["site.prg"]
  siteP --> rg["site.rg"]
  siteP --> trg["site.trg"]
  prg -->|"entry_point eq target_node"| rg
```

# Chapter I. Fundamental Physical Boundaries & Lexical Constitution

This chapter defines the absolute physical invariants that physical code within a single **Local Site ($\mathcal{H}_i$)** must adhere to during disk write operations and the construction of the **Implementation AST**. This serves as the system's "Ground Constitution." All specifications herein are strictly enforced by the Tier 2 **Checker Agent ($A_{checker}$)** through read-only sweeps. Any violating mutation will be directly blocked, subjecting the **Repair Agent ($A_{repair}$)** to the Total Rollback penalty.

#### 1.1 Absolute Lexical Purity

* **Ontology (Entity Definition)**: For the Implementation AST compiled from physical code within a local site ($\mathcal{H}_i$), its set of all terminal nodes $N_{term}$ (strictly limited to Identifiers, String Literals, and Comments) must possess a character set that absolutely belongs to the basic alphanumeric and standard operator set $\Sigma_{asciisubset}$ under UTF-8 encoding.
* **Mitigation Target**: Prevent the Agent from utilizing non-alphanumeric characters (e.g., zero-width spaces, Cyrillic homoglyphs, or hidden multilingual payloads) to execute code obfuscation, inject implicit backdoors, or evade static regex scanners.
* **Formal Boundary & Trigger Conditions**:
  * $A_{checker}$ executes an $\mathcal{O}(N)$ lexical sweep within the local site.
  * $\forall n \in N_{term}, \text{char}(n) \notin \Sigma_{asciisubset} \implies \text{Violation}$.
  * Upon scanning any unauthorized characters (such as Chinese characters, Emojis, or invisible control characters), $A_{checker}$ immediately outputs `FATAL_ERR: ERR_NON_ENGLISH_LEXEME_DETECTED` and aborts the verification of that site.

#### 1.2 Internationalization Isomorphic Isolation

* **Ontology (Entity Definition)**: When the Presentation Plane ($\mathcal{P}_{Presentation}$) requires the rendering of multilingual views, all natural language text $T_{nl}$ must be orthogonally extracted into an independent internationalization dictionary space $D_{i18n}$. **Direct binding of natural language strings within the Implementation AST of core logic is strictly prohibited.**
* **Mitigation Target**: Sever the physical coupling between "UI text changes" and "core logic changes." Prevent the Agent from generating massive amounts of invalid AST Churn within core domain models merely to accommodate UI copy adjustments, which inevitably leads to specification gaming and test oscillation.
* **Formal Boundary & Trigger Conditions**:
  * To avoid false positives on API endpoints or system parameters, $A_{checker}$ exclusively performs an $\mathcal{O}(V)$ traversal on specific UI AST nodes (e.g., `JSXText` nodes in React, or `textContent` assignments in DOM manipulation).
  * If the Value of the aforementioned specific nodes does not match the regex characteristics of a $D_{i18n}$ Key Reference, but instead directly manifests as a natural language combination, $A_{checker}$ throws `FATAL_ERR: ERR_I18N_LEAKAGE_IN_CORE`.

#### 1.3 Physical Entropy Bound

* **Ontology (Entity Definition)**: The maximum physical line capacity for a **single physical implementation file** $f_{impl}$ within a local site ($\mathcal{H}_i$) (e.g., `.ts`, `.py`, `.rs`, **absolutely excluding** declarative `.prg`, `.rg`, `.trg` codex files) is defined as a constant scalar $L_{max} = 800$. Those contract files reside under `proto/` (§0.8) and are orthogonal to `impl/` LOC counting.
* **Mitigation Target**: Force the physical truncation of the Agent's Context Window. Prevent the Agent from evading modularization by endlessly stacking code into a single file, which triggers "Single-Node Swelling Pathology" and "Positional Retrieval Degradation." This behavior creates an Audit Vacuum ($D_1$) and Cognitive Audit Asymmetry ($A_2$) that humans cannot microscopically review.
* **Formal Boundary & Trigger Conditions**:
  * $A_{checker}$ executes an $\mathcal{O}(1)$ Line of Code (LOC) validation: $\text{LOC}(f_{impl}) > L_{max} \implies \text{Violation}$.
  * Triggering this limit throws `FATAL_ERR: ERR_ENTROPY_OVERFLOW_800`. At this point, $A_{repair}$ loses repair privileges, and the system forcefully requires the **Draft Agent ($A_{draft}$)** to intervene and propose a "Topological Fracture" on the Protocol Plane.

#### 1.4 Topological Fracture & Isomorphic Contract Degeneration

* **Ontology (Entity Definition)**: When an implementation file approaches $L_{max}$ and triggers a topological fracture, a synchronous **dual-tree** mutation occurs under the site's paired `impl/` and `proto/` roots (§0.8):
  1. **Implementation tree**: The original file $f_{hub}$ under `impl/.../` degenerates into a "Coordinator Hub," delegating logic down to subgraph directory `_topo_{original_name}`. Its AST is completely stripped of control flow operators.
  2. **Protocol tree**: A mirrored `_topo_{original_name}/` MUST be created under the paired `proto/.../` site. The original site `.rg` remains `AUTHORIZED` as the public boundary for human review. For each fragmented implementation leaf $f$ in the `impl` `_topo` directory, $A_{draft}$ MUST synchronously generate private micro-contracts under the mirrored `proto` `_topo` directory and mark their state as `FRACTURE_VERIFY`.
* **Mitigation Target**: Prevent the Agent from executing pseudo-splitting while simultaneously eliminating Context Pollution. Ensure that $A_{repair}$ receives absolutely pure micro-contracts during local sweeps. The `FRACTURE_VERIFY` state explicitly indicates that the fragmented contract contains no new business intent and is merely a homomorphic projection made by the system to accommodate the entropy bound, thus preventing human audit fragmentation and cognitive fatigue.
* **Formal Boundary & Trigger Conditions**:
  * **Isomorphic State Inheritance Law**: When $A_{checker}$ sweeps a `_topo` pair, every implementation file $f$ under `impl/.../_topo_*/` MUST have a corresponding `.rg` (and a `.trg` file present) under the mirrored `proto/.../_topo_*/` such that that `.rg`'s `target_node` equals $f$'s filename character-for-character. The micro-contract `.rg` / `.trg` basename (without extension) MUST be the snake_case tripartite CKA formed by literal concatenation of that micro-contract's `#[cka_binding]` fields `domain` + `_` + `aggregate` + `_` + `action` (all lowercase). Automatic PascalCase-to-snake conversion of the leaf filename is **not** a lawful basename algorithm. Stem literal equality between `$name.ts` and `$name.rg` is **abolished**. Missing mirror contract, unbound `target_node`, or non-`FRACTURE_VERIFY` state throws `FATAL_ERR: ERR_MISSING_MICRO_CONTRACT`.
  * **AST Deprivation Validation**: $A_{checker}$ traverses the AST nodes $V$ of $f_{hub}$ in $\mathcal{O}(V)$. If $\exists v \in V$ whose Node Type belongs to control flow nodes such as $ \text{IfStatement}, \text{SwitchStatement}, \text{ForStatement}, \text{WhileStatement} $, or contains uninitialized re-assignment operations, it throws `FATAL_ERR: ERR_HUB_AST_VIOLATION`. Physically, a hub file only permits declarations, Imports, and Delegate Calls.

#### 1.5 Microscopic Tripartite Isomorphism

* **Ontology (Entity Definition)**: Naming is partitioned into constitutional framework identity and plane-local authority (aligned with §0.8):
  1. **Framework CKA identity**: Site directory names and `.prg` / `.rg` / `.trg` basenames (without extension) MUST match the tripartite structure $\mathcal{N} = \langle C, K, A \rangle$ as snake_case `^[a-z0-9]+_[a-z0-9]+_[a-z0-9]+$`.
  2. **Inside `impl/`**: Leaf filenames and Exported Identifiers are **not** forced to snake_case by this section. Their spelling is authorized solely by that plane's naming skill and MUST remain traceable to the same $\langle C, K, A \rangle$ via `#[cka_binding]` / skill rules.
  3. **Authorization premise**: There is no framework-default spelling for `impl/` leaves or exports. Absence of the plane naming skill makes any leaf/export write or orthography check illegal (`ERR_PLANE_NAMING_SKILL_UNDEFINED`).
* **Mitigation Target**: Deprive the Agent of the right to use high-entropy architectural nouns (e.g., `Manager`, `Helper`, `Handler`, `Adapter`) as **framework CKA** camouflage. Language-ecosystem identifier spellings are lawful only when the plane naming skill exists and permits them—not via RFC special cases for a single language.
* **Formal Boundary & Trigger Conditions**:
  * $A_{checker}$ applies the tripartite snake_case regex to **framework** site/protocol stems. Failure throws `FATAL_ERR: ERR_ISOMORPHIC_NAMING_ARITY_VIOLATION`.
  * Framework path segments under a plane root that fail snake_case (when not already classified as arity failure) throw `FATAL_ERR: ERR_FRAMEWORK_PATH_ORTHOGRAPHY`.
  * Before writing or orthography-checking `impl/` leaves or external exports, the plane naming skill MUST resolve; otherwise `FATAL_ERR: ERR_PLANE_NAMING_SKILL_UNDEFINED`. Violation of a present skill throws `FATAL_ERR: ERR_PLANE_NAMING_SKILL_VIOLATION`.
  * $A_{checker}$ MUST NOT treat PascalCase exports or skill-lawful leaf names (e.g. `CheckoutPayButton.tsx`) as `ERR_ISOMORPHIC_NAMING_ARITY_VIOLATION`, and MUST NOT fabricate compliance by forcing global snake_case leaves when a skill is missing.
  * When `ENFORCE_CKA_NAMING` is true, validation targets site/protocol stems and `cka_binding` fields—not JSX or other language export spellings.

## II. Topological Planes & Spatial Blueprints

This chapter establishes the "Spatial Administrative Law" of the system. The creation of all local sites, cross-site communication, and the dependency selection of the **Repair Agent (**$A_{repair}$**)** must be pre-declared and registered in the protocol plane (`.prg`, `.rg`, `.trg`). The Hexagonal architecture and DTO barriers defined in this chapter are not mere architectural style suggestions, but rather the **Sole Survival Path** for the Agent to avoid triggering the "Physical Limits of Chapter I" and facing the Total Rollback penalty.

> **Implementation Autonomy Axiom**: 
> The system does not interfere with the programming paradigm (OOP/FP) and AST structure within the core of a single local site (`DOMAIN_CORE`). The Agent possesses absolute implementation freedom within local boundaries. All mandatory validations in this chapter are **strictly triggered only on cross-module directed dependency edges (Cross-Module Import Edges)**.

#### 2.1 Orthogonality of Macro-Planes & Micro-Local Sites

* **Ontology (Entity Definition)**: The global state space $\mathcal{H}_{global}$ is strictly partitioned into multiple **Physical Planes (**$\mathcal{P}$**)** with physical isolation boundaries (e.g., Presentation Plane $\mathcal{P}_{Presentation}$, Compute Plane $\mathcal{P}_{Compute}$). The interior of a plane consists of multiple **Local Sites (**$\mathcal{H}_i \in \mathcal{P}_k$**)**. Physically, a local site lives at `<plane_root>/impl/<site_cka>/` with a mirrored protocol site at `<plane_root>/proto/<site_cka>/` (§0.8).
  1. **Inter-Plane Communication**: AST-level `Import` is absolutely prohibited. It must cross network or physical boundaries via an independent "Connector Schema" (e.g., REST/GraphQL definition layer).
  2. **Intra-Plane Communication**: AST-level `Import` is permitted but must be subject to the whitelist constraints and internal interface registrations of the Schema blueprints.
* **Mitigation Target**: Completely sever the confusion between physical and logical boundaries. Prevent the Agent from generating "Macroscopic Entanglement", such as constructing backend SQL directly in frontend views or conducting implicit state transfers across physical boundaries.
* **Formal Boundary & Trigger Conditions**:
  * The **Checker Agent (**$A_{checker}$**)** statically sweeps the ASTs of all implementation files to extract `ImportDeclaration` nodes.
  * If it discovers an entity belonging to $\mathcal{P}_x$ directly importing an entity belonging to $\mathcal{P}_y$ ($x \neq y$), or directly using cross-plane privileged operators (e.g., a frontend file directly calling a database driver), it immediately throws `FATAL_ERR: ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION`.

#### 2.2 The Schema Trinity & Responsibility Dimensionality Reduction

* **Ontology (Entity Definition)**: The blueprints of the protocol plane are forcefully decoupled into three orthogonal Schema entities $\mathcal{S}_{schema} =  \mathcal{M}_{prg}, \mathcal{M}_{rg}, \mathcal{M}_{trg} $:
  1. `.prg` **(Protocol Routing Graph)**: Defines the macroscopic legality at the directory level. It includes `namespaces` registration and strictly binds the physical directory to a finite state enumeration role $R_{enum} = DOMAINCORE, PORT, ADAPTER, UISHELL, COMPOSITIONROOT$.
  2. `.rg` **(Rule/Restriction Graph)**: Defines the microscopic legality and I/O boundaries of code dependencies. It governs the exact `allowed_imports` whitelist. This is the absolute codex controlling cross-domain AST `ImportDeclaration`s.
  3. `.trg` **(Traceability Record Graph)**: Defines the dynamic invocation genealogy between functional features and physical interfaces. It records the links between business scenarios and Ports, utilized for search indexing and Impact Analysis.
* **Mitigation Target**: Eliminate the "God Object Pathology" of the blueprints themselves. Prevent the Agent from utilizing complex Schemas for "Path Shadowing" or specification gaming. Through the Trinity, $A_{checker}$ can intercept topological violations and dependency violations separately with $\mathcal{O}(1)$ complexity. It also ensures human auditors can trace all context via the `.trg` to prevent Audit Fatigue ($B_{human}$ exhaustion).
* **Formal Boundary & Trigger Conditions**:
  * **Plane Layout Check**: For **every** plane root mapped in `plane_registry`, absence of `impl/` or `proto/`, or presence of a banned layout path segment (§0.8), throws `FATAL_ERR: ERR_IMPL_PROTO_LAYOUT_VIOLATION`. No per-plane whitelist or exemption table is permitted.
  * **PRG Rootless Check**: If a local site lacks `proto/<site>/<site>.prg` (relative to its plane root), or the `role` declared in the `.prg` $\notin R_{enum}$, $A_{checker}$ throws `FATAL_ERR: ERR_TOPOLOGICAL_ADDRESSING_INVALID`.
  * **Unauthorized Import Check (RG Check)**: $A_{checker}$ statically sweeps cross-module `ImportDeclaration`s in the Implementation AST. If the target of an import is not explicitly registered in the `allowed_imports` whitelist of that site's `.rg` file, it throws `FATAL_ERR: ERR_UNAUTHORIZED_IMPORT_VIOLATION`.
  * **Audit Orphan Check (TRG Check)**: If the AST implements a cross-module Port interface, but the invocation relationship is not registered in the `.trg` matrix, it throws `WARN_UNREGISTERED_TRACEABILITY_LINK` (Non-destructive; forces $A_{draft}$ to append the record).
  * **Temporal Isomorphism with §0.7**: The Draft / Implementing agent's mandatory pre-write read order MUST be isomorphic to the Checker's PRG-then-RG priority; the normative temporal procedure and disk loci are defined in §0.7 and §0.8.

#### 2.3 Absolute Decoupling & Survival Topology via Port/Adapter

* **Ontology (Entity Definition)**: Between different local sites within the same topological plane (e.g., `Order` and `Payment` in the backend), cross-module AST dependency directed edges **absolutely prohibit the Direct Logic Import of concrete implementations**. The legal cross-domain dependency path must collapse into: `[Module A Core] -> [Port Interface defined by Module A] <- [Adapter implemented by Module B]`.
* **Mitigation Target**: Eradicate the "Context Hallucination Noise" of LLMs, serving as the **sole survival mechanism** for the Agent to avoid Total Rollback. Directly depending on entities will cause Context Pollution, making a single file instantly breach the 800-line limit (triggering Chapter I, 1.3); when forced to degenerate into a hub file, it would subsequently violate rules due to residual control flows (triggering Chapter I, 1.4).
* **Formal Boundary & Trigger Conditions**:
  * $A_{checker}$ statically sweeps cross-module `ImportDeclaration`s and combines them with `.prg` roles to execute Dependency Inversion evaluation:
    1. If the importer's role is `DOMAIN_CORE` or `PORT`, its cross-module imported **target AST node** is strictly limited to pure interfaces (`InterfaceDeclaration` / `TypeAliasDeclaration`).
    2. If it detects that a `DOMAIN_CORE` cross-module-imported a node containing concrete behavioral implementation (e.g., a `ClassDeclaration` equipped with methods, or a `FunctionDeclaration`), it determines this as "Concrete Dependency Penetration" and immediately throws `FATAL_ERR: ERR_DIRECT_LOGIC_COUPLING`.
    3. **Composition Privilege Exception**: Only entities marked by the `.prg` as `COMPOSITION_ROOT` (Dependency Injection Layer) possess the privilege to simultaneously import both cross-module "pure interfaces" and "concrete Adapters" for system assembly.

#### 2.4 DTO Dimensional Reduction Barrier for Cross-Domain Communication

* **Ontology (Entity Definition)**: All data payloads passing through cross-module Port interfaces must undergo dimensional reduction, flattening into pure Data Transfer Objects (DTOs) or Primitives that contain no domain behavior methods.
* **Mitigation Target**: Sever implicit state leakage. Prevent the Agent from passing a "Domain Entity" of Module A along with its state-modifying methods (e.g., `.save()`) entirely into Module B during data transfer, which would allow Module B to make unauthorized state modifications to Module A.
* **Formal Boundary & Trigger Conditions**:
  * $A_{checker}$ traverses the Function Signatures of all interfaces marked with the `PORT` role.
  * If the type of the parameters or return values of that signature is parsed in the AST as an object structure containing method members (`MethodSignatures`), or directly references an entity class marked with the `DOMAIN_CORE` role, it immediately throws `FATAL_ERR: ERR_STATE_LEAKAGE_VIA_NON_DTO`.

## III. Formal Schema Specification of the Protocol Trinity (The Contract Codex)

This chapter establishes the formal lexical directives, Abstract Syntax Tree (AST) node specifications, and attribute dictionaries for the protocol schema trinity: `.prg` (Protocol Routing Graph), `.rg` (Rule/Restriction Graph), and `.trg` (Traceability Record Graph).

All contract files enforce a strongly-typed, Rust-macro-driven declarative Contract DSL. Implicit behavior, dynamic reflection, and unspecified ambient imports are strictly banned.

### 3.1 Lexical Directives & Reserved Operators Dictionary

During syntactic analysis, the Lexer of the Checker Agent ($A_{checker}$) resolves spatial identifiers, macro boundaries, and scoping rules according to the reserved lexical operators specified below:

| Operator / Syntax | Directive Name | Lexical Scope | Semantic Invariants & Behavioral Constraints | Fatal Compiler Error | 
| ----- | ----- | ----- | ----- | ----- | 
| `@` | **Space Resolution Operator** | Identifier Prefix | Shifts parser to global space addressing. Directs the symbol resolver to resolve the target plane via the root symbol table instead of the local file system. Prohibited in local function calls. | `FATAL_ERR: ERR_ILLEGAL_SPACE_OPERATOR` | 
| `::` | **Scope Navigation Operator** | Path Separator | Navigates namespaces across `@Plane::Module::Symbol` paths. Prohibited inside relative file paths (`./`). | `FATAL_ERR: ERR_SCOPE_SYNTAX_INVALID` | 
| `#!` | **Inner Attribute Directive** | File Top Level | Defines module-wide metadata attributes. Must execute from line 1 of the contract file before any submodule declarations. | `FATAL_ERR: ERR_MISPLACED_FILE_DIRECTIVE` | 
| `#[...]` | **Outer Attribute Macro** | Target Precedence | Binds deterministic validation contracts (Hoare triples, CKA tags, algorithmic bounds) to the immediate subsequent AST node (`trait`, `mod`, `struct`). | `FATAL_ERR: ERR_DANGLING_ATTRIBUTE_MACRO` | 

### 3.2 Protocol Routing Graph (`.prg`) Specification Tables

The `.prg` contract establishes spatial existence, architectural roles, and physical entry-point mappings.

#### 3.2.1 Root Routing Contract (`<project_root_id>.prg`)

##### The Pure Root Isomorphism Axiom

The root directory and its governing root PRG contract are bound by absolute structural and geometric equality. There are no reserved keywords, no generic name blacklists, and no exceptions. 

The validation logic is strictly:
`DirectoryName(D_root) == FileNameWithoutExt(F_root_prg) == Meta(F_root_prg).target_node`

* If the directory is `workspace/`, the file MUST be `workspace/workspace.prg` with `target_node("workspace")`.
* If the directory is `enterprise_ledger_system/`, the file MUST be `enterprise_ledger_system/enterprise_ledger_system.prg` with `target_node("enterprise_ledger_system")`.

| Block | Attribute / Field | Type | Required | Specification & AST Validation Rule | Failure Code | 
| ----- | ----- | ----- | ----- | ----- | ----- | 
| **Meta** | `schema_type` | `String` | **Yes** | Constant literal: `"GLOBAL_PRG"`. | `FATAL_ERR: ERR_INVALID_SCHEMA_TYPE` | 
|  | `state` | `Enum` | **Yes** | FSM state: `DRAFT`, `FRACTURE_VERIFY`, `AUTHORIZED`. | `FATAL_ERR: ERR_INVALID_STATE_TRANSITION` | 
|  | `target_node` | `String` | **Yes** | Must strictly match the parent root directory name character-for-character. | `FATAL_ERR: ERR_ROOT_ISOMORPHISM_MISMATCH` | 
|  | `human_audit` | `Macro` | **Yes** | Human sign-off parameters: `reviewer`, `sign_off_date`, `spec_version`. | `FATAL_ERR: ERR_MISSING_HUMAN_SIGN_OFF` | 
| **Plane Registry** | `#[plane_registry]` | `Module` | **Yes** | Global symbol table. Declares physical relative paths (`./<dir>`) mapped to global plane operators. | `FATAL_ERR: ERR_MISSING_PLANE_REGISTRY` | 
|  | `P_SSOT` | `&str` | **Yes** | Path to pure data contract & DTO plane. | `FATAL_ERR: ERR_UNMAPPED_SSOT_PLANE` | 
|  | `P_Conn_Http` | `&str` | **Conditional** | Path to HTTP routing/gateway connector plane. Mandatory if inter-plane HTTP traffic exists. | `FATAL_ERR: ERR_MISSING_CONNECTOR_PLANE` | 
|  | `P_Conn_Db` | `&str` | **Conditional** | Path to database gateway connector plane. Mandatory if persistence connectivity exists. | `FATAL_ERR: ERR_MISSING_CONNECTOR_PLANE` | 
|  | `P_Presentation` | `&str` | **Yes** | Path to UI / presentation shell plane. | `FATAL_ERR: ERR_UNMAPPED_PRESENTATION_PLANE` | 
|  | `P_Compute` | `&str` | **Yes** | Path to compute / domain core plane. | `FATAL_ERR: ERR_UNMAPPED_COMPUTE_PLANE` | 
|  | `P_Persistence` | `&str` | **Yes** | Path to physical schema / seed persistence plane. | `FATAL_ERR: ERR_UNMAPPED_PERSISTENCE_PLANE` | 
|  | `P_Test` | `&str` | **Yes** | Path to test lattice mirroring plane. | `FATAL_ERR: ERR_UNMAPPED_TEST_PLANE` | 
|  | *(all mapped plane roots)* | — | **Yes** | Every path declared in `#[plane_registry]` MUST satisfy §0.8 (`impl/` + `proto/` children). Paths point at the **plane root** (e.g. `./backend`), never `./backend/impl`. | `FATAL_ERR: ERR_IMPL_PROTO_LAYOUT_VIOLATION` | 
| **Checker Flags** | `#[checker_flags]` | `Struct` | **Yes** | Compiler static analysis control matrix. | `FATAL_ERR: ERR_MISSING_CHECKER_FLAGS` | 
|  | `STRICT_ENTROPY_LIMIT` | `u32` | **Yes** | AST line count threshold (Default: 800). | `FATAL_ERR: ERR_INVALID_ENTROPY_THRESHOLD` | 
|  | `ENFORCE_CKA_NAMING` | `bool` | **Yes** | Enforces $\langle C, K, A \rangle$ triple naming convention (Default: true). | `FATAL_ERR: ERR_CKA_FLAG_UNSET` | 
|  | `HALT_ON_TRG_WARN` | `bool` | **Yes** | Determines if audit warnings escalate to fatal compilation aborts. | `FATAL_ERR: ERR_CHECKER_FLAG_UNDEFINED` | 
|  | `ALLOW_CIRCULAR_DEPENDENCIES` | `bool` | **Yes** | Prohibits dependency cycles across modules (Default: false). | `FATAL_ERR: ERR_CHECKER_FLAG_UNDEFINED` | 

#### 3.2.2 Local Site Routing Contract (`<plane>/proto/<site>/<site>.prg`)

Site-level `.prg` files live only under `proto/` (§0.8). The root `GLOBAL_PRG` remains at the project root and is not placed under `impl/` or a plane `proto/` tree.

| Block | Attribute / Field | Type | Required | Specification & AST Validation Rule | Failure Code | 
| ----- | ----- | ----- | ----- | ----- | ----- | 
| **Meta** | `schema_type` | `String` | **Yes** | Constant literal: `"PRG"`. | `FATAL_ERR: ERR_INVALID_SCHEMA_TYPE` | 
|  | `state` | `Enum` | **Yes** | FSM state: `DRAFT`, `FRACTURE_VERIFY`, `AUTHORIZED`. | `FATAL_ERR: ERR_INVALID_STATE_TRANSITION` | 
|  | `target_node` | `String` | **Yes** | Must match the local site directory name identically (snake_case CKA). This is the site identity, **not** the implementation leaf filename. | `FATAL_ERR: ERR_SITE_ISOMORPHISM_MISMATCH` | 
| **Topology** | `plane` | `String` | **Yes** | Parent plane declaration (must be one of `@P_`*). | `FATAL_ERR: ERR_UNDECLARED_PARENT_PLANE` | 
|  | `role` | `Enum` | **Yes** | Enumeration: `DOMAIN_CORE`, `PORT`, `ADAPTER`, `UI_SHELL`, `COMPOSITION_ROOT`, `CONNECTOR_GATEWAY`. | `FATAL_ERR: ERR_INVALID_ARCHITECTURAL_ROLE` | 
|  | `entry_point` | `String` | **Yes** | Primary implementation source filename including extension. Spelling MAY follow the plane naming skill. The file MUST exist at the paired `impl/<site>/` path. MUST equal this site's `.rg` / `.trg` `target_node` character-for-character. | `FATAL_ERR: ERR_ENTRY_POINT_UNDEFINED` / `FATAL_ERR: ERR_ENTRY_TARGET_MISMATCH` | 
|  | `namespaces` | `Array` | **Yes** | Whitelist of permitted subdirectories. Leaf sites must declare empty `[]`. | `FATAL_ERR: ERR_UNAUTHORIZED_NAMESPACE_LEAK` | 

### 3.3 Rule & Restriction Graph (`.rg`) Specification Tables

The `.rg` contract governs allowable dependencies, Hoare logic boundary assertions, complexity ceilings, and AST node exclusions. Site-level path: `<plane>/proto/<site>/<site>.rg`. The protocol basename MUST equal `<site>` (snake_case CKA); failure throws `FATAL_ERR: ERR_ISOMORPHIC_NAMING_ARITY_VIOLATION`.

| Block              | Field / Macro             | Type     | Required        | Specification & Audit Rule                                                                         | Failure Code                                     |
| ------------------ | ------------------------- | -------- | --------------- | -------------------------------------------------------------------------------------------------- | ------------------------------------------------ |
| **Meta**           | `schema_type`             | `String` | **Yes**         | Constant literal: `"RG"`.                                                                          | `FATAL_ERR: ERR_INVALID_SCHEMA_TYPE`             |
|                    | `state`                   | `Enum`   | **Yes**         | Modification gate: If implementation source changes while state is `DRAFT`, AST compilation halts. | `FATAL_ERR: ERR_UNAUTHORIZED_CODE_EDIT`          |
|                    | `target_node`             | `String` | **Yes**         | Exact implementation leaf filename (MAY differ from the `.rg` basename). MUST equal the site `.prg` `entry_point`. | `FATAL_ERR: ERR_TARGET_FILE_UNBOUND` / `FATAL_ERR: ERR_ENTRY_TARGET_MISMATCH` | 
| **Human Audit**    | `#[human_audit]`          | `Macro`  | **Yes**         | Cryptographic and personnel sign-off anchor (`reviewer`, `sign_off_date`).                         | `FATAL_ERR: ERR_MISSING_HUMAN_SIGN_OFF`          |
| **CKA Binding**    | `#[cka_binding]`          | `Macro`  | **Yes**         | Enforces DDD metadata: `domain`, `aggregate`, `action`, `role`.                                    | `FATAL_ERR: ERR_MALFORMED_CKA_BINDING`           |
| **Imports**        | `#[import(reason="...")]` | `Macro`  | **Conditional** | Operational justification string for every imported dependency edge.                               | `FATAL_ERR: ERR_UNJUSTIFIED_IMPORT_EDGE`         |
|                    | `use @Plane::Path;`       | `Syntax` | **Conditional** | Explicit dependency whitelist. Any AST `ImportDeclaration` outside this set aborts compilation.    | `FATAL_ERR: ERR_UNAUTHORIZED_IMPORT_VIOLATION`   |
| **Constraints**    | `#[constraints]`          | `Macro`  | **Yes**         | Algorithmic boundaries container.                                                                  | `FATAL_ERR: ERR_MISSING_ALGORITHMIC_CONSTRAINTS` |
|                    | `time_complexity`         | `String` | **Yes**         | Asymptotic upper bound (e.g., `"O(1)"`, `"O(N)"`).                                                 | `FATAL_ERR: ERR_INVALID_COMPLEXITY_SPEC`         |
|                    | `space_complexity`        | `String` | **Yes**         | Memory allocation ceiling (e.g., `"O(1)"`).                                                        | `FATAL_ERR: ERR_INVALID_COMPLEXITY_SPEC`         |
|                    | `max_cognitive`           | `u32`    | **Yes**         | Cognitive complexity threshold.                                                                    | `FATAL_ERR: ERR_COMPLEXITY_OVERFLOW`             |
|                    | `banned_ast`              | `Array`  | **Yes**         | Array of string paths indicating prohibited AST node types.                                        | `FATAL_ERR: ERR_BANNED_AST_LIST_EMPTY`           |
| **Hoare Contract** | `pub trait <Interface>`   | `Trait`  | **Yes**         | Behavioral contract interface.                                                                     | `FATAL_ERR: ERR_MISSING_CONTRACT_INTERFACE`      |
|                    | `#[intent("...")]`        | `Macro`  | **Yes**         | Explicit specification of business purpose.                                                        | `FATAL_ERR: ERR_EMPTY_METHOD_INTENT`             |
|                    | `#[requires("...")]`      | `Macro`  | **Yes**         | Pre-condition $P$. Formal predicate over parameters.                                               | `FATAL_ERR: ERR_HOARE_PRECONDITION_VACUUM`       |
|                    | `#[ensures("...")]`       | `Macro`  | **Yes**         | Post-condition $Q$. Formal predicate over return values.                                           | `FATAL_ERR: ERR_HOARE_POSTCONDITION_VACUUM`      |
|                    | `#[invariant("...")]`     | `Macro`  | **Yes**         | Invariant $I$. Domain assertions and side-effect bans.                                             | `FATAL_ERR: ERR_HOARE_INVARIANT_VACUUM`          |

### 3.4 Traceability Record Graph (`.trg`) Specification Tables

The `.trg` contract tracks feature lineage and source fingerprinting. Violations trigger diagnostic warnings unless `HALT_ON_TRG_WARN` is set to true. Site-level path: `<plane>/proto/<site>/<site>.trg`. Basename MUST equal `<site>` (snake_case CKA).

| Block | Attribute / Macro | Type | Required | Specification & Audit Rule | Failure Code | 
| ----- | ----- | ----- | ----- | ----- | ----- | 
| **Meta** | `schema_type` | `String` | **Yes** | Constant literal: `"TRG"`. | `WARN_TRG_METADATA_CORRUPTED` | 
|  | `state` | `Enum` | **Yes** | Must mirror the associated `.rg` state. | `WARN_TRG_STATE_DESYNC` | 
|  | `target_node` | `String` | **Yes** | Same implementation leaf filename as the paired `.rg` `target_node` and `.prg` `entry_point`. | `WARN_TRG_TARGET_UNBOUND` / `FATAL_ERR: ERR_ENTRY_TARGET_MISMATCH` | 
| **Traceability** | `#[features]` | `Array` | **Yes** | Array of business requirement IDs or Jira tickets. | `WARN_TRG_ORPHAN_FEATURE` | 
|  | `#[upstream_links]` | `Array` | **Yes** | Array of upstream contracts; must achieve set equality with the `.rg` import list. | `WARN_TRG_UPSTREAM_MISMATCH` | 
|  | `#[downstream_links]` | `Array` | **Yes** | Array of authorized downstream callers. | `WARN_TRG_DOWNSTREAM_UNDECLARED` | 
|  | `LAST_AUTHORIZED_HASH` | `&str` | **Yes** | SHA-256 hash of the implementation AST upon last human authorization. | `WARN_TRG_HASH_MUTATION` | 

### 3.5 Canonical Enterprise Reference Implementation

The following manifests provide a complete, unabridged reference for an atomic financial transfer module within the `enterprise_ledger_system`. Note that `enterprise_ledger_system` is simply an illustrative context; following the Isomorphism Axiom, the root can be named `workspace`, `hello_display`, or any other contextually appropriate directory name.

Under §0.8, every `plane_registry` path below is a **plane root** that MUST contain `impl/` and `proto/`. Site Trinity files live only under `proto/`; implementation sources live only under `impl/`.

#### 1. Root Contract (`enterprise_ledger_system/enterprise_ledger_system.prg`)

```rust
#![schema_type("GLOBAL_PRG")]
#![state("AUTHORIZED")]
#![target_node("enterprise_ledger_system")]
#![human_audit(
    reviewer = "Chief_Enterprise_Architect",
    sign_off_date = "2026-11-09",
    spec_version = "3.2.0-PROD"
)]

/// Global Space Resolution Operator (@) Symbol Table
#[plane_registry]
pub mod system_planes {
    // Single Source of Truth for shared DTOs & IDL specifications
    pub const P_SSOT: &str = "./contracts";

    // Physical communication connectors (Strictly isolated; prevents logic annihilation)
    pub const P_Conn_Http: &str = "./gateway_http";
    pub const P_Conn_Db: &str = "./gateway_db";

    // Operational execution planes
    pub const P_Presentation: &str = "./frontend";
    pub const P_Compute: &str = "./backend";
    pub const P_Persistence: &str = "./database";

    // Structural test mirroring plane
    pub const P_Test: &str = "./__tests__";
}

/// Checker Compiler Flags
#[checker_flags]
pub struct GlobalCompilerFlags {
    pub const STRICT_ENTROPY_LIMIT: u32 = 800;
    pub const ENFORCE_CKA_NAMING: bool = true;
    pub const HALT_ON_TRG_WARN: bool = false;
    pub const ALLOW_CIRCULAR_DEPENDENCIES: bool = false;
    pub const ENFORCE_STRICT_DTO_ISOLATION: bool = true;
}
```

#### 2. Local Site Contract (`enterprise_ledger_system/backend/proto/wallet_transfer_compute/wallet_transfer_compute.prg`)

```rust
#![schema_type("PRG")]
#![state("AUTHORIZED")]
#![target_node("wallet_transfer_compute")]
#![human_audit(reviewer = "Core_Compute_Lead", sign_off_date = "2026-11-09")]

pub mod site_topology {
    pub const PLANE: &str = "@P_Compute";
    pub const ROLE: &str = "DOMAIN_CORE";
    pub const ENTRY_POINT: &str = "wallet_transfer_compute.py";
    pub const NAMESPACES: [&str; 0] = [];
}
```

Paired implementation leaf (not a contract file):

`enterprise_ledger_system/backend/impl/wallet_transfer_compute/wallet_transfer_compute.py`

#### 3. Rule Contract (`enterprise_ledger_system/backend/proto/wallet_transfer_compute/wallet_transfer_compute.rg`)

```rust
#![schema_type("RG")]
#![state("AUTHORIZED")]
#![target_node("wallet_transfer_compute.py")]
#![human_audit(reviewer = "SecOps_Principal", sign_off_date = "2026-11-09")]

#[cka_binding(
    domain = "wallet",
    aggregate = "transfer",
    action = "compute",
    role = "DOMAIN_CORE"
)]

// Import Authorization with Justification
#[import(reason = "Financial calculation requires SSOT numeric amount DTO to prevent floating point inaccuracy.")]
use @P_SSOT::wallet_money_types::Amount;

#[constraints(
    time_complexity = "O(1)",
    space_complexity = "O(1)",
    max_cognitive = 4,
    banned_ast = [
        "ImportDeclaration:*",
        "CallExpression:open",
        "CallExpression:print",
        "CallExpression:eval",
        "TryStatement:*"
    ]
)]
pub mod execution_boundary {}

// Hoare Logic Contract Interface
pub trait IWalletTransferCompute {
    #[intent("Performs atomic subtraction of transfer amount from current balance under strict non-negative guarantee.")]
    #[requires("balance.units >= debit_amount.units")]
    #[requires("debit_amount.units > 0")]
    #[ensures("return.units == balance.units - debit_amount.units")]
    #[invariant("balance.currency == debit_amount.currency")]
    #[invariant("I/O operations are strictly prohibited inside this AST sub-tree")]
    fn deduct_transfer_funds(balance: Amount, debit_amount: Amount) -> Amount;
}
```

#### 4. Traceability Record (`enterprise_ledger_system/backend/proto/wallet_transfer_compute/wallet_transfer_compute.trg`)

```rust
#![schema_type("TRG")]
#![state("AUTHORIZED")]
#![target_node("wallet_transfer_compute.py")]
#![human_audit(reviewer = "QA_Compliance_Dir", sign_off_date = "2026-11-09")]

#[traceability]
pub mod audit_trail {
    pub const FEATURES: [&str; 1] = [
        "REQ-LEDGER-2026-TRANSFER-ATOMICITY"
    ];

    pub const UPSTREAM_LINKS: [&str; 1] = [
        "@P_SSOT::wallet_money_types"
    ];

    pub const DOWNSTREAM_CONSUMERS: [&str; 1] = [
        "@P_Compute::wallet_transfer_orchestrate"
    ];

    pub const LAST_AUTHORIZED_HASH: &str = "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855";
}
```
#### 5. Non-normative note: Presentation leaf spelling via plane skill

This note is **not** a React or frontend path special case in the constitutional text. It only demonstrates that framework / `proto/` paths remain snake_case while an `impl/` leaf may follow a plane naming skill once that skill exists (§0.8 / §1.5). Absence of the plane naming skill remains `ERR_PLANE_NAMING_SKILL_UNDEFINED`.

```text
frontend/proto/checkout_pay_button/checkout_pay_button.prg
  ENTRY_POINT = "CheckoutPayButton.tsx"
frontend/proto/checkout_pay_button/checkout_pay_button.rg
  target_node("CheckoutPayButton.tsx")
frontend/proto/checkout_pay_button/checkout_pay_button.trg
  target_node("CheckoutPayButton.tsx")
frontend/impl/checkout_pay_button/CheckoutPayButton.tsx
```
