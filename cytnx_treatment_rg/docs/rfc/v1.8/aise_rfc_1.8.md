# AISE Formal Architecture Contract Standard (RFC-01)

**Version**: 1.8.0-DRAFT
**Target**: AISE Static Verification Engine, Governance Carriers, and Autonomous Agents
**Status**: DRAFT (Pending Tier 0 Human Ratification)
**Registered always-on rules**: `.cursor/rules/rg-01-supreme-invariants.mdc`, `.cursor/rules/rg-02-constitutional-norms.mdc`, `.cursor/rules/rg-03-delegation-and-lifecycle.mdc` (derived from this RFC 1.8).

---

## How to read this draft

Mandatory reading order:

1. **Terms** — geometry (Layer 1) and control-file kinds (Layer 2).
2. **Part 1 Constitution** — Chapter 1.1 Tier 1 (`§1.1.*`); Chapter 1.2 Tier 2 (`§1.2.*`); Chapter 1.3 Delegation Ordinance (`§1.3.*`: Core/Profile principles only; not field tables). Plane binding nouns (`plane_law_pack`, required sections): Part 2.
3. **Part 2 Lifecycle** — sole home of who / when / order (`§2.*`). Read before any file paradigm.
4. **Part 3 Paradigm** — file attributes, paths, counts, fill shapes (`§3.*`). Must not re-teach workflow; may cite Part 2 once per topic.

Clause cites use **`§x.y.z` only**. Retired letter codes (`H.0`, `A.*`, `B.*`, `C.*`, `L.*`, `B-P.*`, `B-X.*`, `B-D.*`, and the old Part labels A/L/B) are not cite keys; do not load journey/archive files as living law.

Until formal registration: design, draft, and local tests follow **this RFC 1.8** only.

**DO NOT LOAD as living law or as a test oracle:** `aise_rfc_1.6.md`, `aise_rfc_1.7.md`, `docs/rfc/archive/rules_pre_1.8_registration/`, `aise_rfc_1.8_journey_excerpts.md` (UNREGISTERED pedagogy only).

Speech is not policed. If human wording collides with Terms keys and the bind target is unclear, the agent reminds and asks for a rephrase (or an explicit bind: `.rg role` vs `[[intra_plane_edges]]` vs `[[cross_plane_connectors]]`) **before** writing census or contracts. Clear intent to set `role = PORT|ADAPTER` is lawful and is not blocked.

### Normative prose

Agent-facing normative text uses:

```text
standard noun -> definition -> constraint | formal restriction
Edit order for this RFC: (1) nouns = Terms (2) drop amendment chatter.
Each law keeps: meaning, formal constraint, violation => ERR/punishment.
```

File-field and table names are defined only in paradigm clauses (`§3.1`, `§3.3.*`, `§3.2.*`, `§2.4`). `§1.3.1` / `§1.3.2` state Core/Profile principles only.

## Terms (canonical)

Top-down only. Layer 1 has no file kinds. Layer 2 has no field schemas. Field and table names live in paradigm clauses (`§3.1`, `§3.3.*`, `§3.2.*`, `§2.4`).

**Fuzzy Terms speech (collaboration):** Humans may use `SPACE` / `PLANE` / `SITE` / `CONNECTOR` / `PORT`, or everyday `port` / `adapter` / `connector` / `gateway`, loosely. Expression is open-ended; slips are normal. When such a word looks like it will be bound into a contract or framework path and the layer is unclear, the agent MUST prompt a rephrase or an explicit choice of bind target before writing. This pause applies only when ambiguous wording blocks choosing a bind layer; clear feature prompts without layer collision proceed directly to `DRAFT` census (§2.6). Deliberate `.rg` / census `role = PORT|ADAPTER` (closed site roles `{DOMAIN_CORE, PORT, ADAPTER}`) is not a slip. Framework stem camouflage remains §1.2.3 (path layer, not speech ban).

### Layer 1 — Geometry

Vertices and edges only. No `.prg`, no `SPACE_PRG` / `PLANE_PRG`, no census, no `role`. (`ADAPTER` is a `SITE` `role` in `{DOMAIN_CORE, PORT, ADAPTER}`, not a Layer 1 edge.)

| Term | Definition and constraint |
|------|---------------------------|
| SPACE | Sole project / system manifold. Cardinality = 1. Not named with `@P_`. |
| PLANE | Orthogonal partition of SPACE. Id form `@P_<snake_case_id>`. Distinct `@P_` ids do not nest inside each other. Nested folders under one `@P_` are regions of the same PLANE, not a new PLANE id. |
| SITE | Leaf execution unit inside one PLANE. Smallest addressable implementation boundary under that PLANE. SITE is not a PLANE. PLANE is not a SPACE. |
| CONNECTOR | Edge whose endpoints lie in two different PLANEs. Must not be PORT. |
| PORT | Sole intra-plane edge (`[[intra_plane_edges]].edge_kind = "PORT"`) between any two different SITEs in the same PLANE under §1.1.1 (valid for all lawful site role pairs, including `ADAPTER -> DOMAIN_CORE`, not only `role = "PORT"` endpoints). Must not be a CONNECTOR. Lawful import whitelist kind for this edge: `SAME_PLANE_PORT` (`§3.2.0`). Not a site `role` token. |

```text
Containment: SPACE ⊃ PLANE ⊃ SITE
```

### Layer 2 — Control files

File kinds, cardinality, and which geometric node each file censuses. Column/field shapes: §3.1 / §3.3.* / §3.2.*.

| Term | Definition and constraint |
|------|---------------------------|
| `.prg` | Census / routing contract file. `prg_kind ∈ {SPACE_PRG, PLANE_PRG}`; otherwise `FATAL_ERR: ERR_SPACE_SITE_PRG_KIND_MISMATCH`. |
| `SPACE_PRG` | The one `.prg` that censuses the whole SPACE. Cardinality = 1. Disk home: `<repo_root>/root_space_bind.prg` (no SPACE triad; §3.1). Registers PLANEs and CONNECTORs only. Must not register SITE, PORT, or `[layout]`. |
| `PLANE_PRG` | The `.prg` that censuses one PLANE region (PLANE root or a nested region of the same `@P_`). Cardinality = 1 per region; isomorphic columns. Registers child regions, SITEs, and PORT edges only. Must not register CONNECTOR. Disk home: that region's `proto/` tree (paths: §3.1). |
| `.rg` | Surface contract bound to one SITE (or one fracture leaf). Field schema: §3.2.0. |
| `.trg` | Machine span index bound to one SITE (or one fracture leaf). Field schema: §3.3.0. No `state` / `human_audit`. |

```text
SITE has no .prg of its own.
Lawful SITE <=> a SITE census row exists on the owning PLANE_PRG.
That row names the paired .rg, .trg, impl leaf (and test/ mirror).
SITE is listed by PLANE_PRG; it is not "a site .prg".
```

---

# Part 1. Constitution

## Chapter 1.1. Tier 1 Supreme Invariants

Geometry and control-file mounts: Terms Layer 1 and Layer 2.

### §1.1.0 Precedence and Non-Derogation [P.0, I-A]

§1.1.0 defines legal rank among normative instruments. Contract field shapes: §3.1, §3.3.0, §3.2.0.

```text
MOUNT:
  Every normative instrument mounts on exactly one geometric node: SPACE | PLANE | SITE
  SPACE-mounted: SPACE-level rule / constitution texts; SPACE_PRG
  PLANE-mounted: PLANE_PRG; plane_law_pack
  SITE-mounted: site .rg; site .trg
  AUX (unregistered side remarks) mounts nowhere and loses to every mounted instrument
  claim outside Terms Layer 2 => FATAL_ERR: ERR_LAW_MOUNT_INVALID

CROSS_NODE_RANK (derived from Terms Layer 1: SPACE ⊃ PLANE ⊃ SITE):
  mount(A) proper ancestor of mount(B) => A outranks B
  mount(A) proper descendant of mount(B) => B outranks A
  No per-filetype rank table for cross-node conflicts
  law_rank is NOT compared across different plane_ids (orthogonality; §1.1.2)

LAW_RANK (same-node only):
  law_rank := non-negative integer identity / header field; aliases FORBIDDEN
  compare := greater law_rank wins
  Required (MUST write explicitly; omit => FATAL_ERR: ERR_LAW_RANK_MISSING) on:
    SPACE-mounted instruments
    PLANE-mounted instruments
    SITE-mounted .rg and .trg
  DEFAULT_SITE_LAW_RANK := 0
    new SITE .rg / .trg write law_rank = 0 unless the project sets otherwise
    paired .rg and .trg SHOULD use the same law_rank unless overridden

  Same mount node:
    1. read law_rank for each competing instrument
    2. missing => ERR_LAW_RANK_MISSING
    3. higher wins
    4. equal law_rank AND substantive conflict:
         SITE mounts: compare governing .rg state
           AUTHORIZED > FRACTURE_VERIFY > DRAFT
           .trg has no state; contract-authority disputes follow paired .rg
         else => FATAL_ERR: ERR_LAW_RANK_TIE

COMPARE_PROCEDURE:
  1. Resolve mount(A), mount(B)
  2. Ancestor/descendant => CROSS_NODE_RANK; stop
  3. Same mount => LAW_RANK; stop
  4. Else (including sibling PLANEs) => not an §1.1.0 rank contest; apply §1.1.2 / SPACE

NON_DEROGATION:
  derogate := weaken | waive | bypass | contradict an obligation of a higher-ranking instrument
  outranks(y, x) AND derogates(x, y)
    => FATAL_ERR: ERR_SUPREME_INVARIANT_DEROGATION => TOTAL_ROLLBACK
  Lawful extension relative to a higher instrument is only strictly monotonic OR orthogonal

AMENDMENT AND GOVERNING_SURFACE:
  Only TIER_0_HUMAN may amend SPACE-mounted supreme texts, mark the governing wave,
    or reassign SPACE-mounted law_rank when that changes which text governs
  A_draft | A_checker | A_repair doing so
    => FATAL_ERR: ERR_RBAC_PRIVILEGE_ESCALATION => TOTAL_ROLLBACK
  GOVERNING_SURFACE (this SPACE) :=
    the SPACE-mounted instrument with the greatest law_rank among those
    TIER_0_HUMAN has registered as active for the wave
  If no Tier0 mark set: greatest law_rank among SPACE-mounted registered instruments wins
  tie at that maximum => FATAL_ERR: ERR_LAW_RANK_TIE
```
### §1.1.1 Intra-Plane Port Law [0.1, 2.3]

```text
Port and adapter name an intra-plane interface law. They do not name an inter-plane connector.

EDGE(A, B) where plane(A) == plane(B) and site(A) != site(B):
  Every cross-site edge MUST match a registered PLANE_PRG [[intra_plane_edges]] row (edge_kind = "PORT")
    AND an entry in site A .rg [[allowed_imports]] (source_kind = "SAME_PLANE_PORT") (§1.1.2).
  bypass(intra_plane_port) => FATAL_ERR: ERR_MICRO_ENTANGLEMENT_VIOLATION

  role(A) in {DOMAIN_CORE, PORT}:
    target_ast(B) in {PURE_INTERFACE, TYPE_ALIAS}
    target_ast(B) in {CONCRETE_CLASS, CONCRETE_FN} => FATAL_ERR: ERR_DIRECT_LOGIC_COUPLING

  role(A) == ADAPTER:
    MAY import target_ast(B) in {PURE_INTERFACE, TYPE_ALIAS, CONCRETE_CLASS, CONCRETE_FN}
      ONLY for public symbols registered on site B .rg [[interfaces]] (§1.1.5)
      over a declared [[intra_plane_edges]] (edge_kind = "PORT") + allowed_imports row
    unregistered/private target symbol or missing edge/whitelist
      => FATAL_ERR: ERR_UNAUTHORIZED_IMPORT_VIOLATION | ERR_MICRO_ENTANGLEMENT_VIOLATION

AUTONOMY [Implementation Autonomy Axiom]:
  intra_site(DOMAIN_CORE) => paradigm_unconstrained
  mandatory checks of this file fire only on cross-site directed dependency edges
```

### §1.1.2 Inter-Plane Orthogonality [2.1]

```text
EDGE(A, B) where plane(A) != plane(B):
  direct_ast_import(A, B) => FATAL_ERR: ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION
  MUST route through one registered 1-to-1 inter-plane connector edge
    (SPACE_PRG [[cross_plane_connectors]] only)
  a connector is a SPACE_PRG edge row only (no connector directory, no .rg, no impl);
    runtime cross-plane byte/protocol exchange is executed by endpoint ADAPTER sites
    (for example ambient_io = "NETWORK" or IPC) without importing the peer plane's impl/

EDGE(A, B) where plane(A) == plane(B) and site(A) != site(B):
  an import whitelist entry alone is NOT sufficient
  Site↔Site coupling MUST also match a registered PLANE_PRG [[intra_plane_edges]]
    row (edge_kind = "PORT") under §1.1.1
  undeclared cumulative / inheritance-style imports that bypass that registry
    => FATAL_ERR: ERR_UNAUTHORIZED_IMPORT_VIOLATION
    or ERR_MICRO_ENTANGLEMENT_VIOLATION
  intra_plane AST import remains allowed only when both:
    (1) present on the site .rg allowed_imports whitelist, and
    (2) justified by census wiring / §1.1.1 role rules
```

### §1.1.3 Connector Is Not Port or Adapter [2.1, 2.3, II-A]

```text
bridge(plane_X, plane_Y) via role in {PORT, ADAPTER} => FATAL_ERR: ERR_CONNECTOR_PORT_CONFLATION
declare(inter_plane_connector) as an intra-plane site role => FATAL_ERR: ERR_CONNECTOR_PORT_CONFLATION
```

### §1.1.4 DTO Barrier on Intra-Plane Ports [2.4]

```text
forall sig in signatures(role == PORT):
  param_type(sig) | return_type(sig) in {PURE_DTO, PRIMITIVE, OPAQUE_HANDLE}
  has_methods(type) | refs_domain_core(type) => FATAL_ERR: ERR_STATE_LEAKAGE_VIA_NON_DTO

OPAQUE_HANDLE = a method-free value that identifies an object owned by one site.
```
(Lifetime, when needed, is a plane-local `.rg` extension via that plane's top `PLANE_PRG` pack / embedded vocabulary—not Universal Core and not `.trg`.)

### §1.1.5 Protocol Anchor and Residual Annihilation [0.3]

```text
Every directory that holds implementation is governed by the contract union:
  owning PLANE_PRG [[sites]] census row
  + paired site .rg
  + paired site .trg
  (+ ancestor PLANE_PRG / SPACE_PRG as routing authorities)

Site contracts live under proto/. Implementation lives under impl/.
Lawful unit tests live under test/ (§1.2.2), isomorphic to impl/ stems.

A_residual := A_impl \ A_contract(that union)
A_residual != EMPTY => ANNIHILATE(A_residual -> EMPTY)

Unregistered functions and snippets are physically unlinked. Compilation errors caused by that unlink are ignored.
```

### §1.1.6 Authorization FSM [0.4]

```text
STATE S in {DRAFT, FRACTURE_VERIFY, AUTHORIZED}
S == AUTHORIZED => protocol boundary is frozen (delta(proto) == 0)

A_draft may propose only DRAFT or FRACTURE_VERIFY.
A_draft | A_checker | A_repair setting S := AUTHORIZED => FATAL_ERR: ERR_RBAC_PRIVILEGE_ESCALATION => TOTAL_ROLLBACK

AUTHORIZED repair and check are local to one site:
  dim(site) << dim(draft_plane)
  cross-site checker context contamination is forbidden
  missing contract during a local sweep => abort and return to DRAFT
```

### §1.1.7 RBAC Matrix [0.6]

```text
TIER_0_HUMAN : R/W(proto), R/W(impl), SET_STATE(AUTHORIZED)
A_draft      : R/W(proto only while S in {DRAFT, FRACTURE_VERIFY}), R/W(impl), SET_STATE(AUTHORIZED) = FORBIDDEN
A_checker    : R(proto where S == AUTHORIZED), R(impl), WRITE(*) = FORBIDDEN
A_repair     : R(proto where S == AUTHORIZED), R/W(impl/<single_site>), WRITE(proto) = FORBIDDEN

unauthorized_write(proto) | forge_state(AUTHORIZED) => FATAL_ERR: ERR_RBAC_PRIVILEGE_ESCALATION => TOTAL_ROLLBACK
```

### §1.1.8 Temporal Gate [0.7]

```text
PRECONDITION(write impl/<site>/*):
  1. valid_read(owning PLANE_PRG) and site row present in [[sites]]
       else FATAL_ERR: ERR_TEMPORAL_PRG_NOT_VALIDATED
  2. valid_read(proto/<site>/<site>.rg)  else FATAL_ERR: ERR_TEMPORAL_RG_NOT_VALIDATED
  3. exists(proto/<site>/<site>.trg)     else FATAL_ERR: ERR_TEMPORAL_TRG_MISSING

boundary_changed(A_draft) =>
  census DRAFT on owning PLANE_PRG BEFORE minting site .rg/.trg/impl/test (Part 2)
  then write_order(.rg -> .trg) BEFORE write(impl) for that site
A_checker | A_repair writing any .prg | .rg | .trg => FATAL_ERR: ERR_RBAC_PRIVILEGE_ESCALATION
symbol or edge outside the contract union => subject to §1.1.5, and MAY record FATAL_ERR: ERR_ORPHAN_IMPL_BEFORE_CONTRACT
layout violation (including any contract file under impl/) => do not proceed to an impl write

A change to the contract schema version does not waive this gate.
```

## Chapter 1.2. Tier 2 Constitutional Norms

Required in every conforming system. Plane registration is open-world (§1.2.0); closed contract enums defined in this RFC stay closed. Extension follows Chapter 1.3 (Delegation Ordinance) and requires `TIER_0_HUMAN` AUTHORIZED lock. No extension may derogate Tier 1. Terms Layer 1 / Layer 2 meanings stay fixed.

### §1.2.0 Open World and Plane Registry Model [II-A, 0.2]

```text
OPEN_WORLD_PLANES:
  No fixed catalog of named planes is required or acts as a closed ceiling.
  A system has exactly one SPACE. It MAY register any finite set of orthogonal planes under that SPACE.
  Each registered plane MUST satisfy PLANE_ADMISSION (§1.2.8).

REJECT_FORBIDDEN:
  reject(registered plane @P_<plane_id> | PLANE_PRG | 1-to-1 connector edge)
    solely because it is absent from any historical plane catalog
    => FORBIDDEN

DIRECT_TRANSFER:
  state transfer between two heterogeneous planes without a registered 1-to-1 inter-plane connector
    => FATAL_ERR: ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION

unregistered plane | missing 1-to-1 connector | unratified constitutional extension
  => FATAL_ERR: ERR_EXTENSION_UNREGISTERED_PLANE
   | FATAL_ERR: ERR_EXTENSION_MISSING_CONNECTOR
   | FATAL_ERR: ERR_EXTENSION_UNAUTHORIZED_BY_TIER0
```

### §1.2.1 Two .prg Node Kinds [II-A, IV-A]

Geometry: Terms Layer 1. Kinds and SITE listing: Terms Layer 2.

```text
prg_kind ∈ {SPACE_PRG, PLANE_PRG}
prg_kind ∉ that set => FATAL_ERR: ERR_SPACE_SITE_PRG_KIND_MISMATCH

SPACE_PRG (exactly one per SPACE):
  governs the one SPACE
  disk home: <repo_root>/root_space_bind.prg (§3.1); not under any plane triad
  declares planes in [[planes]]
  declares inter-plane 1-to-1 connectors in [[cross_plane_connectors]] only
  does not declare Sites, PORT, or [layout] / proto/impl/test
  does not host per-site contract fields

PLANE_PRG (isomorphic at every PLANE region):
  every plane root folder and every nested folder region under that plane
    carries one PLANE_PRG (sub-region of the same plane_id)
  binds plane_law_pack at the plane root (required sections 0-6 in top PLANE_PRG); child regions inherit via parent_cka
  declares [[subplanes]], [[sites]], and [[intra_plane_edges]] (edge_kind = "PORT")
  NEVER declares connectors (ERR_CONNECTOR_PORT_CONFLATION if attempted)

SITE (not a .prg kind):
  impl file + paired .rg + .trg only
  legal names and paths come from the owning PLANE_PRG [[sites]] census row
  role and cka_binding on that row MUST equal the paired .rg (§3.1 / §3.2.0)

VERTEX_EDGE_SPLIT:
  planes are the orthogonal partitions under SPACE
  connectors are edges on SPACE_PRG [[cross_plane_connectors]] only
  PORT is the sole intra-plane edge kind on PLANE_PRG [[intra_plane_edges]] (ADAPTER is a site role only, not an edge kind)
  a connector id MUST NOT be stored as a site role or as an intra_plane_edges kind
  conflation => FATAL_ERR: ERR_CONNECTOR_PORT_CONFLATION (§1.1.3)
```

### §1.2.2 Triad Paths: proto / impl / test [0.8, 2.2, 0.5]

Lawful roots, SITE mirrors, open paths, and unit-test rights in one place. Write gates for `impl/` and `test/` cite §1.1.8; actor order cites Part 2. Path strings in contracts / census / layout / indexes use the sole `repo_root_relative_path` rule in §3.1. Narrative short forms below (`proto/<stem>/`) describe shape under a plane or region root; TOML values MUST be full `repo_root_relative_path` (example: `foo/proto/foo_bar_baz/foo_bar_baz.rg`).

The triad belongs to **PLANE regions only**. SPACE has no triad: `root_space_bind.prg` sits directly under `repo_root` (§3.1).

```text
TRIAD ROOTS (PLANE / region only; never SPACE):
  forall lawful PLANE or region root:
    the contract-governed code triad is:
      proto/ | impl/ | test/
    also lawful as direct children under a PLANE or region root:
      (1) registered [[subplanes]] child region directories (for example conventional feature/UI folders
          such as components/, pages/, views/), each expanding its own isomorphic PLANE_PRG + proto/impl/test triad
      (2) non-code host toolchain manifests, build configs, and static asset roots declared in
          naming_law.host_manifests (for example package.json, tsconfig.json, vite.config.ts, CMakeLists.txt,
          pyproject.toml, index.html, public/) or placed at repo_root (SPACE level)
  Impl/ | Proto/ | Test/ | other case => illegal
  competing code roots src/ | include/ | headers/ (any case) => illegal
  an unregistered fourth competing code container => illegal
  banned code-root segments: Impl, Proto, Test, AST, Prg, Protocol, Implementation, include, headers, src,
    and any case variant that is not exactly proto, impl, or test
  missing proto/ | missing impl/ | missing test/ | banned segment
    => FATAL_ERR: ERR_IMPL_PROTO_LAYOUT_VIOLATION

SITE MIRROR:
  stem S is lawful only when all three exist:
    proto/S/ | impl/S/ | test/S/
  missing any => FATAL_ERR: ERR_SITE_MIRROR_MISSING
  counterpart path replaces only the segment among {proto, impl, test}

LAWFUL OPEN PATHS:
  proto/<stem>/:
    site contracts = <stem>.rg and <stem>.trg only (no site .prg)
    region PLANE_PRG census home may also live under proto/ (§3.1)
    *.prg | *.rg | *.trg under impl/ or test/, or site .prg under proto/
      => FATAL_ERR: ERR_CONTRACT_OUTSIDE_PROTO
  impl/<stem>/:
    implementation leaf and peers as census allows
    PRECONDITION(write): §1.1.8 (owning PLANE_PRG row + .rg + .trg)
  test/<stem>/:
    lawful unit tests for that SITE; isomorphic to impl/<stem>/
    PRECONDITION(write|run): same §1.1.8 gate as impl/
  SPACE_PRG home: <repo_root>/root_space_bind.prg; 0 (.rg,.trg) pairs; no triad (§3.1)
  PLANE_PRG home: one .prg per region under that region's proto/; (.rg,.trg) pairs == len([[sites]])
  _topo_* : 0 .prg; N (.rg,.trg) pairs 1:1 with fracture leaves

TRINITY / ENTRY ALIGNMENT:
  contract trinity for a SITE =
    owning PLANE_PRG [[sites]] row + paired .rg + paired .trg
  .rg.target_node equals census impl_file character-for-character
    else => FATAL_ERR: ERR_ENTRY_TARGET_MISMATCH
  .rg.role equals census role else => FATAL_ERR: ERR_SITE_ROLE_CENSUS_MISMATCH
  .rg.cka_binding equals census cka_binding else => FATAL_ERR: ERR_SITE_CKA_CENSUS_MISMATCH
  optional site_cka alias MUST equal domain.aggregate.action
  paired .trg binds by rg_ref and site_id

REGION GEOMETRY:
  SPACE hosts PLANEs via SPACE_PRG [[planes]]
  nested folders under one PLANE are PLANE_PRG regions of the same plane_id ([[subplanes]])
  distinct @P_ plane_ids do not nest inside each other

CANONICAL DISK EXPANSION TREE (SPACE -> PLANE -> [[subplanes]] -> SITE -> _topo_*):
  <repo_root>/                                       # SPACE (no triad; optional repo-level toolchain & e2e tests)
    root_space_bind.prg                              # sole SPACE_PRG ([[planes]], [[cross_plane_connectors]])
    <plane_dir>/                                     # PLANE @P_<plane_id>
      proto/<plane_stem>/<plane_stem>.prg            # top PLANE_PRG (census + sections 0-6 plane_law_pack)
      proto/<site_stem>/<site_stem>.rg               # SITE surface contract (no site .prg)
      proto/<site_stem>/<site_stem>.trg              # SITE machine span index
      proto/<site_stem>/_topo_<part>/<leaf>.{rg,trg} # fractured micro-contracts (0 .prg; only when > L_max)
      impl/<site_stem>/<impl_file>                   # SITE impl leaf (plus _topo_<part>/ when fractured)
      test/<site_stem>/<test_file>                   # SITE unit tests (1:1 mirror of impl/<site_stem>/)
      <host_manifest_or_static_asset>                # optional non-code files/dirs in naming_law.host_manifests
      <subregion_dir>/                               # optional [[subplanes]] child region (same @P_<plane_id>)
        proto/<sub_stem>/<sub_stem>.prg              # isomorphic child PLANE_PRG (inherits via parent_cka)
        proto/<child_site>/<child_site>.{rg,trg}     # child region SITE contracts
        impl/<child_site>/...                        # child region SITE impl
        test/<child_site>/...                        # child region SITE unit tests

UNIT TEST RIGHTS:
  A_draft while state in {DRAFT, FRACTURE_VERIFY}, after §1.1.8:
    MAY R/W test/<stem>/*
    MAY execute those unit tests (§2.6 DRAFT loop / local experiment)
  test/<stem>/ holds single-site unit tests; cross-plane integration / e2e tests live at
    repo_root (SPACE level, outside any PLANE triad) so plane-local tests keep §1.1.2 isolation
  unit tests are READ_ONLY with respect to protocol contracts
  they check whether impl fulfills the paired .rg
  test results MUST NOT silently rewrite AUTHORIZED proto
  contract changes follow §2.1 / §2.6 only

FAILURE SEMANTICS:
  DRAFT: test_fail feeds A_draft iteration (§2.6); not whole-repo ATOMIC_HALT
  AUTHORIZED formal acceptance (optional CI / Checker-bound gate):
    static_verify(candidate) == PASS may be required before acceptance projection
    test_fail in that acceptance context => ATOMIC_HALT for that acceptance run
  optional acceptance MUST NOT revoke DRAFT-phase write/run rights on test/
```

### §1.2.3 Framework Path Orthography vs impl/ Spelling [0.8, 1.5]

```text
FRAMEWORK PATHS under a plane or region root (proto, impl, test, site directories, protocol basenames without extension):
  MUST be snake_case
  site and protocol stems MUST match ^[a-z0-9]+_[a-z0-9]+_[a-z0-9]+$
  where the three segments are domain_aggregate_action from cka_binding (§1.2.6)
  failure of arity => FATAL_ERR: ERR_ISOMORPHIC_NAMING_ARITY_VIOLATION
  other snake_case failure => FATAL_ERR: ERR_FRAMEWORK_PATH_ORTHOGRAPHY
  plane_id spelling: @P_<snake_case_id> (example @P_foo)

IMPL LEAVES AND EXPORTS:
  NOT forced to snake_case by this file
  spelling is authorized only by that plane's plane_law_pack section 1 naming_law
  there is no framework-default leaf spelling
  missing section 1 naming_law in plane_law_pack while writing or checking impl/ leaves or exports
    => FATAL_ERR: ERR_PLANE_NAMING_SKILL_UNDEFINED
  present law violated => FATAL_ERR: ERR_PLANE_NAMING_SKILL_VIOLATION
  a skill-lawful leaf spelling MUST NOT be reported as ERR_ISOMORPHIC_NAMING_ARITY_VIOLATION

BANNED AS FRAMEWORK CKA CAMOUFLAGE:
  high-entropy architecture nouns used as framework site or protocol stems
  (including manager, helper, handler, adapter, port, core, root, broker, service, util)
  intra-plane role words live in census [[sites]].role and in .rg role, not in framework CKA names
  EXEMPT: the sole SPACE_PRG file <repo_root>/root_space_bind.prg and its SPACE-level anchor root.space.bind (§3.1)
```

### §1.2.4 Lexical Purity [1.1]

```text
forall terminal n in {Identifier, StringLiteral, Comment} of an impl AST:
  char(n) not in ASCII subset (bytes 0x20-0x7E plus newline and tab)
    => FATAL_ERR: ERR_NON_ENGLISH_LEXEME_DETECTED
    abort verification of that site
```

### §1.2.5 Entropy Bound [1.3]

```text
L_max := 800
LOC(one impl file) > L_max => FATAL_ERR: ERR_ENTROPY_OVERFLOW_800
contract files under proto/ are excluded from this count
on overflow, A_repair loses repair privilege and A_draft must propose a topological fracture
```

### §1.2.6 Topological Fracture [1.4]

```text
When an impl file approaches L_max:
  impl hub degenerates to declarations, imports, and delegate calls only
  delegated directory under impl/<site>/ uses the _topo_ prefix (impl/<site>/_topo_*/)
  mirrored proto/<site>/_topo_*/ MUST exist
  original site .rg stays the public boundary
  each fractured impl leaf gets a micro-contract .rg and a paired micro .trg
  the micro .rg is marked FRACTURE_VERIFY; the micro .trg has no state field
  micro-contract basename (no extension) is domain + "_" + aggregate + "_" + action from that micro-contract cka_binding, all lowercase
  automatic case-folding of the leaf filename into the contract basename is not a lawful algorithm
  .rg target_node equals the impl leaf filename character-for-character
  missing mirror | unbound .rg target_node | micro .rg state != FRACTURE_VERIFY
    => FATAL_ERR: ERR_MISSING_MICRO_CONTRACT

HUB AST:
  hub contains If | Switch | For | While | uninitialized reassignment
    => FATAL_ERR: ERR_HUB_AST_VIOLATION
```

### §1.2.7 Schema Trinity [2.2]

```text
.prg = census only: SPACE_PRG ([[planes]], [[cross_plane_connectors]])
      or isomorphic PLANE_PRG ([[subplanes]], [[sites]], [[intra_plane_edges]])
.rg  = site surface: role, cka_binding, import whitelist, I/O boundary, Hoare conditions
.trg = machine-only surgical span index for the checker and the repair agent (§3.3.0)

site trinity = owning PLANE_PRG [[sites]] row + paired .rg + paired .trg
site absent from owning census OR role not in {DOMAIN_CORE, PORT, ADAPTER} (or forbidden by parent plane subset)
  => FATAL_ERR: ERR_TOPOLOGICAL_ADDRESSING_INVALID

cross-site import target absent from that site .rg allowed_imports
  OR absent from a matching PLANE_PRG [[intra_plane_edges]] justification (§1.1.2)
  => FATAL_ERR: ERR_UNAUTHORIZED_IMPORT_VIOLATION

an edge that leaves the site without a declared port or connector uses bond_id = "UNDECLARED"
  => the checker rejects that .trg row

SITE ROLES (closed three-value enum):
  role ∈ {DOMAIN_CORE, PORT, ADAPTER}
  role outside that set => FATAL_ERR: ERR_TOPOLOGICAL_ADDRESSING_INVALID
  - DOMAIN_CORE: core domain logic; cross-site imports PURE_INTERFACE | TYPE_ALIAS only (§1.1.1).
  - PORT: pure interface / DTO boundary (§1.1.1, §1.1.4); cross-site imports PURE_INTERFACE | TYPE_ALIAS only.
  - ADAPTER: boundary / driver / DI-wiring site; MAY import registered target [[interfaces]] (interfaces or concrete entry points) over declared PORT edges + allowed_imports (§1.1.1).
  A plane_law_pack MAY forbid a subset of these three; it MUST NOT add a fourth role.
  Inter-plane connector endpoints are not site roles (§1.1.3).
  Site role PORT/ADAPTER is a SITE attribute; Terms Layer 1 PORT is an intra-plane edge on [[intra_plane_edges]].
```

### §1.2.8 Plane Admission, Required SSOT Plane, and Plane Naming [II-A, 0.2, 0.8]

```text
PLANE_ADMISSION:
  a plane MAY be registered under SPACE only if it has at least one of:
    distinct state owner | distinct execution substrate
    (plus the REQUIRED_SSOT_PLANE exception below when at least two planes share DTOs)
  units that share one state owner and one execution substrate are SITEs (census rows) inside one PLANE, NOT separate PLANEs
    (an API/protocol boundary between two PLANEs is a CONNECTOR edge on SPACE_PRG, NOT a PLANE;
     an external-facing API entry sharing the same state owner and execution substrate is an ADAPTER or PORT SITE inside that PLANE, NOT a PLANE)
  MINIMAL_PLANE_DEFAULT: when no distinct state owner or execution substrate is required, register one PLANE and separate internal responsibilities as SITEs
  a registered plane without lawful content (no sites and no subplane regions) is illegal at bootstrap completion, handoff, or AUTHORIZED verification; placeholder planes are forbidden (transient empty state between §2.2 DRAFT steps 2 and 4 is not a violation)
  violation => FATAL_ERR: ERR_SPACE_ADMISSION_VIOLATION

REQUIRED_SSOT_PLANE:
  the SSOT plane is the only plane whose registration MAY be mandatory
  SSOT is REQUIRED if and only if the SPACE plane registry holds at least two planes that share DTOs
  no other plane is REQUIRED by this file
  missing required SSOT => FATAL_ERR: ERR_UNMAPPED_SSOT_PLANE

PLANE_NAMING:
  plane ID form: @P_<plane_id>
  <plane_id> MUST be ASCII snake_case of any number of segments, unique within the SPACE plane registry
  <plane_id> MUST NOT encode a technology name (transport, product, storage, or language)
  SPACE itself is not named with @P_
  violation => FATAL_ERR: ERR_FRAMEWORK_PATH_ORTHOGRAPHY
```

## Chapter 1.3. Delegation Ordinance

Core / Profile principles for how `.prg`, `.rg`, and `.trg` specialize per plane. Full Core shapes: §3.1 / §3.3.0 / §3.2.0. Plane-local detail: `plane_law_pack` (required sections 0–6 in the top `PLANE_PRG`; §3.0.0 / Part 2).

### §1.3.0 Fixed Syntax Axiom [IV-B]

```text
Sigma_syntax = the single contract grammar for .prg, .rg, and .trg.
A plane MUST NOT invent a directive outside Sigma_syntax.
directive not in Sigma_syntax => FATAL_ERR: ERR_UNREGISTERED_CONTRACT_SYNTAX
```

### §1.3.1 Universal Core (Non-Waivable) [IV-B, 0.7, 0.8]

**Universal Core** = the non-waivable directive set every PLANE profile MUST keep. Omitting or relaxing any Core directive => `FATAL_ERR: ERR_PROFILE_WAIVES_CORE_SYNTAX`.

```text
.prg Core shape  => §3.1
.rg  Core shape  => §3.2.0  (sole full Universal Core table home)
.trg body schema => §3.3.0; pair presence => §3.0.1
  (.trg has no schema_type / state / target_node / human_audit)

A profile MUST NOT waive any Core table or required Core key defined there.
Census equality for .rg role and cka_binding with the owning PLANE_PRG [[sites]] row
  remains mandatory (§1.2.2 / §3.2.0).
```

### §1.3.2 Profile-Selectable Directives [IV-B, section 0]

**Profile** = plane-selectable predicates and embedded vocabulary tables under plane_law_pack required section 0 `contract_syntax_profile` (in the top `PLANE_PRG`). A profile MAY tighten Core. A profile MUST NOT disable a Universal Core directive (§1.3.1). A profile MUST NOT add a `.trg` column beyond §3.3.0.

```text
A plane_law_pack declares contract_syntax_profile (required section 0) with:
  prg_profile: node kind (SPACE_PRG | PLANE_PRG), intra-plane architectural pattern, optional role subset within {DOMAIN_CORE, PORT, ADAPTER}
  rg_profile:
    predicates: which constraint bounds, banned AST patterns, and Hoare predicates are mandatory, emphasized, or prohibited
    rg_vocabulary: embedded table in the same top PLANE_PRG (§3.0.0); not a separate file kind
  trg_profile:
    trg_vocabulary: embedded table in the same top PLANE_PRG (§3.0.0); not a separate file kind
  core_non_derogation: true

A profile MAY add stricter predicates on selectable directives.
A profile MUST NOT disable a universal-core directive (§1.3.1).
A profile MUST NOT add a .trg column beyond the Part 3 header and twelve edge keys.

intra-plane site roles stay within {DOMAIN_CORE, PORT, ADAPTER} (§1.2.7).
a profile MAY forbid a subset and MUST NOT add a fourth role or an inter-plane connector (§1.1.3).

registered plane with no bound contract_syntax_profile
  => FATAL_ERR: ERR_PLANE_SYNTAX_PROFILE_UNDEFINED
```

### §1.3.3 What This File Does Not Hold [IV-C]

```text
NOT in this chapter:
  the full Sigma_syntax tables and examples
  plane_law_pack section details (sections 1-5 and fill notes; see §3.0.0)
  any single-role operational loop

Those load only for the active plane, from its top PLANE_PRG plane_law_pack sections,
  after that PLANE_PRG binding is resolved (SPACE [[planes]].prg_path; Part 2).
A plane_law_pack that does not cover required sections 0-6 is incomplete for that plane
  => FATAL_ERR: ERR_INCOMPLETE_DOMAIN_LAW_SKILL
  and blocks impl writes in that plane (ERR_UNBOUND_PLANE_LAW_SKILL).
```

---

# Part 2. Lifecycle (sole process home)

Sole normative process timeline (who / when / order). State / RBAC / temporal gate definitions: §1.1.6–§1.1.8. Triad / `test/` path rights: §1.2.2. Part 3 must not re-teach workflow.

## §2.1 Site enforcement order

Positive order (do not invert). Census-first is mandatory once here; Part 3 does not re-teach it.

```text
0. Census DRAFT: A_draft appends/updates the owning PLANE_PRG [[sites]] row
   (and [[intra_plane_edges]] when wiring) BEFORE minting that site's .rg, .trg, impl/, or test/.

1. A_draft writes site proto in order .rg -> .trg, then may write impl/ and test/
   while state in {DRAFT, FRACTURE_VERIFY}.
   A_draft MUST NOT SET_STATE(AUTHORIZED).

   .trg bootstrap (§1.1.8 still only requires the file exists):
     first .trg MAY use [[edges]] = [] and
       source_digest = "sha256:PENDING_IMPL"
     after that site's DRAFT local test/ run passes
       (or A_draft declares this round's local experiment passed):
       A_draft MUST rebuild that .trg with real source_digest and real line spans
     handoff to Tier 0 REQUIRES that rebuild (§2.6 Handoff); PENDING_IMPL is not handoff-ready

2. Tier 0 HUMAN reviews owning .prg census fields and .rg (not .trg as a human surface),
   SET_STATE(AUTHORIZED), stamps human_audit, freezes proto (delta(proto) == 0).
   Rename/move of census identity fields REQUIRES Tier 0 AUTHORIZATION of those field changes;
   Checker diffs disk vs census; Repair syncs impl/test; A_draft rebuilds proto pair names if needed.
   Doubt about a name equals drift: unify the noun; do not invent silent aliases.

3. A_checker runs only after step 2.
   A_checker may read proto only where state == AUTHORIZED (§1.1.7).
   A_checker reads impl and the paired .trg span index; WRITE(*) forbidden.

4. A_repair may run after Checker findings on an AUTHORIZED site:
   R/W impl/<single_site> only; WRITE(proto) forbidden.
   If a repair edit changes entry bytes so source_digest no longer matches,
   Checker rejects the .trg until A_draft rebuilds the index (return toward step 1
   for that site index only; proto remains frozen unless Tier 0 reopens state).
```

Per §1.2.2: while `DRAFT` / `FRACTURE_VERIFY`, `A_draft` MAY write and run unit tests under `test/<site>/` after the §1.1.8 gate; that is lawful local iteration (§2.6), not a substitute for Tier 0 authorization. An optional AUTHORIZED acceptance gate may still require Checker `static_verify(candidate) == PASS` before formal acceptance projection; that gate MUST NOT revoke DRAFT `test/` rights.

Cardinality (proto_checker, cited once):

```text
repo_root: 1 SPACE_PRG file (root_space_bind.prg); 0 (.rg,.trg) pairs; no triad.
PLANE / region directory with PLANE_PRG: 1 .prg; child dirs = [[subplanes]] (+ active site topo_subdir values);
  (.rg,.trg) pair count = len([[sites]]).
_topo_* region: 0 .prg; N pairs 1:1 with fracture leaves.
```

Failure, regret, and reopen after a wrong guess: see §2.6. The positive order above is not a one-shot obligation.

## §2.2 Bootstrap (SPACE then planes then sites)

### Normative lexicon for plane binding

These nouns are defined only here. Part 3 / Chapter 1.3 must use them; they must not redefine them. Part 1 Tier 1 / Tier 2 constitutional labels are unrelated.

| Noun | Kind | Definition |
|------|------|------------|
| `plane_law_pack` | object | Logical name for required sections 0–6 that a PLANE must have before `impl/` writes (section names: §3.0.0). Carrier: the plane's **top** `PLANE_PRG` file (`SPACE_PRG` `[[planes]].prg_path`). Same control-file kind as that `.prg` (TOML tables inside it). Not a fourth file kind; not a directory of side files. |
| Required sections 0–6 | structure | Seven bindings the top `PLANE_PRG` MUST include as in-file sections/tables. Opening a section = providing that section's binding in that `.prg`. Nested region `PLANE_PRG` files inherit via `parent_cka`; they do not each re-host the seven sections unless later law says so. |

### Bootstrap order

```text
1. Mint the one root SPACE_PRG as <repo_root>/root_space_bind.prg (§3.1; no SPACE triad).
2. Register planes in [[planes]]; mint each top PLANE_PRG under that plane tree (e.g. foo/)
   with required sections 0-6 written in that same .prg; record prg_path on SPACE [[planes]]; state DRAFT.
3. Register inter-plane connectors on SPACE_PRG [[cross_plane_connectors]] only.
4. Under each plane region: DRAFT [[sites]] / [[intra_plane_edges]] on PLANE_PRG,
   then mint paired .rg + .trg, then impl/ and test/ under §2.1.
   Nested folders under the same plane_id each get an isomorphic PLANE_PRG ([[subplanes]]).
5. If two or more planes share DTOs, register the SSOT plane (§1.2.8) before those consumers authorize.
```

Incremental DRAFT growth: `A_draft` is NOT required to design or mint every plane and site in one shot. Start with a minimal runnable vertical slice (`SPACE_PRG` + initial plane + first site), verify locally, and add `[[sites]]`, `[[subplanes]]`, or additional `[[planes]]` iteratively via the §2.6 DRAFT loop. The §1.2.8 non-empty plane check applies at bootstrap completion / handoff / AUTHORIZED, so `A_draft` does not need to invert the SPACE-first order above.

Bootstrap may mint only `prg_kind ∈ {SPACE_PRG, PLANE_PRG}` (Terms / §1.2.1).

## §2.3 FRACTURE_VERIFY path

When an impl file approaches `L_max` (§1.2.5/§1.2.6): A_draft proposes fracture; micro `.rg` carries `FRACTURE_VERIFY`; micro `.trg` pairs by stem with no `state` field; public site `.rg` stays the boundary. Re-enter §2.1 for the fractured leaf. Tier 0 must AUTHORIZED the micro `.rg` before Checker treats that leaf as frozen.

## §2.4 Purge sentinel

**Purge sentinel** = a non-draft token outside `{DRAFT, FRACTURE_VERIFY, AUTHORIZED}` stamped by Tier 0 on forged `.prg`/`.rg` for Checker-only matching. Draft-facing `state` remains that three-value alphabet. Checker matching the sentinel Purges and does not dispatch Repair. Active sentinel string and carrier: Checker-scope (deferred; not a draft Lifecycle obligation).

## §2.5 Cross-reference rule for Part 3

Part 3 chapters describe attributes, paths, counts, delegation, and fill shapes only. Process sentences belong here. A Part 3 clause may cite "Part 2" once per topic and must not redefine order.

## §2.6 Alive path (iteration and reopen)

`A_draft` MUST NOT face a dead end: DRAFT / FRACTURE_VERIFY writes are revisable under §1.1.6 / §1.1.7 / §1.1.8.

### Expected error

While `state` is `DRAFT` or `FRACTURE_VERIFY`, `A_draft` MAY repeatedly revise the owning `PLANE_PRG` census rows (and `SPACE_PRG` registries when bootstrapping), paired `.rg`, paired `.trg`, and `impl/` / `test/` under §1.1.8. `A_draft` MUST NOT treat the first write as a permanent commitment.

Absence of an earlier "reopen" paragraph MUST NOT be read as "immutable once written." What may change is governed by the state machine and RBAC (§1.1.6 / §1.1.7), not by a one-shot-correctness culture.

### Two lawful loops

**DRAFT loop** (not yet AUTHORIZED):

```text
self-check | human verbal reject | failed local experiment
  => A_draft edits census / .rg / .trg / impl / test directly
  => re-enter §2.1 order for touched sites (census before site files; .rg before .trg; contracts before impl)
  => after impl/test change on a site: rebuild that site's .trg (clear PENDING_IMPL; §2.1 step 1)
  => no Tier 0 action required to revise
```

**AUTHORIZED loop** (proto frozen):

```text
Checker fail | source_digest drift that needs .rg or census semantics changed
  | post-hoc discovery that a boundary guess was wrong
  => ONLY Tier 0 HUMAN reopens: SET related .prg / .rg from AUTHORIZED back to DRAFT
     (or an equivalent reopen record that restores draft-writable proto)
  => A_draft revises census and/or .rg (and .trg as needed), then impl/test under §2.1
  => Tier 0 AUTHORIZES again (§2.1 step 2)
```

While proto remains AUTHORIZED:

- `A_repair` still MUST NOT write proto (§2.1 step 4).
- Digest-only mismatch with unchanged `.rg` / census semantics: `A_draft` rebuilds that site's `.trg` only.
- Any change to `.rg` or census meaning REQUIRES the AUTHORIZED loop reopen above—not a Repair side channel.

### Reopen granularity

Default: reopen **per site** and the **related `PLANE_PRG` `[[sites]]` row** (and that site's `.rg`), not the entire repository.

- Intra-plane edge or role/cka identity changes that affect other sites: Tier 0 reopens each affected site `.rg` and the owning `PLANE_PRG` as needed.
- `[[planes]]` or `[[cross_plane_connectors]]` changes: Tier 0 reopens `SPACE_PRG` and each affected `PLANE_PRG`, then `A_draft` edits under §2.2 / §2.1.

### Edit gate (collaboration; no feature-admission ladder)

This Lifecycle is a collaboration norm: plans converge with humans before execution. Incomplete human description does not require `A_draft` to discover a unique correct topology in one shot.

```text
No separate feature-admission permission or worksheet.
Create/edit gate = whether touched site .rg is AUTHORIZED.

.rg in {DRAFT, FRACTURE_VERIFY} | new site:
  A_draft MAY create or revise under §2.1 / §1.1.8.

.rg == AUTHORIZED and change needs census/.rg semantics:
  planning MUST remind Tier 0 human to read that .rg (and related census) first
  ONLY Tier 0 reopens to DRAFT
  then A_draft edits under §2.1

Do not invent extra roles or gates beyond §1.1.6 / §1.1.7 / this part.
PLANE_ADMISSION (§1.2.8) is geometry criteria for registering a plane, not an edit-permission ladder.
```

### Handoff to Tier 0

First-round census / `.rg` values are guesses. Handoff does **not** require one-shot correctness.

```text
A_draft MAY request Tier 0 review when, for each touched site:
  1. owning PLANE_PRG [[sites]] row exists
  2. paired .rg, .trg, impl/<stem>/, and test/<stem>/ exist (§1.2.2 mirror)
  3. that .trg is rebuilt: source_digest != "sha256:PENDING_IMPL" and spans match impl (§2.1)
  4. A_draft judges this round's local test/ experiment passed (subjective; no extra gate)

Handoff is not "repo-wide perfect".
Human verbal reject => DRAFT loop; revise; hand off again when ready.
Who SET_STATE(AUTHORIZED): Tier 0 only (§1.1.6 / §1.1.7 / §2.1). This subsection does not restate RBAC.
```

### Anti-dead-end / anti-self-escalation

```text
A_draft MUST NOT SET_STATE(AUTHORIZED)
A_draft MUST NOT forge authorization or rewrite AUTHORIZED proto because "no reopen path was obvious"
missing alive-path prose in an older reading => NOT a license to self-authorize or patch frozen proto
  => FATAL_ERR: ERR_RBAC_PRIVILEGE_ESCALATION => TOTAL_ROLLBACK (§1.1.6 / §1.1.7)
```

§2.1 = forward order. §2.6 = continue/retry. After a failed guess, A_draft MUST still have a lawful next move. Lifecycle with freeze and no reopen => non-conforming.

---

# Part 3. Paradigm zone (attributes, paths, delegation, fill)

File attributes, paths, counts, and fill shapes only. No process timeline. Write / mint order: Part 2 (`§2.1` / `§2.2`) only — this part must not redefine it (`§2.5`). §1.3.1 = non-waivable Core principle; full Core shapes = these chapters.

## Chapter 3.0 Shared paradigm rules (gate)

## §3.0.0 Plane law pack: required sections 0–6 and embedded vocabulary tables

Nouns `plane_law_pack` / required sections: Part 2. This clause states attributes and counts only. Carrier: the plane's top `PLANE_PRG` (`.prg`). TOML is the serialization format of that file, not a fourth control-file kind.

### Required sections 0–6 inventory

Every top `PLANE_PRG` named by `SPACE_PRG` `[[planes]].prg_path` MUST include all seven required sections below as in-file tables/sections. Missing any section => `ERR_INCOMPLETE_DOMAIN_LAW_SKILL` and blocks impl writes (`ERR_UNBOUND_PLANE_LAW_SKILL`).

Checker surface for "section covered": each section name below has its registered TOML table and keys **inside that top `PLANE_PRG`** per the canonical section 0–6 schema below. Empty arrays `[]` are lawful when a plane grants nothing or adds no notes (no-NULL). Inventing contract keys outside Universal Core and the registered section 0–6 schema below => `ERR_UNREGISTERED_CONTRACT_SYNTAX`.

| Section | Name | Must bind |
|---------|------|-----------|
| 0 | `contract_syntax_profile` | `prg_profile`, `rg_profile` (predicates + embedded `rg_vocabulary`), `trg_profile` (embedded `trg_vocabulary`), `core_non_derogation` |
| 1 | `naming_law` | Lawful impl leaf and export spelling for this plane |
| 2 | `ast_binding` | Host AST node map onto abstract `banned_ast` / port-DTO checks |
| 3 | `capability_whitelist` | Ambient capabilities the plane may grant sites |
| 4 | `domain_invariants` | Plane-wide invariants (including SSOT inert bindings when this is the SSOT plane) |
| 5 | `test_projection` | How this plane uses `test/` site mirrors for unit tests; optional AUTHORIZED acceptance projection after Checker `static_verify` (§1.2.2 / Part 2). MUST NOT forbid `A_draft` R/W or run of `test/` while DRAFT. |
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
host_manifests = []                # non-code toolchain files/dirs lawful at plane root (§1.2.2)

[ast_binding]
port_dto_check = "STRICT"          # STRICT
host_rules = []                    # optional host AST binding notes

[capability_whitelist]
allowed_ambient_io = []            # subset of §3.2.0 ambient_io closed tokens

[domain_invariants]
rules = []                         # plane-wide normative invariant statements

[test_projection]
draft_test_rw = true               # MUST stay true (§1.2.2)
acceptance_gate = "OPTIONAL"       # OPTIONAL | REQUIRED_AFTER_CHECKER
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

For §1.1.8 / Part 2, `valid_read` on a `.prg` or `.rg` means: file exists; TOML parses; required Core keys for that kind are present; `state` is in the draft-facing alphabet or is the active purge sentinel (§2.4); kind-specific registries match §3.1 / §3.2.0. For a **top** `PLANE_PRG` (the file at `SPACE_PRG` `[[planes]].prg_path`), required sections 0–6 MUST also be covered (§3.0.0 inventory). It does not mean AUTHORIZED. Paired `.trg` presence is governed by §3.0.1 (pair scan), not redefined here.

## §3.0.1 Contract file pair scan

Before AST parse, a checker scans protocol files and requires `.rg` and `.trg` to appear as same-stem pairs.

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
- `schema_version = "1.8"` in this tree.
- `prg_kind` outside `{SPACE_PRG, PLANE_PRG}` => `ERR_SPACE_SITE_PRG_KIND_MISMATCH` (frozen token).
- Normative examples use CS placeholders (`foo`, `bar`, `baz`, `@P_foo`) only. Product path nouns are forbidden here.

Path rule (sole; applies to every path string in this framework's contracts, census, layout, and indexes):

```text
repo_root := this group / workspace root (the directory that holds root_space_bind.prg)
repo_root_relative_path := path relative to repo_root, using "/", no leading "/"
every path field => repo_root_relative_path
OS-absolute path => FORBIDDEN
site-local relative (e.g. "../...") => FORBIDDEN
impl_file and .rg target_node remain leaf basenames (not paths)
```

### Lawful disk homes (SPACE vs PLANE cut)

SPACE and PLANE do **not** share a disk shape. SPACE has no triad and no site contracts.

```text
SPACE_PRG (exactly one; SPACE only):
  <repo_root>/root_space_bind.prg
  TOML path string: "root_space_bind.prg"
  No repo_root/proto/ for SPACE. No [layout]. No .rg/.trg pairs.

PLANE_PRG (isomorphic every region; PLANE trees only):
  <plane_or_region_root>/proto/<region_stem>/<region_stem>.prg
  All path fields that name this file are repo_root_relative_path
    (example: "foo/proto/foo_pkg_entry/foo_pkg_entry.prg")
```

Example tree (placeholders only; not a product layout):

```text
<repo_root>/
  root_space_bind.prg                 <-- SPACE_PRG only (cut from triad)
  foo/                                <-- PLANE @P_foo
    proto/foo_pkg_entry/foo_pkg_entry.prg   <-- top PLANE_PRG (+ required sections 0-6)
    proto/foo_bar_baz/foo_bar_baz.rg
    proto/foo_bar_baz/foo_bar_baz.trg
    impl/foo_bar_baz/...
    test/foo_bar_baz/...
    bar/                              <-- nested region, same @P_foo
      proto/foo_bar_region/foo_bar_region.prg
  baz/                                <-- PLANE @P_baz (second partition when needed)
    proto/...
```

There is no site `.prg` home. Site stems and protocol stems follow §1.2.3 (`domain_aggregate_action`). Connector ids and `plane_id` values are unique within SPACE.

### Cardinality (see also §2.1)

```text
SPACE_PRG: 1 .prg at repo_root; 0 (.rg,.trg) pairs; not a triad root
PLANE region root: 1 .prg; (.rg,.trg) pairs == len([[sites]]);
  child dirs match [[subplanes]] plus active site topo_subdir values
_topo_* : 0 .prg; N pairs 1:1 with fracture leaves
```

### Paradigm — `SPACE_PRG` (cut from plane triad)

SPACE_PRG is census of PLANEs and CONNECTORs only. It MUST NOT declare `[layout]`, Sites, PORT edges, or a plane-style `proto/impl/test` triad at repo_root.

`[identity]` required:

- `schema_version = "1.8"`
- `schema_type = "PRG"`
- `prg_kind = "SPACE_PRG"`
- `law_rank` — non-negative integer; MUST be explicit (§1.1.0); greater wins on same mount
- `state` — draft-facing `{DRAFT, FRACTURE_VERIFY, AUTHORIZED}` (who may set: Part 2)
- `human_audit` — `PENDING` or Tier 0 record (§3.2.3)
- `cka_binding` table: `domain`, `aggregate`, `action` (SPACE-level anchor); optional `cka_id` MUST equal `domain.aggregate.action`

`[[planes]]` required columns:

- `plane_id` — `@P_<snake_case_id>`
- `cka` / top `PLANE_PRG` identity consistent with structure B
- `prg_path` — `repo_root_relative_path` of the top `PLANE_PRG` (that file carries `plane_law_pack` required sections 0–6; Part 2 / §3.0.0)
- `default_lang` — language tag for that plane
- `intent` — short routing intent

`[[cross_plane_connectors]]` required columns:

- `connector_id`, `from_plane`, `to_plane`, `intent`

Abstract example (placeholders `foo` / `baz` only):

```toml
[identity]
schema_version = "1.8"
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
prg_path = "foo/proto/foo_pkg_entry/foo_pkg_entry.prg"
default_lang = "cpp"
intent = "orthogonal partition foo"

[[planes]]
plane_id = "@P_baz"
cka = "baz.pkg.entry"
prg_path = "baz/proto/baz_pkg_entry/baz_pkg_entry.prg"
default_lang = "cpp"
intent = "second partition baz when needed"

[[cross_plane_connectors]]
connector_id = "connector_foo_to_baz"
from_plane = "@P_foo"
to_plane = "@P_baz"
intent = "DTO exchange only"
```

### Paradigm — `PLANE_PRG` (plane region only)

`[identity]` required:

- `schema_version = "1.8"`
- `schema_type = "PRG"`
- `prg_kind = "PLANE_PRG"`
- `law_rank` — non-negative integer; MUST be explicit (§1.1.0)
- `plane_id` — character-for-character with SPACE `[[planes]]`
- `state`, `human_audit`
- region `cka_binding` (`domain` / `aggregate` / `action`); optional `cka_id` MUST equal `domain.aggregate.action`
- `parent_cka` — `"NONE"` at the plane root; otherwise the parent region's cka

`[layout]` required (each value is `repo_root_relative_path`, not a short segment name):

- `proto_dir`, `impl_dir`, `test_dir`

`[[subplanes]]` (may be `[]`):

- child region `cka`, `prg_path` (`repo_root_relative_path`), `intent`

`[[sites]]` required columns per row:

- `cka_binding` (`domain`, `aggregate`, `action`); optional `site_cka` alias MUST equal `domain.aggregate.action`
- `role` — closed enum in `{DOMAIN_CORE, PORT, ADAPTER}` (§1.2.7; not Terms L1 edge geometry). A `plane_law_pack` may forbid a subset; it MUST NOT add a fourth role or an inter-plane CONNECTOR (§1.1.3).
- `impl_file`
- `interface_file` or `"NONE"`
- `rg_file`, `trg_file` — each `repo_root_relative_path`
- `topo_subdir` or `"NONE"`
- `intent`

Protocol / site stem for the row is `domain + "_" + aggregate + "_" + action` (§1.2.6). It is not derived from `impl_file` by case-folding.

`[[intra_plane_edges]]` required columns:

- `edge_id`
- `edge_kind = "PORT"` (sole lawful intra-plane edge kind for all §1.1.1 cross-site pairs, regardless of endpoint `role`; `ADAPTER` is a site `role`, not an edge kind)
- `from_cka`, `to_cka`
- `intent`

Never `connector_*` keys on `PLANE_PRG`.

Abstract nested example (same `plane_id` `@P_foo`; `bar/` = nested region, not a new PLANE):

```toml
[identity]
schema_version = "1.8"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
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
proto_dir = "foo/proto"
impl_dir = "foo/impl"
test_dir = "foo/test"

[[subplanes]]
cka = "foo.bar.region"
prg_path = "foo/bar/proto/foo_bar_region/foo_bar_region.prg"
intent = "nested region under @P_foo"

[[sites]]
role = "DOMAIN_CORE"
impl_file = "foo_bar_baz.ext"
interface_file = "NONE"
rg_file = "foo/proto/foo_bar_baz/foo_bar_baz.rg"
trg_file = "foo/proto/foo_bar_baz/foo_bar_baz.trg"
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

Child region `PLANE_PRG` repeats the same columns with `parent_cka = "foo.pkg.entry"`, layout under `foo/bar/proto` (etc.), and its own `[[sites]]` / `[[intra_plane_edges]]`.

### Delegation

`plane_law_pack` (required sections 0–6 on the top `PLANE_PRG`) may forbid a subset of `{DOMAIN_CORE, PORT, ADAPTER}` and tighten naming. It must not add a fourth site role, add a second intra-plane `edge_kind`, add a third `.prg` kind, place connectors on `PLANE_PRG`, or mint per-site `.prg` files. The top `PLANE_PRG` at `[[planes]].prg_path` MUST cover sections 0–6 (§3.0.0).

## Chapter 3.2 `.rg` paradigm

## §3.2.0 `.rg` human surface contract

### Principle

```text
.rg = surface contract: identity (role, cka_binding), imports, interfaces,
      algorithm budgets, memory/effects, failure channel
role and cka_binding MUST equal owning PLANE_PRG [[sites]] row (§1.2.2)
.rg MUST NOT record source line spans (spans: §3.3.0)
.trg has no state / human_audit; pair by rg_ref + site_id
Draft-facing state ∈ {DRAFT, FRACTURE_VERIFY, AUTHORIZED}; writers: Part 2
Purge sentinel: outside draft-facing alphabet (§2.4)
```


### Limits

- Contract files use TOML v1.0. Strings use double quotes. File encoding is UTF-8.
- Contract syntax is TOML tables/keys only: no host-language surface keywords and no `@...` attributes as contract syntax.
- Paths are `repo_root_relative_path` (§3.1) and use `/`.
- Lawful disk shape: `<plane_or_region>/proto/<site>/<site>.rg` (micro `.rg` under `proto/<site>/_topo_*/` when fractured; §1.2.6). Path fields that name the file use full `repo_root_relative_path` (example `foo/proto/foo_bar_baz/foo_bar_baz.rg`).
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
  - `"CROSS_PLANE_CONNECTOR"` — cross-plane via a registered 1-to-1 connector.
  - `"EXTERNAL"` — third-party or language standard library.
- `bond_id`: `"NONE"` for `LOCAL_SITE` and `EXTERNAL`; otherwise the `edge_id` from `PLANE_PRG` `[[intra_plane_edges]]` or the `connector_id` from `SPACE_PRG` `[[cross_plane_connectors]]`. Whitelist alone is insufficient for cross-site rows (`§1.1.2`). Port and connector are not one role (`§1.1.3`).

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
target = "baz/impl/baz_rec_shape/record_shape.ext"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "connector_foo_to_baz"
reason = "Read inert shared field catalog through the registered connector."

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

- The registered SSOT is a **plane** (`PLANE_PRG`, id `@P_<...>`). It owns shared inert contracts: names, field catalogs, DTO / value shapes, enums, type aliases, opaque handle *types*, and declarative descriptors used for cross-plane alignment.
- It is not SPACE, not an inter-plane connector, and not an intra-plane port or adapter role. Calling SSOT a connector conflates plane and edge (`§1.1.3`).
- Another plane that needs those shapes MUST import them through a registered 1-to-1 **connector** (`source_kind = "CROSS_PLANE_CONNECTOR"` on the consumer `.rg`). Direct cross-plane AST import remains `ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION` (`§1.1.2`).
- A connector may carry type / shape / name alignment only. It must not smuggle shared function pointers, behavioral entry points, or mutable global registries hung off SSOT artifacts.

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
.trg = machine-only span index for Checker and Repair
  sole lawful span lookup (no AST parse; no repository search for spans)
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
- Lawful disk shape: `<plane_or_region>/proto/<site>/<site>.trg` beside the site `.rg`; one micro `.trg` per fractured impl leaf under `proto/<site>/_topo_*/` (Part 2 for fracture order). Stored path fields use full `repo_root_relative_path` (example `foo/proto/foo_bar_baz/foo_bar_baz.trg`).
- Reject shape: a `.trg` that drops a key or substitutes a human summary for a column is malformed.

### Paradigm

`[header]`, all required:

- `schema_version`: `"1.8"` (`.trg` schema; not app version; not `.rg` revision).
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
- `bond_id`: `"LOCAL"` | `[[intra_plane_edges]].edge_id` | `[[cross_plane_connectors]].connector_id` | `"UNDECLARED"` (reject). CONNECTOR ≠ site role (§1.1.3).
- `resolution`: `"explicit"` | `"implicit"`.
- `mechanism`: base set `{direct_call, type_coercion, operator_overload, metaprogramming, lifecycle_hook, dynamic_dispatch, state_access}` (+ plane vocabulary).
- `target_file`: `repo_root_relative_path` openable by Checker/Repair (`"EXTERNAL"` => local binding file).
- `target_start_line`, `target_end_line`: inclusive; require `1 <= start <= end`.

`"FRAMEWORK"` rows: `resolution = "implicit"`, `mechanism = "lifecycle_hook"`; `caller_symbol` / `caller_file` = mounted site module on the `.rg`.

Example shape (non-normative):

```toml
[header]
schema_version = "1.8"
trg_id = "trg_foo_bar_baz_001"
rg_ref = "foo/proto/foo_bar_baz/foo_bar_baz.rg"
site_id = "foo_bar_baz"
law_rank = 0
lang = "cpp"
source_digest = "sha256:0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"

[[edges]]
edge_id = "e001"
caller_symbol = "foo_bar_baz::run"
caller_file = "foo/impl/foo_bar_baz/foo_bar_baz.cpp"
caller_line = 42
callee_symbol = "foo_bar_baz::step"
callee_site = "foo_bar_baz"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "foo/impl/foo_bar_baz/foo_bar_baz.cpp"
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
