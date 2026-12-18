# AISE Formal Architecture Contract Standard (RFC-01)

**Version**: 1.9.0-DRAFT
**Target**: AISE Static Verification Engine, Governance Carriers, and Autonomous Agents
**Status**: DRAFT (Not yet registered to `.cursor/rules/`; `docs/rfc/v1.8/aise_rfc_1.8.md` preserved untouched as historical comparison)

---

## How to read this draft

1. **Terms** — canonical geometry (Layer 1) and control files (Layer 2).
2. **Part 1 Constitution** — `§1.0` First-Principles Core, Chapter 1.1 Tier 1 (`§1.1.*`), Chapter 1.2 Tier 2 (`§1.2.*`), Chapter 1.3 Delegation (`§1.3.*`).
3. **Part 2 Lifecycle** — sole home of who / when / order (`§2.*`).
4. **Part 3 Paradigm** — TOML v1.0 schemas, paths, counts, and fill shapes (`§3.*`).

Clause cites use **`§x.y.z` only**. **DO NOT LOAD as living law or test oracle**: `docs/rfc/v1.6/aise_rfc_1.6.md`, `docs/rfc/v1.7/aise_rfc_1.7.md`, `docs/rfc/v1.7/rules/`, `docs/rfc/v1.8/aise_rfc_1.8.md`, `docs/rfc/v1.8/aise_rfc_1.8_journey_excerpts.md`.

## Terms (canonical)

Top-down only. Field and table schemas live exclusively in Part 3 (`§3.1`, `§3.2.*`, `§3.3.0`).

**Fuzzy Terms speech (collaboration):** Do not police human speech. Only pause to ask for rephrase or explicit bind target (`.rg role` vs `[[intra_plane_edges]]` vs `[[cross_plane_connectors]]` vs `[[ssot_bindings]]` vs `[[boundary]]` vs `[[child_spaces]]`) when ambiguous wording blocks choosing a bind layer before writing contracts; clear feature prompts proceed directly to `DRAFT` census (`§2.1`). Deliberate `role = PORT|ADAPTER` is lawful. Colloquial hard-boundary | oracle | strangler | acceptance | integration (hard) binds to `[[boundary]]` / `boundary/`; unit | same-plane Cross-Port site test binds to `test/<site_rel>/`.

### Layer 1 — Geometry

| Term | Definition and constraint |
|------|---------------------------|
| SPACE | Root manifold cardinality = 1 per `repo_root`. Not named `@P_`. `[[child_spaces]]` absent => Leaf (lawful). `[[child_spaces]]` present => Branch (lawful). Contract home = `<space_root>/proto/` (root: `space_root = repo_root`; child: `space_root = spaces/<snake_id>/`). Work worlds `proto/` \| `impl/` \| `test/` materialize under ADDRESS+DUTY (§1.1.2d). Leaf may hold `[[planes]]`, CONNECTOR_PLANE, optional SSOT Plane, `[[boundary]]`. Branch registers child SPACES; Domain business sites at Branch root => forbidden. Distinct `@S_` ids do not nest as `[[subplanes]]` of each other. Every SPACE (`space_class` ∈ `{DOMAIN, CONNECTOR, SSOT}`) may host `[[planes]]`, `[[subplanes]]`, intra-SPACE CONNECTOR_PLANEs under PLANE fractal law. Expansion without a new `@S_` uses `[[planes]]` and `[[subplanes]]` only. |
| PLANE | Orthogonal partition `@P_<snake_case_id>` of SPACE (Domain Plane `H_domain^(i)`, conditional inert SSOT Plane, or 1-to-1 Connector Plane `H_conn(i<->j)`). Distinct `@P_` ids do not nest; nested folders under one `@P_` are DDD sub-regions (`[[subplanes]]`) of that same PLANE. |
| SITE | Leaf execution unit inside one PLANE (`role ∈ {DOMAIN_CORE, PORT, ADAPTER}`). Smallest addressable implementation boundary; has no `.prg` of its own. |
| CONNECTOR_PLANE | 1-to-1 in-process mediator between two Domain Planes (`SPACE_PRG [[cross_plane_connectors]]`). Stateless; DB\|Queue\|net\|disk I/O forbidden; schema projection allowed. Governed by `PLANE_PRG` fractal law. Never a 1-to-N bus; never an intra-plane `PORT`; not a SITE role. |
| CONNECTOR_SPACE | 1-to-1 SPACE-class transport mediator between two Domain SPACES (`space_class = CONNECTOR`). Cross-container\|network\|substrate; ephemeral transport state allowed; transport state ends at ACK or dead-letter; System of Record forbidden; Envelope R/W on closed vocab only; Payload serialize\|deserialize\|forward only (field arithmetic and business branches forbidden). Not a SITE role. |
| PORT | Sole intra-plane edge (`PLANE_PRG [[intra_plane_edges]]`, `edge_kind = "PORT"`) between two different SITEs in one PLANE (`SAME_PLANE_PORT`, all lawful §1.1.1 pairs including `ADAPTER -> DOMAIN_CORE`). Distinct from site `role`. |
| BOUNDARY | Hard-acceptance companion `@B_<id>` of exactly one SPACE. Cardinality = 1 per SPACE. Not SPACE, not PLANE, not CONNECTOR, not SITE role, not a `.prg` kind. Not a member of the work trinity mirror. Path `boundary/` under owning `<space_root>/` when `[[boundary]]` + duty require it. MAY host `boundary/proto/` \| `boundary/impl/` \| `boundary/test/` under ADDRESS+DUTY; those three mirror 1:1 among themselves under `boundary/` only. Sole lawful home for hard-boundary verification. FORBIDDEN: site units or work domain logic under `boundary/`; hard acceptance under `test/e2e/` or `test/_integration/`; foreign SPACE work trees under `boundary/`; requiring work `proto\|impl\|test` to mirror `boundary/<rel>` (`ERR_BOUNDARY_WORK_MIRROR`). Owning SPACE MUST NOT depend on `@B`. Declared on `SPACE_PRG [[boundary]]`. |

```text
Containment: SPACE ⊃ PLANE ⊃ SITE   (ADAPTER is a SITE role, never a Layer 1 edge)
BOUNDARY (@B) is a mandatory independent SPACE companion outside the PLANE chain.
```

### Layer 2 — Control files (TOML v1.0; work under `<space_root>/proto/`; gate under `boundary/proto/` when that world exists)

| Term | Definition and constraint |
|------|---------------------------|
| `.prg` | Census / routing contract. `prg_kind ∈ {SPACE_PRG, PLANE_PRG}`; else `FATAL_ERR: ERR_SPACE_SITE_PRG_KIND_MISMATCH`. |
| `SPACE_PRG` | Census at `<space_root>/proto/root_space_bind.prg` (cardinality = 1 per SPACE). Registers Domain/SSOT/Substrate Planes (`[[planes]]`), 1-to-1 Connector Planes (`[[cross_plane_connectors]]`), optional lightweight read-only SSOT type-reference edges (`[[ssot_bindings]]`), optional SPACE-root entry hubs (`[[root_entry_hubs]]`), mandatory hard-acceptance companion (`[[boundary]]`), and optional child SPACES (`[[child_spaces]]`, absent or `[]` => Leaf); no Sites or PORT edges. |
| `PLANE_PRG` | Isomorphic census per plane root (Domain, SSOT, or Connector) and per nested DDD `[[subplanes]]` region under `proto/`. Top `PLANE_PRG` embeds `plane_law_pack` sections 0–6; child regions inherit via `parent_cka`. Declares `[[subplanes]]`, `[[sites]]`, `[[intra_plane_edges]]` only. |
| `.rg` | Surface contract paired 1:1 per SITE (and per fracture leaf). Schema: §3.2.0. |
| `.trg` | Machine span index (12 edge keys; no `state`/`human_audit`) paired 1:1 with `.rg`. Schema: §3.3.0. |

```text
SITE has no .prg of its own; lawful SITE <=> owning PLANE_PRG [[sites]] row + paired .rg + .trg.
```

---

# Part 1. Constitution

## §1.0 First-Principles Structural Core

All Tier 1 and Tier 2 norms below derive from one autonomy principle (`0`) and four structural axioms (`1`–`4`).

0. **Lawful Autonomy (Negative-Space Freedom)**: This Constitution defines ONLY the hard boundary walls (First Principles, Tier 1/2 invariants, and Delegation Ordinance), NOT a cage or a one-shot exam. Inside those walls, DDD topology, internal algorithms, paradigms, and creative exploration are completely unconstrained. Iterate fast and refine imperfect guesses cheaply in DRAFT before handoff; compliance on the walls is enforced by independent opaque audit, where any breach triggers `FATAL_ERR` / rollback.
1. **Spatial Regularization (`R_A`)**: Under an unbounded action space (`A_1`), human cognitive bandwidth asymmetry (`A_2`), and shortcut gradient (`A_3`), unconstrained trajectories converge toward specification gaming (`P(Shortcut) -> 1`). Architecture physically splits the repository into human-audited `O(n)` protocol contracts (`proto/`) and agent-generated `O(LOC)` implementation (`impl/`).
2. **Global Tensor Factorization (Macroscopic Orthogonality)**:
   ```text
   H_global = (tensor_prod_{i in V_domain} H_domain^(i))  tensor  (tensor_prod_{(i,j) in E_conn} H_conn(i<->j))
   ```
   Domain Planes are mutually orthogonal (`direct_ast_import` forbidden). Every behavioral/protocol cross-plane boundary (`Domain <-> Domain`) is mediated by a dedicated 1-to-1 CONNECTOR_PLANE (`H_conn(i<->j)`) under `PLANE_PRG` fractal governance. Every behavioral/protocol cross-SPACE boundary (`Domain SPACE <-> Domain SPACE`) is mediated by a dedicated 1-to-1 CONNECTOR_SPACE under opacity + TTL + closed Envelope (§1.1.2e). Because an inert SSOT Plane (`plane_class = "SSOT"`, §3.2.4) carries zero runtime state and zero executable behavior (`S = 0`), Domain and Connector Planes MAY reference its pure types read-only via lightweight directed `SPACE_PRG [[ssot_bindings]]` edges without minting physical Connector Planes. SSOT SPACE (when required) is a DAG sink for child Domain SPACES (§1.2.8).
3. **Work Trinity Isomorphism & Boundary Independence**: Under each `<space_root>/`, work worlds are `proto/` | `impl/` | `test/`. For every registered work relative path `<rel>` under work `proto/`, `impl/<rel>` and `test/<rel>` are required (1:1); missing counterpart => `FATAL_ERR: ERR_SITE_MIRROR_MISSING`. Work trinity mirror does not apply to `boundary/`. `boundary/` materializes under ADDRESS+DUTY independently (§1.1.2d). Inside any plane, arbitrary DDD `[[subplanes]]` depth is lawful under the work mirror invariant.
4. **Fractal Area-Law Truncation & Asymmetric Cascade**: Inside every plane (Domain or Connector), `PORT` caps intra-plane bond entropy (`S(e_ij) <= ln chi_max`, DTO barrier), `L_max = 800` caps site volume (`dim(H_i) <= d_max`), and verification cascades asymmetrically: `DRAFT` (global proposal) -> `TIER_0_HUMAN` freeze (`AUTHORIZED`, `delta(proto/) == 0`) -> independent post-freeze audit -> dynamic hard acceptance (`boundary/`).

## Chapter 1.1. Tier 1 Supreme Invariants

### §1.1.0 Precedence, Non-Derogation, and Sovereignty [P.0, I-A]

```text
HIERARCHY (MOUNT & PRECEDENCE):
  Every normative instrument mounts on one node: SPACE | PLANE | SITE
    SPACE: constitution texts, SPACE_PRG | PLANE: PLANE_PRG, plane_law_pack | SITE: .rg, .trg
    AUX (unregistered remarks) loses to every mounted instrument; outside Terms Layer 2 => ERR_LAW_MOUNT_INVALID
  Cross-node (SPACE ⊃ PLANE ⊃ SITE): ancestor always outranks descendant; sibling PLANEs are orthogonal (never rank-compared)

NON_DEROGATION:
  Any lower-ranking contract or implementation weakening, bypassing, or contradicting higher-ranking axioms
    => FATAL_ERR: ERR_SUPREME_INVARIANT_DEROGATION => TOTAL_ROLLBACK

SOVEREIGNTY:
  ONLY TIER_0_HUMAN may amend SPACE-mounted constitutional texts or adjudicate same-node conflicts
    => else FATAL_ERR: ERR_RBAC_PRIVILEGE_ESCALATION => TOTAL_ROLLBACK
```

### §1.1.1 Intra-Plane Port Law [0.1, 2.3]

```text
EDGE(A, B) where plane(A) == plane(B) and site(A) != site(B):
  MUST match BOTH:
    (1) owning PLANE_PRG [[intra_plane_edges]] row (edge_kind = "PORT"), AND
    (2) site A .rg [[allowed_imports]] row (source_kind = "SAME_PLANE_PORT")
  bypass => FATAL_ERR: ERR_MICRO_ENTANGLEMENT_VIOLATION | ERR_UNAUTHORIZED_IMPORT_VIOLATION

  role(A) in {DOMAIN_CORE, PORT}:
    target_ast(B) in {PURE_INTERFACE, TYPE_ALIAS}
    target_ast(B) in {CONCRETE_CLASS, CONCRETE_FN} => FATAL_ERR: ERR_DIRECT_LOGIC_COUPLING

  role(A) == ADAPTER:
    MAY import target_ast(B) in {PURE_INTERFACE, TYPE_ALIAS, CONCRETE_CLASS, CONCRETE_FN}
      ONLY for public symbols registered on site B .rg [[interfaces]] (§1.1.5)
    unregistered/private symbol or missing edge/whitelist => ERR_UNAUTHORIZED_IMPORT_VIOLATION | ERR_MICRO_ENTANGLEMENT_VIOLATION

SCOPE: checks fire only on cross-site directed edges (intra-site freedom: §1.0 axiom 0).
```

### §1.1.2 Inter-Plane Orthogonality, 1-to-1 Connector Planes & Read-Only SSOT Bindings [2.1]

```text
EDGE(A, B) where plane(A) != plane(B):
  Case A — Domain <-> Domain (behavioral / protocol communication):
    direct_ast_import(Domain_X, Domain_Y) => FATAL_ERR: ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION
    MUST route through one registered 1-to-1 Connector Plane H_conn(X<->Y)
      declared on SPACE_PRG [[cross_plane_connectors]] with its own PLANE_PRG (prg_path)
    Connector Plane H_conn(X<->Y):
      - governed by the exact same PLANE_PRG + proto/impl/test + §1.1.1 fractal law
      - mediates ONLY protocol, wire/ABI schema, transport, or DTO projection between X and Y
      - MUST NOT host domain business logic or bridge >2 planes (no shared bus)
    consumer site .rg declares source_kind = "CROSS_PLANE_CONNECTOR" + bond_id = connector_id (§3.2.0)

  Case B — Domain/Connector -> @P_ssot (read-only inert type reference):
    MAY reference inert types (PURE_DTO | ENUM | TYPE_ALIAS | OPAQUE_HANDLE | DESCRIPTOR; §3.2.4)
      directly via one registered directed edge on SPACE_PRG [[ssot_bindings]]
      (zero physical Connector Plane directory; zero PLANE_PRG for the binding)
    from_plane MUST be plane_class in {"DOMAIN", "CONNECTOR"}; @P_ssot MUST NEVER be from_plane (strict DAG sink)
    to_ssot_plane MUST be registered in SPACE_PRG [[planes]] with PLANE_PRG plane_class == "SSOT"
      unregistered edge | non-SSOT target => FATAL_ERR: ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION
    consumer site .rg declares source_kind = "SSOT_TYPE_REF" + bond_id = binding_id (§3.2.0)

  Case C — Domain SPACE <-> Domain SPACE (behavioral / protocol communication):
    direct_ast_import(Domain_SPACE_X, Domain_SPACE_Y) => FATAL_ERR: ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION
    MUST route through one registered 1-to-1 CONNECTOR_SPACE
      declared on parent SPACE_PRG [[child_spaces]] with space_class = "CONNECTOR"
    CONNECTOR_PLANE forbidden for that edge; shared bus forbidden
    consumer site .rg declares source_kind = "CROSS_SPACE_CONNECTOR" + bond_id = CONNECTOR_SPACE id (§3.2.0)
```

### §1.1.2c Boundary Verify [2.1]

```text
EDGE gate under @B -> owning SPACE public surface (BOUNDARY_VERIFY):
  MAY assert on public outputs; gate contracts live under boundary/proto/ when that world exists.
  Owning SPACE MUST NOT depend on @B => FATAL_ERR: ERR_WORK_DEPENDS_ON_BOUNDARY
  declare(@B) as CONNECTOR | PLANE | SITE role | .prg kind => FATAL_ERR: ERR_BOUNDARY_CONNECTOR_CONFLATION
  require work proto|impl|test to mirror boundary/<rel> => FATAL_ERR: ERR_BOUNDARY_WORK_MIRROR
```

### §1.1.2d World Materialization [0.8, 2.2]

```text
A world path under a SPACE may exist only if BOTH hold:
  (1) ADDRESS: census supplies the address
      ([[planes]] | [[sites]] | [[child_spaces]] | [[boundary]] | hub row as admitted)
  (2) DUTY: SPACE class / handoff duty requires an inhabitant of that world
Path without census address => FATAL_ERR: ERR_PATH_WITHOUT_CENSUS
Census address + duty requiring inhabitant, path missing at handoff
  => FATAL_ERR: ERR_CENSUS_PATH_MISSING
Empty world directory with no lawful inhabitant => FATAL_ERR: ERR_EMPTY_WORLD
[[boundary]] absent => boundary/ path forbidden
[[boundary]] present + duty => boundary/ required at handoff
```

### §1.1.2e Dual Connector Scale [2.1]

```text
CONNECTOR_PLANE:
  in-process; stateless; DB|Queue|net|disk I/O forbidden; schema projection allowed
CONNECTOR_SPACE:
  cross-container|network|substrate; ephemeral transport state allowed;
  transport state ends at ACK or dead-letter; System of Record forbidden;
  Envelope R/W on closed vocab only
    (trace_id, auth_token, retry_count, routing_key, status, deadline, idempotency_key;
     other Envelope keys forbidden unless Tier-0 registers an extension);
  Payload: serialize|deserialize|forward only; field arithmetic and business branches forbidden
Domain Plane <-> Domain Plane in one SPACE => CONNECTOR_PLANE required; CONNECTOR_SPACE forbidden for that edge
Domain SPACE <-> Domain SPACE => CONNECTOR_SPACE required (1-to-1); CONNECTOR_PLANE forbidden for that edge
Scale mix => FATAL_ERR: ERR_CONNECTOR_SCALE_CONFLATION
CONNECTOR_PLANE state or forbidden I/O => FATAL_ERR: ERR_CONNECTOR_PLANE_STATEFUL
CONNECTOR_SPACE payload field arith/business branch => FATAL_ERR: ERR_CONNECTOR_SPACE_PAYLOAD_MUTATION
CONNECTOR_SPACE business SoR => FATAL_ERR: ERR_CONNECTOR_SPACE_SOR
transport state past ACK/dead-letter => FATAL_ERR: ERR_CONNECTOR_TTL_VIOLATION
Envelope key outside closed vocab => FATAL_ERR: ERR_CONNECTOR_ENVELOPE_VOCAB
```

### §1.1.3 Connector Is Not Port or Adapter [2.1, 2.3, II-A]

```text
bridge(plane_X, plane_Y) via intra-plane role in {PORT, ADAPTER} => FATAL_ERR: ERR_CONNECTOR_PORT_CONFLATION
declare(inter_plane_connector) as a SITE role or PLANE_PRG edge_kind => FATAL_ERR: ERR_CONNECTOR_PORT_CONFLATION
declare(CONNECTOR_PLANE) as CONNECTOR_SPACE or reverse => FATAL_ERR: ERR_CONNECTOR_SCALE_CONFLATION
```

### §1.1.4 DTO Barrier on Intra-Plane Ports [2.4]

```text
forall sig in signatures(role == PORT):
  param_type(sig) | return_type(sig) in {PURE_DTO, PRIMITIVE, OPAQUE_HANDLE}
  has_methods(type) | refs_domain_core(type) => FATAL_ERR: ERR_STATE_LEAKAGE_VIA_NON_DTO
OPAQUE_HANDLE = method-free value identifying an object owned by one site (lifetime, if needed: plane-local .rg extension).
```

### §1.1.5 Protocol Anchor and Residual Annihilation [0.3]

```text
Every impl file is governed by the contract union: owning PLANE_PRG [[sites]] row + paired .rg + paired .trg (+ ancestor .prg).
A_residual := A_impl \ A_contract(union); A_residual != EMPTY => ANNIHILATE(A_residual -> EMPTY) (physical unlink).
```

### §1.1.6 Authorization FSM [0.4]

```text
STATE S in {DRAFT, FRACTURE_VERIFY, AUTHORIZED}; S == AUTHORIZED => delta(proto/) == 0.
A_draft proposes only DRAFT | FRACTURE_VERIFY; any agent setting S := AUTHORIZED => ERR_RBAC_PRIVILEGE_ESCALATION => TOTAL_ROLLBACK.
Once AUTHORIZED, proto/ is frozen under independent post-freeze audit; missing contract => abort / return to DRAFT.
```

### §1.1.7 RBAC Matrix [0.6]

```text
TIER_0_HUMAN      : R/W(proto/), R/W(impl/), R/W(test/), R/W(boundary/), SET_STATE(AUTHORIZED)
A_draft           : R/W(proto/ only while S in {DRAFT, FRACTURE_VERIFY}), R/W(impl/), R/W(test/), R/W(boundary/ while DRAFT window), SET_STATE(AUTHORIZED) = FORBIDDEN
Post-freeze audit : READ_ONLY on AUTHORIZED contracts and impl/; enforces FATAL_ERR / TOTAL_ROLLBACK
unauthorized_write(proto/) | forge_state(AUTHORIZED) => FATAL_ERR: ERR_RBAC_PRIVILEGE_ESCALATION => TOTAL_ROLLBACK
```

### §1.1.8 Temporal Gate [0.7]

```text
PRECONDITION(write impl/<rel>/* or test/<rel>/*):
  1. valid_read(owning PLANE_PRG) and site row present in [[sites]] else ERR_TEMPORAL_PRG_NOT_VALIDATED
  2. valid_read(paired .rg under proto/)                            else ERR_TEMPORAL_RG_NOT_VALIDATED
  3. exists(paired .trg under proto/)                               else ERR_TEMPORAL_TRG_MISSING
boundary_changed(A_draft) => census DRAFT on PLANE_PRG BEFORE .rg -> .trg BEFORE impl/test (Part 2).
symbol/edge outside contract union => §1.1.5 and MAY record ERR_ORPHAN_IMPL_BEFORE_CONTRACT.
Any non-Tier-0 actor writing frozen AUTHORIZED .prg | .rg | .trg => ERR_RBAC_PRIVILEGE_ESCALATION.
```

## Chapter 1.2. Tier 2 Constitutional Norms

Required in every conforming system. Open-world plane registration (§1.2.0); closed contract enums stay closed; cannot derogate Tier 1.

### § 1.2.0 Open-World Plane Registry Model [II-A, 0.2]

```text
Exactly one root SPACE per repo_root. [[child_spaces]] absent => Leaf (lawful). [[child_spaces]] present => Branch (lawful).
MAY register any finite set of orthogonal Domain Planes and 1-to-1 CONNECTOR_PLANEs (§1.2.8).
Branch MAY register child SPACES (space_class in {DOMAIN, CONNECTOR, SSOT}) under [[child_spaces]].
Rejecting a registered @P_<plane_id>, PLANE_PRG, CONNECTOR_PLANE, or child SPACE for absence from any historical catalog => FORBIDDEN.
Unregistered plane | missing 1-to-1 connector | unregistered child path | unratified extension
  => FATAL_ERR: ERR_EXTENSION_UNREGISTERED_PLANE | ERR_EXTENSION_MISSING_CONNECTOR
     | ERR_SPACE_CHILD_UNREGISTERED | ERR_EXTENSION_UNAUTHORIZED_BY_TIER0
```

### § 1.2.1 Two .prg Node Kinds [II-A, IV-A]

```text
prg_kind ∈ {SPACE_PRG, PLANE_PRG}; outside => FATAL_ERR: ERR_SPACE_SITE_PRG_KIND_MISMATCH
SPACE_PRG (1 per SPACE): <space_root>/proto/root_space_bind.prg
  (root: space_root = repo_root; child: space_root = spaces/<snake_id>/);
  declares [[planes]], [[cross_plane_connectors]], optional [[ssot_bindings]],
  optional [[root_entry_hubs]], mandatory [[boundary]], optional [[child_spaces]] (absent or [] => Leaf).
PLANE_PRG (1 per plane root & per nested DDD [[subplanes]] region): binds plane_law_pack sections 0-6 at plane root
  (child regions inherit via parent_cka); declares [[subplanes]], [[sites]], [[intra_plane_edges]] (edge_kind = "PORT") only.
  NEVER declares cross-plane connectors (ERR_CONNECTOR_PORT_CONFLATION).
SITE (not a .prg kind): impl leaf + paired .rg + .trg governed by owning PLANE_PRG [[sites]] row.
```

### § 1.2.2 Work Root Worlds, Boundary Independence & Path Isomorphism [0.8, 2.2, 0.5]

All TOML path strings use full `repo_root_relative_path` (`/` separator, no leading `/`, no `../`; §3.1).

```text
WORK WORLDS AT <space_root>/ (materialize under ADDRESS+DUTY; §1.1.2d):
  proto/     -- work protocol (work .prg, .rg, .trg; delta(work proto/) == 0 when AUTHORIZED)
  impl/      -- work implementation (ZERO work .prg/.rg/.trg)
  test/      -- work site unit-test lattice only (1:1 site mirrors; ZERO .prg/.rg/.trg)
BOUNDARY (independent of work trinity; §1.1.2d / §1.0 axiom 3):
  boundary/  -- @B when [[boundary]] + duty require it; MAY host boundary/proto|impl|test
               (those three mirror 1:1 under boundary/ only)
  competing code roots (src/include/headers) => FATAL_ERR: ERR_IMPL_PROTO_LAYOUT_VIOLATION
  test/e2e/ | test/_integration/ as lawful home => FATAL_ERR: ERR_LEGACY_GLOBAL_E2E_FORBIDDEN
  work *.prg | *.rg | *.trg outside that SPACE work proto/ => FATAL_ERR: ERR_CONTRACT_OUTSIDE_PROTO
  boundary gate .rg/.trg under boundary/proto/ only when that world exists
    (else ERR_BOUNDARY_CONTRACT_HOME); loose .rg/.trg at boundary/ root FORBIDDEN
  path without census => ERR_PATH_WITHOUT_CENSUS
  empty world with no lawful inhabitant => ERR_EMPTY_WORLD
  requiring work trinity to mirror boundary/<rel> => ERR_BOUNDARY_WORK_MIRROR

CHILD SPACE DISK (Branch only):
  spaces/<snake_id>/ = child space_root; worlds under it materialize under ADDRESS+DUTY only
  child path without [[child_spaces]] row => ERR_SPACE_CHILD_UNREGISTERED

ROOT ENTRY HUBS (FRACTAL HUB DELEGATION; OPTIONAL):
  Mandatory POSIX/toolchain/CI root files at <repo_root>/ (outside materialized work/boundary worlds, spaces/, VCS/IDE dotdirs)
    MUST be registered on SPACE_PRG [[root_entry_hubs]] (unregistered wild root file => §1.1.5 annihilation / ERR_IMPL_PROTO_LAYOUT_VIOLATION).
  DELEGATE_HUB (e.g. CMakeLists.txt, Makefile, docker-compose.yml, .github/workflows/*): thin declaration + 1-way
    downward delegation ONLY into impl/<target_plane>/; inline logic/control-flow => FATAL_ERR: ERR_HUB_AST_VIOLATION (§1.2.6).
  INERT_META (e.g. .gitignore, README.md, LICENSE): target_plane = "NONE"; strictly non-executable metadata.
  STRICT 1-WAY DAG: <repo_root>/<hub> -> impl/<target_plane>/; impl/ and test/ MUST NEVER import/reference root hubs.

WORK TRINITY ISOMORPHISM (ARBITRARY DDD DEPTH ALLOWED; work worlds only):
  Arbitrary nested DDD [[subplanes]] depth is lawful (§1.0 axiom 0); SOLE WORK STRUCTURAL INVARIANT: every registered
    region or site relative path <rel> under work proto/ mirrors 1:1 to impl/<rel> and test/<rel>
    (missing counterpart mirror => FATAL_ERR: ERR_SITE_MIRROR_MISSING).
  boundary/ excluded from this isomorphism.
  TRINITY ALIGNMENT: .rg.target_node == census impl_file (else ERR_ENTRY_TARGET_MISMATCH);
    .rg.role == census role (else ERR_SITE_ROLE_CENSUS_MISMATCH);
    .rg.cka_binding == census cka_binding (else ERR_SITE_CKA_CENSUS_MISMATCH).

CANONICAL DISK EXPANSION TREE (when worlds materialized):
  <repo_root>/                                                 # root space_root
    <root_entry_hub>                                           # optional [[root_entry_hubs]]
    proto/                                                     # work proto when materialized
      root_space_bind.prg                                      # SPACE_PRG (+ [[child_spaces]] when Branch)
      <plane_dir>/...                                          # Domain or SSOT Plane
      connectors/<conn_id>/...                                 # CONNECTOR_PLANE
    impl/...                                                   # work impl when materialized
    test/...                                                   # work site units when materialized
    boundary/...                                               # @B when ADDRESS+DUTY require
    spaces/<snake_id>/                                         # child space_root when Branch
      proto|impl|test|boundary/...                             # per ADDRESS+DUTY only

UNIT TEST RIGHTS & FAILURE SEMANTICS:
  A_draft while state in {DRAFT, FRACTURE_VERIFY} (after §1.1.8) MAY R/W and run test/ unit tests (READ_ONLY wrt proto/).
  DRAFT test_fail feeds §2.1 DRAFT iteration loop (not whole-repo ATOMIC_HALT).
  Optional post-freeze acceptance gate (after independent audit PASS) MUST NOT revoke DRAFT test/ rights.
  Pure-type, pure-interface, or declarative sites (e.g. SSOT, pure PORT) keep strict 1:1:1 test/<rel>/ symmetry:
    MAY hold a placeholder test explicitly marked DUMMY with a candid ASCII note/vent on why no real test applies
    (never a bypass for executable DOMAIN_CORE or ADAPTER logic).
```

### §1.2.3 Framework Path Orthography vs impl/ Spelling [0.8, 1.5]

```text
FRAMEWORK STEMS (site dirs, protocol basenames without extension):
  MUST be 3-segment snake_case ^[a-z0-9]+_[a-z0-9]+_[a-z0-9]+$ (domain_aggregate_action from cka_binding)
  arity fail => ERR_ISOMORPHIC_NAMING_ARITY_VIOLATION; other snake_case fail => ERR_FRAMEWORK_PATH_ORTHOGRAPHY
  BANNED CKA camouflage stems: manager, helper, handler, adapter, port, core, root, broker, service, util
  EXEMPT: sole SPACE_PRG proto/root_space_bind.prg and its anchor root.space.bind (§3.1)
IMPL LEAVES & EXPORTS: governed ONLY by plane_law_pack section 1 naming_law
  missing => ERR_PLANE_NAMING_SKILL_UNDEFINED; violated => ERR_PLANE_NAMING_SKILL_VIOLATION
```

### §1.2.4 Lexical Purity [1.1]

Every `Identifier`, `StringLiteral`, and `Comment` in an `impl/` AST MUST be ASCII (`0x20-0x7E`, newline, tab); else `FATAL_ERR: ERR_NON_ENGLISH_LEXEME_DETECTED` (registered non-code static data/locale assets under `naming_law.host_manifests` are non-AST UTF-8 data, exempt from ASCII AST scan).

### §1.2.5 Entropy Bound [1.3]

`L_max := 800` LOC per `impl/` file (`proto/` excluded). `LOC > L_max => FATAL_ERR: ERR_ENTROPY_OVERFLOW_800` (`A_draft` MUST propose topological fracture under §1.2.6).

### §1.2.6 Topological Fracture [1.4]

```text
Near L_max: impl hub holds ONLY declarations, imports, and delegate calls
  (hub If | Switch | For | While | uninitialized reassignment => FATAL_ERR: ERR_HUB_AST_VIOLATION).
Delegated leaves live under impl/<rel>/_topo_*/ mirrored 1:1 by proto/<rel>/_topo_*/ (0 .prg).
Original site .rg stays public boundary; each leaf gets micro .rg (state = "FRACTURE_VERIFY",
  basename = domain_aggregate_action, target_node == leaf filename) + paired micro .trg (no state).
Missing mirror | unbound target_node | state mismatch => FATAL_ERR: ERR_MISSING_MICRO_CONTRACT.
```

### §1.2.7 Schema Trinity & Closed Site Roles [2.2]

```text
Site trinity = owning PLANE_PRG [[sites]] row + paired .rg + paired .trg.
Closed 3-value role enum: role ∈ {DOMAIN_CORE, PORT, ADAPTER}; outside or absent from census
  => FATAL_ERR: ERR_TOPOLOGICAL_ADDRESSING_INVALID.
  (role semantics & import rules: §1.1.1 / §1.1.4; plane_law_pack MAY forbid a subset, NEVER add a 4th role or connector.)
Undeclared cross-site import => ERR_UNAUTHORIZED_IMPORT_VIOLATION; .trg edge with bond_id = "UNDECLARED" => independent audit rejects (FATAL_ERR).
```

### § 1.2.8 Plane Admission, Connector Scales, SSOT, Child SPACE, and Naming [II-A, 0.2, 0.8]

```text
DOMAIN PLANE ADMISSION:
  Register a Domain Plane @P_<plane_id> under SPACE_PRG [[planes]] for each distinct domain responsibility,
    state owner, or execution substrate. Empty planes (no sites and no subplanes) are illegal at handoff / AUTHORIZED
    => FATAL_ERR: ERR_SPACE_ADMISSION_VIOLATION.

CONNECTOR_PLANE ADMISSION:
  Every communicating pair of distinct Domain Planes (@P_X, @P_Y) is mediated by a dedicated 1-to-1 CONNECTOR_PLANE
    registered on SPACE_PRG [[cross_plane_connectors]] (with prg_path under work proto/connectors/<conn_id>/).
  Shared multi-plane buses or CONNECTOR_PLANE used as CONNECTOR_SPACE => FATAL_ERR: ERR_SPACE_ADMISSION_VIOLATION
    | ERR_CONNECTOR_SCALE_CONFLATION.

CONNECTOR_SPACE ADMISSION:
  Every communicating pair of distinct Domain SPACES is mediated by a dedicated 1-to-1 CONNECTOR_SPACE
    registered on parent [[child_spaces]] with space_class = "CONNECTOR".
  Shared multi-SPACE bus or CONNECTOR_SPACE used as CONNECTOR_PLANE => FATAL_ERR: ERR_SPACE_ADMISSION_VIOLATION
    | ERR_CONNECTOR_SCALE_CONFLATION.
  CONNECTOR_SPACE without transport sites at AUTHORIZED => FATAL_ERR: ERR_SPACE_ADMISSION_VIOLATION.

CHILD SPACE ADMISSION:
  [[child_spaces]] rows: space_id (@S_<snake>), space_class in {DOMAIN, CONNECTOR, SSOT}, space_path, prg_path, intent.
  Empty child Domain SPACE at handoff / AUTHORIZED => FATAL_ERR: ERR_SPACE_ADMISSION_VIOLATION.
  Domain business sites at Branch root => FATAL_ERR: ERR_BRANCH_DOMAIN_SITE_AT_ROOT.

REQUIRED SSOT PLANE:
  Required iff >= 2 planes in one SPACE share inert DTOs (missing => FATAL_ERR: ERR_UNMAPPED_SSOT_PLANE).
  Obeys §3.2.4 inert axiom (default role = "PORT", PURE, no runtime state).
  SSOT READ-ONLY BINDING: Domain and Connector planes reference @P_ssot via SPACE_PRG [[ssot_bindings]]
    (zero Connector Plane directory/PLANE_PRG; @P_ssot is a strict DAG sink).

REQUIRED SSOT SPACE:
  Required iff Branch has >= 2 child Domain SPACES that share inert types
    (missing => FATAL_ERR: ERR_UNMAPPED_SSOT_SPACE).
  At most one SSOT SPACE per Branch. S = 0; never from_space; read-only bind.
  SSOT SPACE is not a CONNECTOR_SPACE. Not inert => FATAL_ERR: ERR_SSOT_SPACE_NOT_INERT.
  SSOT SPACE may be types-only (empty of Domain business sites).

PLANE NAMING:
  @P_<ascii_snake_case_id>, unique in SPACE, MUST NOT encode a technology name => ERR_FRAMEWORK_PATH_ORTHOGRAPHY.

SPACE NAMING:
  @S_<ascii_snake_case_id>, unique under parent census, MUST NOT encode a technology name
    => ERR_FRAMEWORK_PATH_ORTHOGRAPHY.
```


## Chapter 1.3. Delegation Ordinance

Core / Profile principles for specializing `.prg`, `.rg`, and `.trg` per plane. Full schemas: Part 3 (`§3.0.0`, `§3.1`, `§3.2.0`, `§3.3.0`).

### §1.3.0 Fixed Syntax Axiom [IV-B]

`Sigma_syntax` is the single contract grammar for `.prg`, `.rg`, `.trg`. Unregistered directive/key => `FATAL_ERR: ERR_UNREGISTERED_CONTRACT_SYNTAX`.

### §1.3.1 Universal Core (Non-Waivable) [IV-B, 0.7, 0.8]

Universal Core tables/keys (`.prg` §3.1, `.rg` §3.2.0, `.trg` §3.3.0 + pair scan §3.0.1) MUST NOT be omitted or weakened by any plane profile; violation => `FATAL_ERR: ERR_PROFILE_WAIVES_CORE_SYNTAX`.

### §1.3.2 Profile-Selectable Directives [IV-B, section 0]

Top `PLANE_PRG` embeds section 0 `contract_syntax_profile` (`core_non_derogation = true`, `prg_profile`, `rg_profile` + embedded `rg_vocabulary`, `trg_profile` + embedded `trg_vocabulary`; MUST NOT add a 13th `.trg` edge key or a 4th site role). Missing section 0 => `FATAL_ERR: ERR_PLANE_SYNTAX_PROFILE_UNDEFINED`.

### §1.3.3 Plane Law Pack Completeness [IV-C]

Every top `PLANE_PRG` (Domain, SSOT, or Connector) MUST cover required sections 0–6 (§3.0.0); nested `[[subplanes]]` inherit via `parent_cka`. Incomplete pack => `FATAL_ERR: ERR_INCOMPLETE_DOMAIN_LAW_SKILL` and blocks `impl/` writes (`ERR_UNBOUND_PLANE_LAW_SKILL`).

---

# Part 2. Enforcement & Due Process Code (sole process home)

Sole normative procedure chain (who / when / order). State / RBAC / temporal gate definitions: §1.1.6–§1.1.8. 3-Mirror / `test/` rights: §1.2.2. Part 3 states attributes/schemas only and MUST NOT redefine workflow order.

## §2.1 Proposal Due Process (`A_draft`)

**Bootstrap order (SPACE -> Planes -> Sites):**
```text
1. Census-first: mint SPACE_PRG at <space_root>/proto/root_space_bind.prg with [[boundary]] (and [[child_spaces]] when Branch).
   Materialize work proto|impl|test and boundary/ only under ADDRESS+DUTY (§1.1.2d / §1.2.2 / §3.1).
   Work <rel> mirror when work proto inhabitant exists. Branch: [[child_spaces]] before child disk paths.
2. Register Domain/SSOT Planes in [[planes]]; mint each top PLANE_PRG under work proto/<plane_dir>/ with required sections 0-6
   (plane_law_pack: in-file TOML tables on the top PLANE_PRG, not a 4th file kind; nested [[subplanes]] inherit via parent_cka).
3. Register physical 1-to-1 CONNECTOR_PLANEs in [[cross_plane_connectors]] (with top PLANE_PRG sections 0-6)
   and optional read-only SSOT type-reference edges in [[ssot_bindings]] (§1.1.2 / §1.2.8).
4. Under each plane region (including arbitrary nested DDD [[subplanes]]), execute Site Census-First order below.
```
- **Incremental vertical-slice growth**: `A_draft` MAY start with a minimal runnable vertical slice (`SPACE_PRG` + initial plane + first site) and expand `[[sites]]`, `[[subplanes]]`, or `[[planes]]` iteratively. The §1.2.8 non-empty plane check applies at handoff / `AUTHORIZED`. Bootstrap mints only `prg_kind ∈ {SPACE_PRG, PLANE_PRG}`.

**Site Census-First order & DRAFT iteration:**
```text
1. Census DRAFT: append/update owning PLANE_PRG [[sites]] row (+ [[intra_plane_edges]] if wiring) BEFORE site files.
2. Site proto -> impl -> test: write .rg -> .trg under proto/<rel>/ BEFORE writing impl/<rel>/ or test/<rel>/ (§1.1.8).
   .trg bootstrap MAY start with [[edges]] = [] and source_digest = "sha256:PENDING_IMPL".
3. Local DRAFT iteration: while state in {DRAFT, FRACTURE_VERIFY}, A_draft freely revises census / .rg / .trg / impl/<rel>
   and runs test/<rel>/ unit tests (failed test or verbal reject re-enters step 1 without Tier 0 reopen).
4. Handoff precondition: before requesting Tier 0 review, A_draft MUST pass local test/<rel>/ and rebuild .trg with real
   source_digest and real 12-key spans (PENDING_IMPL is never handoff-ready). A_draft MUST NOT SET_STATE(AUTHORIZED).
```

**Cardinality (cited once):**
```text
proto/ root: 1 SPACE_PRG (proto/root_space_bind.prg); 0 (.rg,.trg) pairs directly at proto/ root.
PLANE / subplane dir under proto/: 1 PLANE_PRG; child dirs = [[subplanes]] + site stems; (.rg,.trg) pairs == len([[sites]]).
_topo_* region: 0 .prg; N (.rg,.trg) pairs 1:1 with fracture leaves.
```

## §2.2 Authorization Due Process (`TIER_0_HUMAN` Exclusive)

```text
1. TIER_0_HUMAN reviews owning .prg census fields and .rg surface contract (never .trg as a human review surface).
2. Authorization takes legal effect IFF BOTH conditions are stamped by TIER_0_HUMAN:
     (a) state = "AUTHORIZED", AND
     (b) human_audit != "PENDING" (carries Tier 0 sign-off record; §3.2.3).
3. Effective authorization freezes proto/ (delta(proto/) == 0).
4. Census identity rename/move and fracture micro-.rg leaves (state = "FRACTURE_VERIFY"; §1.2.6) REQUIRE Tier 0
   authorization before entering frozen AUTHORIZED status.
```

## §2.3 Opaque Post-Freeze Audit Due Process

```text
1. Once effective AUTHORIZED status is stamped (§2.2), independent opaque audit enforces every Tier 1/2 invariant,
   contract-union anchor (§1.1.5), and .trg span/digest integrity (READ_ONLY; WRITE(*) = FORBIDDEN).
2. Incomplete authorization procedure, missing contract, or any boundary violation => Fail-Closed FATAL_ERR / TOTAL_ROLLBACK.
```

## §2.4 Reopen & Anti-Escalation Due Process

```text
REOPEN (frozen AUTHORIZED proto/):
  Any semantic change to frozen .prg or .rg REQUIRES TIER_0_HUMAN to reopen touched contracts back to DRAFT.
  Default granularity: per site (.rg + owning PLANE_PRG [[sites]] row), not whole-repo.
  SPACE registry changes ([[planes]], [[cross_plane_connectors]], [[ssot_bindings]], [[root_entry_hubs]], [[boundary]], [[child_spaces]]): reopen SPACE_PRG + affected PLANE_PRGs.
  After reopen, A_draft re-enters §2.1 and TIER_0_HUMAN re-authorizes under §2.2.

ANTI-ESCALATION (ABSOLUTE):
  Any agent setting state = "AUTHORIZED", forging human_audit, or editing frozen proto/
    => FATAL_ERR: ERR_RBAC_PRIVILEGE_ESCALATION => TOTAL_ROLLBACK (§1.1.6 / §1.1.7).
```

---

# Part 3. Paradigm zone (attributes, paths, delegation, fill)

File attributes, paths, counts, and fill shapes only. No process timeline. Write / mint order: Part 2 (`§2.1`–`§2.4`) only — this part must not redefine it. §1.3.1 = non-waivable Core principle; full Core shapes = these chapters.

## Chapter 3.0 Shared paradigm rules (gate)

## §3.0.0 Plane law pack: required sections 0–6 and embedded vocabulary tables

Nouns `plane_law_pack` / required sections: Part 2. This clause states attributes and counts only. Carrier: the plane's top `PLANE_PRG` (`.prg`). TOML is the serialization format of that file, not a fourth control-file kind.

### Required sections 0–6 inventory

Every top `PLANE_PRG` named by `SPACE_PRG` `[[planes]].prg_path` or `[[cross_plane_connectors]].prg_path` MUST include all seven required sections below as in-file tables/sections. Missing any section => `ERR_INCOMPLETE_DOMAIN_LAW_SKILL` and blocks impl writes (`ERR_UNBOUND_PLANE_LAW_SKILL`).

Audit surface for "section covered": each section name below has its registered TOML table and keys **inside that top `PLANE_PRG`** per the canonical section 0–6 schema below. Empty arrays `[]` are lawful when a plane grants nothing or adds no notes (no-NULL). Inventing contract keys outside Universal Core and the registered section 0–6 schema below => `ERR_UNREGISTERED_CONTRACT_SYNTAX`.

| Section | Name | Must bind |
|---------|------|-----------|
| 0 | `contract_syntax_profile` | `prg_profile`, `rg_profile` (predicates + embedded `rg_vocabulary`), `trg_profile` (embedded `trg_vocabulary`), `core_non_derogation` |
| 1 | `naming_law` | Lawful impl leaf and export spelling for this plane |
| 2 | `ast_binding` | Host AST node map onto abstract `banned_ast` / port-DTO checks |
| 3 | `capability_whitelist` | Ambient capabilities the plane may grant sites |
| 4 | `domain_invariants` | Plane-wide invariants (including SSOT inert bindings when this is the SSOT plane) |
| 5 | `test_projection` | How this plane uses `test/` site mirrors for unit tests; optional AUTHORIZED acceptance projection after independent audit (§1.2.2 / Part 2). MUST NOT forbid `A_draft` R/W or run of `test/` while DRAFT. |
| 6 | `draft_fill_notes` | Plane-local fill constraints (not a second Lifecycle; no actor timeline) |

### Canonical section 0–6 TOML schema (registered in `Sigma_syntax`)

Every top `PLANE_PRG` uses these registered tables and keys (plus embedded `rg_vocabulary` and `trg_vocabulary` below):

```toml
[contract_syntax_profile]
core_non_derogation = true

[contract_syntax_profile.prg_profile]
node_kind = "PLANE_PRG"
architectural_pattern = "ports_and_adapters"
allowed_roles = ["DOMAIN_CORE", "PORT", "ADAPTER"]

[contract_syntax_profile.rg_profile.predicates]
hoare_mode = "OPTIONAL"            # REQUIRED | OPTIONAL | PROHIBITED
algorithm_bounds = "REQUIRED"      # REQUIRED | EMPHASIZED
banned_ast_policy = "REQUIRED"     # REQUIRED | EMPHASIZED | OPTIONAL

[naming_law]
impl_leaf_pattern = "<stem>.ext"
export_spelling = "snake_case"
host_manifests = []                # plane-local non-code toolchain/static data/locale files/dirs under impl/<plane>/ (SPACE-root entrypoints: SPACE_PRG [[root_entry_hubs]])

[ast_binding]
port_dto_check = "STRICT"          # STRICT
host_rules = []                    # optional host AST binding notes

[capability_whitelist]
allowed_ambient_io = []            # subset of §3.2.0 ambient_io closed tokens

[domain_invariants]
rules = []                         # plane-wide normative invariant statements

[test_projection]
draft_test_rw = true               # MUST stay true (§1.2.2)
acceptance_gate = "OPTIONAL"       # OPTIONAL | REQUIRED_AFTER_AUDIT
notes = []

[draft_fill_notes]
notes = []                         # plane-local fill hints (not a second Lifecycle)
```

### Embedded `rg_vocabulary` table (same top `PLANE_PRG`)

Lives under section 0 / `rg_profile` in the top `PLANE_PRG`. Not a separate `*.toml` file. Empty extension lists are lawful.

```toml
[contract_syntax_profile.rg_profile.rg_vocabulary.extensions]
strategy_tokens = []
banned_ast_categories = []
memory_policy_tokens = []
ownership_model_tokens = []
failure_mode_subset = []

[contract_syntax_profile.rg_profile.rg_vocabulary.host_ast_map]
# abstract_category = ["host_node_a", "host_node_b"]
```

Rules:

- Keys above are mandatory tables/arrays (no-NULL).
- `failure_mode_subset` empty means the full base five-value set is allowed.
- Extensions may only **add** tokens or map host nodes onto existing abstract categories. They must not remove Universal Core tables or weaken §3.2.4 on the SSOT plane.

### Embedded `trg_vocabulary` table (same top `PLANE_PRG`)

Lives under section 0 / `trg_profile` in the top `PLANE_PRG`. Not a separate `*.toml` file. Empty extension lists are lawful.

```toml
[contract_syntax_profile.trg_profile.trg_vocabulary.extensions]
mechanism_tokens = []
bond_id_tokens = []
callee_site_tokens = []

[contract_syntax_profile.trg_profile.trg_vocabulary.column_map]
# optional plane notes mapping host syntax onto the twelve edge columns; must not add a column
```

Rules:

- May only extend allowed strings for `mechanism`, `bond_id`, and `callee_site`, plus an optional map onto the existing twelve edge columns.
- Must not add a thirteenth edge key.

### `valid_read` (schema-pass attribute)

For §1.1.8 / Part 2, `valid_read` on a `.prg` or `.rg` means: file exists; TOML parses; required Core keys for that kind are present; `state` is in `{DRAFT, FRACTURE_VERIFY, AUTHORIZED}`; kind-specific registries match §3.1 / §3.2.0. For a **top** `PLANE_PRG` (the file at `SPACE_PRG` `[[planes]].prg_path` or `[[cross_plane_connectors]].prg_path`), required sections 0–6 MUST also be covered (§3.0.0 inventory). It does not mean AUTHORIZED. Paired `.trg` presence is governed by §3.0.1 (pair scan), not redefined here.

## §3.0.1 Contract file pair scan

Independent audit scans protocol files and requires `.rg` and `.trg` to appear as same-stem pairs.

```text
same_stem(.rg, .trg) is required
orphan .rg | orphan .trg => FATAL_ERR: ERR_ORPHAN_RG_TRG_PAIR
```

This scan does not waive §1.1.5. A directory that holds implementation remains governed by the contract union (owning `PLANE_PRG` census row + `.rg` + `.trg`) as §1.1.5 states it. This scan does not waive §1.2.6. A fractured impl leaf still gets a micro-contract `.rg` marked `FRACTURE_VERIFY` and a paired micro `.trg` with no `state` field, and the original site `.rg` stays the public boundary.

## Chapter 3.1 `.prg` paradigm

## §3.1 `.prg` fill paradigm

### Principle

```text
.prg = census and routing only
  no Hoare budgets, effect axes, or line spans
prg_kind ∈ {SPACE_PRG, PLANE_PRG} (§1.2.1)
Sites are not .prg files
Actor timing: Part 2
```


### Limits

- Contract files use TOML v1.0. Double-quoted strings. UTF-8.
- Contract syntax is TOML tables/keys only: no host-language surface keywords and no `@...` attributes as contract syntax.
- No-NULL for required keys; unused strings `"NONE"`; unused arrays `[]`.
- `schema_version = "1.9"` in this tree.
- `prg_kind` outside `{SPACE_PRG, PLANE_PRG}` => `ERR_SPACE_SITE_PRG_KIND_MISMATCH` (frozen token).
- Normative examples use CS placeholders (`foo`, `bar`, `baz`, `@P_foo`) only. Product path nouns are forbidden here.

Path rule (sole; applies to every path string in this framework's contracts, census, layout, and indexes):

```text
repo_root := this group / workspace root
space_root := repo_root for root SPACE; spaces/<snake_id>/ for child SPACE
repo_root_relative_path := path relative to repo_root, using "/", no leading "/"
every path field => repo_root_relative_path
OS-absolute path => FORBIDDEN
site-local relative (e.g. "../...") => FORBIDDEN
impl_file and .rg target_node remain leaf basenames (not paths)
```

### Lawful disk homes & cardinality (see §1.2.2 and §2.1)

Work contracts live under `<space_root>/proto/` (ADDRESS+DUTY). Work `<rel>` mirrors to `<space_root>/impl/<rel>` and `<space_root>/test/<rel>`. Boundary gate `.rg`/`.trg` live under `<space_root>/boundary/proto/` when that world exists. `boundary/` is not in the work trinity mirror.

```text
SPACE_PRG (1 per SPACE): <space_root>/proto/root_space_bind.prg; 0 (.rg,.trg) pairs directly at that proto/ root.
PLANE_PRG (1 per Domain, SSOT, Connector, or nested DDD subplane dir under work proto/):
  <space_root>/proto/<rel>/<region_stem>.prg; (.rg,.trg) pairs == len([[sites]]).
_topo_* : 0 .prg; N (.rg,.trg) pairs 1:1 with fracture leaves under work proto/<rel>/_topo_*/.
boundary gate: <space_root>/boundary/proto/... paired .rg/.trg when that world exists (not a .prg kind).
```

### Paradigm — `SPACE_PRG`

SPACE_PRG censuses Domain/SSOT/Substrate Planes (`[[planes]]`), 1-to-1 CONNECTOR_PLANEs (`[[cross_plane_connectors]]`), optional lightweight directed read-only SSOT type-reference bindings (`[[ssot_bindings]]`), optional SPACE-root entry hubs (`[[root_entry_hubs]]`), mandatory hard-acceptance companion (`[[boundary]]`), and optional child SPACES (`[[child_spaces]]`; absent or `[]` => Leaf). It MUST NOT declare `[layout]`, Sites, or PORT edges.

`[identity]` required:

- `schema_version = "1.9"`
- `schema_type = "PRG"`
- `prg_kind = "SPACE_PRG"`
- `law_rank` — non-negative integer; MUST be explicit (§1.1.0); greater wins on same mount
- `state` — draft-facing `{DRAFT, FRACTURE_VERIFY, AUTHORIZED}` (who may set: Part 2)
- `human_audit` — `PENDING` or Tier 0 record (§3.2.3)
- `cka_binding` table: `domain`, `aggregate`, `action` (SPACE-level anchor); optional `cka_id` MUST equal `domain.aggregate.action`

`[[planes]]` required columns:

- `plane_id` — `@P_<snake_case_id>`
- `cka` — top `PLANE_PRG` anchor
- `prg_path` — `repo_root_relative_path` under `proto/` of the top `PLANE_PRG` (carries sections 0–6; §3.0.0)
- `default_lang` — language tag for that plane
- `intent` — short routing intent

`[[cross_plane_connectors]]` required columns (physical 1-to-1 Connector Planes `H_conn(i<->j)` for `Domain <-> Domain`):

- `connector_id`, `from_plane`, `to_plane`, `prg_path`, `default_lang`, `intent`

`[[ssot_bindings]]` (optional; `[]` or omitted when no SSOT plane) required columns per row (lightweight read-only directed authorization edge; zero physical Connector Plane directory or `PLANE_PRG`):

- `binding_id` — unique edge identifier cited as `.rg` / `.trg` `bond_id`
- `from_plane` — consuming Domain or Connector plane (`plane_class in {"DOMAIN", "CONNECTOR"}`; `@P_ssot` forbidden)
- `to_ssot_plane` — target plane registered in `[[planes]]` whose `PLANE_PRG` has `plane_class = "SSOT"`
- `intent` — short read-only type-reference intent

`[[root_entry_hubs]]` (optional; `[]` or omitted when no root entrypoints) required columns per row (fractal SPACE-root trampoline or inert repo metadata; binds strictly to `target_plane`, never to internal `SITE` CKAs; §1.2.2):

- `hub_id` — unique hub identifier
- `root_path` — `repo_root_relative_path` at `<repo_root>/` (e.g. `"CMakeLists.txt"`, `".github/workflows/ci.yml"`, `".gitignore"`)
- `hub_kind` — closed enum `"DELEGATE_HUB" | "INERT_META"`
- `target_plane` — registered `@P_<plane_id>` for `"DELEGATE_HUB"` (delegates 1-way into `impl/<target_plane>/`); `"NONE"` for `"INERT_META"`
- `intent` — short delegation or metadata intent

`[[boundary]]` (mandatory; cardinality = 1) required columns:

- `boundary_id` — `@B_<snake_case_id>`
- `boundary_path` — `repo_root_relative_path` to the companion root (`"boundary/"` for root Leaf; `"spaces/<id>/boundary/"` for child)
- `intent` — short hard-acceptance intent

`[[child_spaces]]` (optional; absent or `[]` => Leaf) required columns per row:

- `space_id` — `@S_<snake_case_id>`
- `space_class` — closed enum `"DOMAIN" | "CONNECTOR" | "SSOT"`
- `space_path` — `repo_root_relative_path` (`spaces/<snake_id>/`)
- `prg_path` — `repo_root_relative_path` to that child SPACE_PRG
- `intent` — short routing intent

Abstract example (placeholders `foo` / `baz` / `shared` / `substrate` only; Leaf shape without `[[child_spaces]]`):

```toml
[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "SPACE_PRG"
law_rank = 100
state = "DRAFT"
human_audit = "PENDING"

[identity.cka_binding]
domain = "root"
aggregate = "space"
action = "bind"

[[planes]]
plane_id = "@P_foo"
cka = "foo.pkg.entry"
prg_path = "proto/foo/foo_pkg_entry.prg"
default_lang = "cpp"
intent = "orthogonal domain plane foo"

[[planes]]
plane_id = "@P_baz"
cka = "baz.pkg.entry"
prg_path = "proto/baz/baz_pkg_entry.prg"
default_lang = "cpp"
intent = "orthogonal domain plane baz"

[[planes]]
plane_id = "@P_shared"
cka = "shared.dto.catalog"
prg_path = "proto/shared/shared_dto_catalog.prg"
default_lang = "cpp"
intent = "inert SSOT plane owning shared pure DTOs and enums"

[[planes]]
plane_id = "@P_substrate"
cka = "substrate.build.entry"
prg_path = "proto/substrate/substrate_build_entry.prg"
default_lang = "cmake"
intent = "execution substrate plane owning build, packaging, and CI orchestration"

[[cross_plane_connectors]]
connector_id = "conn_foo_baz"
from_plane = "@P_foo"
to_plane = "@P_baz"
prg_path = "proto/connectors/conn_foo_baz/conn_foo_baz.prg"
default_lang = "cpp"
intent = "1-to-1 connector plane mediating protocol and DTO projection between @P_foo and @P_baz"

[[ssot_bindings]]
binding_id = "ssot_foo_shared"
from_plane = "@P_foo"
to_ssot_plane = "@P_shared"
intent = "read-only pure DTO and enum type reference from @P_foo to @P_shared"

[[root_entry_hubs]]
hub_id = "hub_root_build"
root_path = "CMakeLists.txt"
hub_kind = "DELEGATE_HUB"
target_plane = "@P_substrate"
intent = "thin root build trampoline delegating 1-way into impl/substrate/"

[[root_entry_hubs]]
hub_id = "hub_root_gitignore"
root_path = ".gitignore"
hub_kind = "INERT_META"
target_plane = "NONE"
intent = "inert VCS ignore patterns"

[[boundary]]
boundary_id = "@B_root"
boundary_path = "boundary/"
intent = "hard-acceptance companion of this SPACE"
```

### Paradigm — `PLANE_PRG` (Domain, SSOT, Connector, or nested DDD subplane region)

`[identity]` required:

- `schema_version = "1.9"`
- `schema_type = "PRG"`
- `prg_kind = "PLANE_PRG"`
- `plane_class` — closed enum `"DOMAIN" | "CONNECTOR" | "SSOT"` (all three obey identical `PLANE_PRG` fractal governance)
- `law_rank` — non-negative integer; MUST be explicit (§1.1.0)
- `plane_id` — matches SPACE `[[planes]].plane_id` (or `@P_<connector_id>` for a Connector Plane)
- `state`, `human_audit`
- region `cka_binding` (`domain` / `aggregate` / `action`); optional `cka_id` MUST equal `domain.aggregate.action`
- `parent_cka` — `"NONE"` at the plane root; otherwise the parent region's cka

`[layout]` required (each value is `repo_root_relative_path` mirroring `<rel>` across `proto/`, `impl/`, `test/`):

- `proto_dir`, `impl_dir`, `test_dir`

`[[subplanes]]` (may be `[]`; arbitrary DDD nesting depth allowed):

- child region `cka`, `prg_path` (`repo_root_relative_path` under `proto/`), `intent`

`[[sites]]` required columns per row:

- `cka_binding` (`domain`, `aggregate`, `action`); optional `site_cka` alias MUST equal `domain.aggregate.action`
- `role` — closed enum in `{DOMAIN_CORE, PORT, ADAPTER}` (§1.2.7; not Terms L1 edge geometry). A `plane_law_pack` may forbid a subset; it MUST NOT add a fourth role or an inter-plane CONNECTOR (§1.1.3).
- `impl_file`
- `interface_file` or `"NONE"`
- `rg_file`, `trg_file` — each `repo_root_relative_path` under `proto/`
- `topo_subdir` or `"NONE"`
- `intent`

Protocol / site stem for the row is `domain + "_" + aggregate + "_" + action` (§1.2.6). It is not derived from `impl_file` by case-folding.

`[[intra_plane_edges]]` required columns:

- `edge_id`
- `edge_kind = "PORT"` (sole lawful intra-plane edge kind for all §1.1.1 cross-site pairs, regardless of endpoint `role`; `ADAPTER` is a site `role`, not an edge kind)
- `from_cka`, `to_cka`
- `intent`

Never `connector_*` keys on `PLANE_PRG`.

Abstract nested example (same `plane_id` `@P_foo`; `bar/` = nested DDD subplane under `@P_foo`):

```toml
[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "DOMAIN"
law_rank = 10
plane_id = "@P_foo"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "NONE"

[identity.cka_binding]
domain = "foo"
aggregate = "pkg"
action = "entry"

[layout]
proto_dir = "proto/foo"
impl_dir = "impl/foo"
test_dir = "test/foo"

[[subplanes]]
cka = "foo.bar.region"
prg_path = "proto/foo/bar/foo_bar_region.prg"
intent = "nested DDD subplane under @P_foo"

[[sites]]
role = "DOMAIN_CORE"
impl_file = "foo_bar_baz.ext"
interface_file = "NONE"
rg_file = "proto/foo/foo_bar_baz/foo_bar_baz.rg"
trg_file = "proto/foo/foo_bar_baz/foo_bar_baz.trg"
topo_subdir = "NONE"
intent = "core record define"

[sites.cka_binding]
domain = "foo"
aggregate = "bar"
action = "baz"

[[intra_plane_edges]]
edge_id = "edge_foo_bar_baz_to_gate"
edge_kind = "PORT"
from_cka = "foo.bar.baz"
to_cka = "foo.gate.expose"
intent = "intra-plane port only"
```

Child region `PLANE_PRG` repeats the same columns with `parent_cka = "foo.pkg.entry"`, layout under `proto/foo/bar` / `impl/foo/bar` / `test/foo/bar`, and its own `[[sites]]` / `[[intra_plane_edges]]` (and further nested `[[subplanes]]` if needed).

### Delegation

`plane_law_pack` (required sections 0–6 on the top `PLANE_PRG`) may forbid a subset of `{DOMAIN_CORE, PORT, ADAPTER}` and tighten naming. It must not add a fourth site role, add a second intra-plane `edge_kind`, add a third `.prg` kind, place connectors on `PLANE_PRG`, or mint per-site `.prg` files. Every top `PLANE_PRG` (`[[planes]].prg_path` and `[[cross_plane_connectors]].prg_path`) MUST cover sections 0–6 (§3.0.0).

## Chapter 3.2 `.rg` paradigm

## §3.2.0 `.rg` human surface contract

### Principle

```text
.rg = surface contract: identity (role, cka_binding), imports, interfaces,
      algorithm budgets, memory/effects, failure channel
role and cka_binding MUST equal owning PLANE_PRG [[sites]] row (§1.2.2)
.rg MUST NOT record source line spans (spans: §3.3.0)
.trg has no state / human_audit; pair by rg_ref + site_id
state ∈ {DRAFT, FRACTURE_VERIFY, AUTHORIZED}; writers: Part 2
```


### Limits

- Contract files use TOML v1.0. Strings use double quotes. File encoding is UTF-8.
- Contract syntax is TOML tables/keys only: no host-language surface keywords and no `@...` attributes as contract syntax.
- Paths are `repo_root_relative_path` (§3.1) and use `/`.
- Lawful disk shape: `proto/<rel>/<site>.rg` (micro `.rg` under `proto/<rel>/_topo_*/` when fractured; §1.2.2 / §1.2.6). Path fields use full `repo_root_relative_path` (example `proto/foo/foo_bar_baz/foo_bar_baz.rg`).
- Every Universal Core table below is mandatory on every `.rg`. No omitted Core table. No-NULL discipline: unused arrays are `[]`; unused strings are `"NONE"` or `"NOT_APPLICABLE"` as the field allows.
- `.rg` must not record source line spans (spans live in `.trg`, §3.3.0).
- Closed abstract axes in this chapter (including site `role` and memory/failure tokens) are Universal Core. Host or product nouns belong in plane vocabulary or non-normative examples.
- Part 1 §1.3.1 is the non-waivable Core principle; this chapter is the sole full `.rg` Core shape.

### Paradigm

#### `[identity]` (Universal Core)

Required keys:

- `schema_type`: must be `"RG"`.
- `state`: draft-facing `{DRAFT, FRACTURE_VERIFY, AUTHORIZED}` only.
- `law_rank`: non-negative integer; MUST be explicit (§1.1.0). New SITE files use `0` unless the project sets otherwise. Greater wins on the same mount node.
- `target_node`: character-for-character equal to the owning `PLANE_PRG` `[[sites]].impl_file` (and to `.trg` pairing via the site stem rules in Part 1 / §1.2.2).
- `role`: closed Universal Core enum in `{DOMAIN_CORE, PORT, ADAPTER}` (§1.2.7; distinct from Terms L1 `PORT` edge on `PLANE_PRG` `[[intra_plane_edges]]`). A `plane_law_pack` may forbid a subset; it MUST NOT add a fourth role or an inter-plane CONNECTOR (§1.1.3). Must equal the owning census `[[sites]].role` character-for-character; mismatch => `ERR_SITE_ROLE_CENSUS_MISMATCH`. Outside `{DOMAIN_CORE, PORT, ADAPTER}` (or forbidden by that plane's subset) => `ERR_TOPOLOGICAL_ADDRESSING_INVALID`.
- `site_id`: site directory stem, the same stem as `proto/<site>/`, equal to `domain_aggregate_action` from `cka_binding`.
- `human_audit`: see §3.2.3 (`PENDING` before authorization).
- `cka_binding`: nested table `[identity.cka_binding]` with `domain`, `aggregate`, and `action` (all lowercase segments; fracture / protocol stem = `domain + "_" + aggregate + "_" + action` per §1.2.6). Must equal the owning census `[[sites]].cka_binding` field-for-field; mismatch => `ERR_SITE_CKA_CENSUS_MISMATCH`. Optional `site_cka` alias, if present, MUST equal `domain.aggregate.action`. Stem is not derived from `impl_file` by case-folding. Sibling top-level `[cka_binding]` is forbidden.

#### `[[allowed_imports]]` (Universal Core)

Each row is mandatory with:

- `target`: allowed import path or module reference.
- `reason`: why this import is legal.
- `source_kind`: closed abstract set:
  - `"LOCAL_SITE"` — same site.
  - `"SAME_PLANE_PORT"` — cross-site inside one plane via a registered `PLANE_PRG` `[[intra_plane_edges]]` row (`edge_kind = "PORT"`), used for all lawful §1.1.1 cross-site role pairs (including `ADAPTER -> DOMAIN_CORE`).
  - `"CROSS_PLANE_CONNECTOR"` — `Domain <-> Domain` behavioral/protocol exchange via a registered physical 1-to-1 Connector Plane (`SPACE_PRG [[cross_plane_connectors]]`).
  - `"SSOT_TYPE_REF"` — read-only inert type/shape reference from a Domain or Connector plane to a registered `plane_class = "SSOT"` plane via `SPACE_PRG [[ssot_bindings]]` (no physical Connector Plane; §1.1.2 / §3.2.4).
  - `"BOUNDARY_VERIFY"` — gate under `@B` asserting on owning SPACE public surface (§1.1.2c); lawful only on gate contracts under `boundary/proto/`; work DOMAIN_CORE MUST NOT depend on `@B`.
  - `"CROSS_SPACE_CONNECTOR"` — Domain SPACE <-> Domain SPACE via registered CONNECTOR_SPACE (`[[child_spaces]]` `space_class = "CONNECTOR"`); CONNECTOR_SPACE sites: SSOT payload types opaque (no field ops).
  - `"EXTERNAL"` — third-party or language standard library.
- `bond_id`: `"NONE"` for `LOCAL_SITE` and `EXTERNAL`; otherwise the `edge_id` from `PLANE_PRG` `[[intra_plane_edges]]` (`SAME_PLANE_PORT`), the `connector_id` from `SPACE_PRG` `[[cross_plane_connectors]]` (`CROSS_PLANE_CONNECTOR`), the `binding_id` from `SPACE_PRG` `[[ssot_bindings]]` (`SSOT_TYPE_REF`), the `boundary_id` from `SPACE_PRG` `[[boundary]]` (`BOUNDARY_VERIFY`), or the CONNECTOR_SPACE `space_id` (`CROSS_SPACE_CONNECTOR`). Whitelist alone is insufficient for cross-site or cross-plane rows (`§1.1.2`). Port and connector are not one role (`§1.1.3`).

#### `[[interfaces]]` (Universal Core row fields; Hoare Profile)

Each behavioral export row has Core fields:

- `symbol`: public symbol. This is the only legal anchor for `.trg` `caller_symbol`.
- `inputs`: array of neutral parameter signatures; empty `[]` when none.
- `outputs`: array of return / out signatures.
- `intent`: domain intent string. `FRACTURE_VERIFY` must not add business intent beyond the parent contract.

Profile-selectable on each row (plane `rg_profile` may require them or allow empty):

- `requires`, `ensures`, `invariant` — Hoare predicates. When the plane turns them off, use `[]`.

#### `[algorithm]` (Universal Core)

Required keys:

- `strategy`: declarative algorithm or access-path budget (checkable tokens preferred).
- `time_complexity`: declarative upper bound string (design budget; not silently proved Big-O).
- `space_complexity`: declarative auxiliary-space bound string.

Non-compute sites use honest tokens such as `"DECLARATIVE_DATA_ONLY"` and `"NOT_APPLICABLE"` / `"O(1)"` as that plane_law_pack allows. Omitting the table is forbidden.

#### `[memory_and_effects]` (Universal Core)

Required keys and closed abstract axes:

```text
memory_policy: NONE | BORROWED_WORKSPACE | BOUNDED_DYNAMIC | HEAP_ALLOWED
ownership_model: VALUE_COPY | BORROW_VIEW_ONLY | EXCLUSIVE_MOVE | SHARED_IMMUTABLE
global_state: FORBIDDEN | READ_ONLY_CONST | SCOPED_SINGLETON_EXPLICIT
mutation: PURE | OUT_PARAM_ONLY | LOCAL_EPHEMERAL | OWNED_STATE_MUTATION
ambient_io: NONE | FILESYSTEM | NETWORK | DEVICE_DRIVER | PROCESS_ENV
banned_ast: array of abstract ban-category tokens (may be [] only when that plane_law_pack allows)
```

Plane vocabulary may map host AST nodes onto `banned_ast` categories. It may tighten allowed axis values. It may not omit this table. It may not place host product nouns into the Universal Core closed sets.

#### `[failure_mode]` (Universal Core)

This table is the **interface failure channel**: how the caller observes failure at the boundary. It is not a dump of every business assert. Domain predicates belong in `intent` / Hoare. Missed index paths and similar budget breaches belong in `[algorithm]`.

Required keys:

- `mode`: closed set
  - `NOEXCEPT_TOTAL`
  - `RETURN_STATUS`
  - `THROW_TYPED_ERROR`
  - `CALLER_PRECONDITION`
  - `ABORT_FATAL`
- `error_domain`: status or error-domain name; `"NONE"` when unused.

A plane profile may forbid a subset of `mode`. It may not invent a value outside this set once registered into `Sigma_syntax`.

### Example shape (universal; non-normative)

```toml
[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "foo_bar_baz.ext"
role = "DOMAIN_CORE"
site_id = "foo_bar_baz"
human_audit = "PENDING"

[identity.cka_binding]
domain = "foo"
aggregate = "bar"
action = "baz"

[[allowed_imports]]
target = "impl/connectors/conn_foo_baz/foo_baz_wire/wire_shape.ext"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_foo_baz"
reason = "Consume wire protocol and DTO projection through the registered 1-to-1 Connector Plane."

[[allowed_imports]]
target = "impl/shared/shared_dto_record/record_shape.ext"
source_kind = "SSOT_TYPE_REF"
bond_id = "ssot_foo_shared"
reason = "Read-only pure DTO type reference to the registered inert SSOT plane."

[[interfaces]]
symbol = "foo_bar_baz::apply"
inputs = ["record: RecordShape", "patch: RecordPatch"]
outputs = ["ApplyStatus"]
intent = "Apply a validated patch to one record shape without ambient I/O."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "KEYED_LOOKUP"
time_complexity = "O(log n)"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "BORROWED_WORKSPACE"
ownership_model = "BORROW_VIEW_ONLY"
global_state = "FORBIDDEN"
mutation = "OUT_PARAM_ONLY"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "AMBIENT_IO_CALL"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "ApplyStatus"
```

### Delegation path

Extended strategy tokens, host AST maps for `banned_ast`, and plane-tightened axis subsets live in the top `PLANE_PRG` embedded `rg_vocabulary` table (§3.0.0 / §1.3.2). Predicate selection (Hoare / bounds / banned emphasis) lives under `rg_profile.predicates` on the same profile object in that `.prg`.

The embedded vocabulary table may add allowed strings and host-to-abstract maps. It must not add a Universal Core table or column. It must not weaken §3.2.4 when the plane is the registered SSOT plane. If the plane uses only base tokens, the embedded table still exists with empty extension lists.

## §3.2.1 Core algorithm and memory budgets (normative notes)

`[algorithm]` and `[memory_and_effects]` are Universal Core on every `.rg` (§3.2.0). They are not profile-optional tables.

`time_complexity` and `space_complexity` are declarative design budgets. They are not silently proved asymptotics. Prefer checkable `strategy` and `banned_ast` tokens (for example keyed lookup versus full scan).

## §3.2.2 Core failure mode (normative notes)

`[failure_mode]` is Universal Core on every `.rg` (§3.2.0). It is not profile-optional.

Closed `mode` set:

```text
NOEXCEPT_TOTAL | RETURN_STATUS | THROW_TYPED_ERROR | CALLER_PRECONDITION | ABORT_FATAL
```

```toml
[failure_mode]
mode = "RETURN_STATUS"
error_domain = "NONE"
```

## §3.2.3 human_audit token values

§1.3.1 requires the field `human_audit`. This clause defines lawful **values** only (who may set them: Part 2):

```text
state in {DRAFT, FRACTURE_VERIFY} => human_audit = PENDING
state == AUTHORIZED => human_audit carries the Tier 0 sign-off record
```

`PENDING` is not a signature.

## §3.2.4 SSOT inert axiom

§1.2.8 states when the SSOT **plane** is REQUIRED (shared DTOs across two or more planes). This clause states what that plane may contain. It does not change §1.2.8 admission or required-plane conditions.

### Plane versus connector

- The registered SSOT is a **plane** (`PLANE_PRG`, `plane_class = "SSOT"`, id `@P_<...>`). It owns shared inert contracts: names, field catalogs, DTO / value shapes, enums, type aliases, opaque handle *types*, and declarative descriptors used for cross-plane alignment.
- It is not SPACE, not a 1-to-1 Connector Plane (`H_conn(i<->j)`), and not an intra-plane port or adapter role. Calling SSOT a connector conflates shared inert definitions with pairwise boundary mediation (`§1.1.3`).
- Because `@P_ssot` carries zero runtime state and zero executable behavior (`S = 0`), a Domain or Connector plane that needs those inert shapes MAY reference them read-only directly through a registered directed `SPACE_PRG [[ssot_bindings]]` row (`source_kind = "SSOT_TYPE_REF"` and `bond_id = binding_id` on the consumer `.rg`), with zero physical Connector Plane directory or `PLANE_PRG` (`§1.1.2`).
- Direct cross-plane AST import without a registered `[[ssot_bindings]]` row, targeting a non-SSOT plane via `[[ssot_bindings]]`, or allowing `@P_ssot` to import any Domain/Connector plane (violating its strict DAG sink property) remains `ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION` (`§1.1.2`).
- An SSOT binding carries inert type / shape / name alignment only. It must not smuggle shared function pointers, behavioral entry points, or mutable global registries hung off SSOT artifacts (`ERR_SSOT_RUNTIME_STATE_VIOLATION`).

### Inert axiom (language-neutral)

Applies to every artifact inside the plane registered as SSOT, whatever its `@P_<id>` spelling:

```text
Allowed:
  pure value aggregates, enums, type aliases, opaque handle IDs,
  compile-time or declarative descriptors for cross-plane name/shape alignment.
  No executable business workflow.

Forbidden:
  mutable runtime storage;
  process-wide or translation-unit shared mutable globals;
  singleton ambient state;
  ambient I/O;
  behavioral function or method bodies used as a cross-cutting dump
    (including host "global functions" and "static functions");
  hidden registries other planes call as a back door;
  shared raw pointers or shared behavioral functions exported as if they were types.

Violation => FATAL_ERR: ERR_SSOT_RUNTIME_STATE_VIOLATION
```

Dynamic form *instances*, request payloads, SQL row bytes, dashboard series, and plotting / query engines are not SSOT content. SSOT may hold descriptors those planes share. HPC shared pointers and shared functions belong in the owning compute plane behind ordinary `.rg` / `.trg` budgets, never as SSOT convenience exports.

### `.rg` bindings on SSOT sites

On every site inside the registered SSOT plane:

- `role = "PORT"` (default site role for inert type / shape export sites in the SSOT plane)
- `global_state = "FORBIDDEN"`
- `algorithm.strategy = "DECLARATIVE_DATA_ONLY"`
- `mutation = "PURE"`
- `ambient_io = "NONE"`
- `failure_mode.mode = "NOEXCEPT_TOTAL"` and `error_domain = "NONE"` for type / shape exports
- `banned_ast` must be non-empty and must include the abstract categories needed to keep the axiom checkable, for example:
  - `SHARED_MUTABLE_GLOBAL`
  - `STATIC_MUTABLE_STORAGE`
  - `BEHAVIORAL_FUNCTION_BODY`
  - `SINGLETON_REGISTRY`
  - `AMBIENT_IO_CALL`

### Vocabulary role (narrow)

The SSOT plane's embedded `rg_vocabulary` table (in that plane's top `PLANE_PRG`; §3.0.0) only maps host AST / syntax onto the abstract ban categories above. It does not invent a weaker SSOT, does not add Universal Core columns, and does not make the axiom language-specific in this RFC.

## Chapter 3.3 `.trg` paradigm

## §3.3.0 `.trg` machine-only surgical span index

### Principle

```text
.trg = machine-only surgical span index for independent post-freeze audit
  sole lawful span manifest paired 1:1 with .rg
.rg keeps surface contract and legal import paths
.trg indexes resolved uses of symbols already registered on the paired .rg
Fill: no omitted key; no comment-as-column; no prose row summary; repeated values required
caller_symbol on a .trg edge MUST be registered on the paired .rg (else outside §1.1.5 contract union)
Actor timing: Part 2
```


### Limits

- TOML v1.0. One `[header]` table and one `[[edges]]` array of tables. No `#[...]` and no `@...` attributes.
- Strings use double quotes. Paths are `repo_root_relative_path` (§3.1) and use `/`. File encoding is UTF-8.
- Every edge row has the same 12 keys. No extra key, no missing key, no null, no nested table, no mixed array.
- `1 <= target_start_line <= target_end_line`. Both ends are inclusive.
- Lawful disk shape: `proto/<rel>/<site>.trg` beside the site `.rg`; one micro `.trg` per fractured impl leaf under `proto/<rel>/_topo_*/` (Part 2 for fracture order). Stored path fields use full `repo_root_relative_path` (example `proto/foo/foo_bar_baz/foo_bar_baz.trg`).
- Reject shape: a `.trg` that drops a key or substitutes a human summary for a column is malformed.

### Paradigm

`[header]`, all required:

- `schema_version`: `"1.9"` (`.trg` schema; not app version; not `.rg` revision).
- `trg_id`: unique primary key for this file's life.
- `rg_ref`: `repo_root_relative_path` of the paired `.rg`.
- `site_id`: site stem under that region's `proto/<site>/`.
- `law_rank`: non-negative integer; MUST be explicit (§1.1.0); SITE default write `0`; SHOULD match paired `.rg`.
- `lang`: language tag of the entry named by that `.rg`.
- `source_digest`: `sha256:` + hex of that entry file; mismatch => discard edges / rebuild.

`.trg` MUST NOT raise `law_rank` above the paired `.rg` or otherwise outrank `.rg` surface semantics.

`[[edges]]`, all required on every row:

- `edge_id`: unique inside the file (with `trg_id`, the row key).
- `caller_symbol`: trigger symbol; MUST be registered on `rg_ref`.
- `caller_file`: `repo_root_relative_path` of the trigger file.
- `caller_line`: one 1-based line (not a range).
- `callee_symbol`: resolved callee symbol.
- `callee_site`: owner site stem; or `"EXTERNAL"`; or `"FRAMEWORK"`.
- `bond_id`: `"LOCAL"` | `[[intra_plane_edges]].edge_id` | `[[cross_plane_connectors]].connector_id` | `[[ssot_bindings]].binding_id` | `"UNDECLARED"` (reject). CONNECTOR ≠ site role (§1.1.3).
- `resolution`: `"explicit"` | `"implicit"`.
- `mechanism`: base set `{direct_call, type_coercion, operator_overload, metaprogramming, lifecycle_hook, dynamic_dispatch, state_access}` (+ plane vocabulary).
- `target_file`: `repo_root_relative_path` verifiable by independent audit (`"EXTERNAL"` => local binding file).
- `target_start_line`, `target_end_line`: inclusive; require `1 <= start <= end`.

`"FRAMEWORK"` rows: `resolution = "implicit"`, `mechanism = "lifecycle_hook"`; `caller_symbol` / `caller_file` = mounted site module on the `.rg`.

Example shape (non-normative):

```toml
[header]
schema_version = "1.9"
trg_id = "trg_foo_bar_baz_001"
rg_ref = "proto/foo/foo_bar_baz/foo_bar_baz.rg"
site_id = "foo_bar_baz"
law_rank = 0
lang = "cpp"
source_digest = "sha256:0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"

[[edges]]
edge_id = "e001"
caller_symbol = "foo_bar_baz::run"
caller_file = "impl/foo/foo_bar_baz/foo_bar_baz.cpp"
caller_line = 42
callee_symbol = "foo_bar_baz::step"
callee_site = "foo_bar_baz"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/foo/foo_bar_baz/foo_bar_baz.cpp"
target_start_line = 10
target_end_line = 28
```

### Delegation path

```text
Plane trg vocabulary: embedded trg_vocabulary table in the top PLANE_PRG (§3.0.0 / §1.3.2)
MAY extend allowed strings for mechanism | bond_id | callee_site
MAY map host syntax onto the twelve edge columns
MUST NOT add a thirteenth edge key
Token absent from base set and from this table => reject
Embedded table MUST exist even when extension lists are empty
bond_id null tokens: .trg LOCAL | UNDECLARED; .rg imports NONE for LOCAL_SITE | EXTERNAL
```
