# RFC 1.9 Internal Checker, Repair & Tier-0 Enforcement Specification

**Access Class:** `TIER_0_HUMAN`, `A_checker`, and `A_repair` runtime harnesses ONLY.
**Epistemic Isolation:** **DO NOT LOAD** into `A_draft` context windows, always-on rules, or on-demand paradigm skills. `A_draft` MUST observe only the three-value state alphabet `{DRAFT, FRACTURE_VERIFY, AUTHORIZED}` and opaque post-freeze independent audit (zero knowledge of `A_checker` / `A_repair` internals or purge sentinels).

---

## 1. Purge Sentinel (State Epistemic Isolation Enforcement)

- **Purge sentinel**: a non-draft token outside `{DRAFT, FRACTURE_VERIFY, AUTHORIZED}` stamped by `TIER_0_HUMAN` on a forged or compromised `.prg` / `.rg` for `A_checker`-only matching.
- **Checker `valid_read` hook**: while agent-facing `valid_read` (`aise_rfc_1.9.md` Sec. 3.0.0) exposes only `{DRAFT, FRACTURE_VERIFY, AUTHORIZED}`, `A_checker`'s internal `valid_read` parser ALSO accepts the active purge sentinel so forged contracts are intercepted deterministically rather than discarded as parse noise.
- **Action on match**: when `A_checker` matches the active purge sentinel on any `.prg` or `.rg`, it executes **Purge** immediately and **MUST NOT** dispatch `A_repair`.
- **Carrier & rotation**: the active sentinel string and storage carrier remain `TIER_0_HUMAN` / `A_checker` operational scope and MUST NEVER appear in any file readable by `A_draft` or `A_repair`.

## 2. Same-Node `law_rank` Adjudication Algorithm

Cross-node precedence (`SPACE > PLANE > SITE`), Non-Derogation (`ERR_SUPREME_INVARIANT_DEROGATION`), and Tier-0 amendment sovereignty (`ERR_RBAC_PRIVILEGE_ESCALATION`) are defined in `aise_rfc_1.9.md` Sec. 1.1.0. When `A_checker` resolves two normative instruments mounted on the **same** node (`SPACE`, `PLANE`, or `SITE`), it executes:

```text
SAME_NODE_COMPARE(inst_A, inst_B):
  1. Require explicit non-negative integer law_rank on every .prg | .rg | .trg
       missing or invalid => FATAL_ERR: ERR_LAW_RANK_MISSING
  2. If inst_A.law_rank != inst_B.law_rank:
       higher integer law_rank wins (lower cannot derogate higher)
  3. If inst_A.law_rank == inst_B.law_rank:
       on SITE mount: compare governing .rg state (AUTHORIZED > FRACTURE_VERIFY > DRAFT)
       if still tied (or on SPACE / PLANE mount):
         => FATAL_ERR: ERR_LAW_RANK_TIE  (halt and escalate to TIER_0_HUMAN)
```

- Additionally, on any `SITE` pair, `.trg` `header.law_rank` MUST NOT exceed paired `.rg` `identity.law_rank` (`.trg` cannot outrank `.rg` surface semantics; `aise_rfc_1.9.md` Sec. 3.3.0).

## 3. Effective Authorization Double-Key Gate (Fail-Closed)

`A_checker` treats a `.prg` or `.rg` contract as legally effective `AUTHORIZED` **IFF BOTH** conditions hold simultaneously:

```text
1. state == "AUTHORIZED"
2. human_audit != "PENDING" and carries a non-empty TIER_0_HUMAN sign-off record
```

- If `state == "AUTHORIZED"` while `human_audit == "PENDING"` (or missing), authorization is **legally void**: `A_checker` executes **Fail-Closed halt** (flagging `ERR_RBAC_PRIVILEGE_ESCALATION`) and MUST NOT proceed with normal verification or dispatch `A_repair`.

## 4. `A_checker` & `A_repair` RBAC & Enforcement Workflow

Relocated out of `aise_rfc_1.9.md` (`Sec. 1.1.6`, `Sec. 1.1.7`, `Sec. 1.1.8`, `Sec. 1.2.5`, `Sec. 2.3`, `Sec. 3.0.1`, `Sec. 3.3.0`) to preserve full Actor Epistemic Isolation:

```text
INTERNAL RBAC:
  A_checker : R(proto/ where effective AUTHORIZED), R(impl/), WRITE(*) = FORBIDDEN
  A_repair  : R(proto/ where effective AUTHORIZED), R/W(impl/<rel> single site), WRITE(proto/) = FORBIDDEN
  A_checker | A_repair writing any .prg | .rg | .trg => FATAL_ERR: ERR_RBAC_PRIVILEGE_ESCALATION => TOTAL_ROLLBACK

LOCALIZED ENFORCEMENT WORKFLOW:
  1. Single-site sweep scope: AUTHORIZED check/repair is strictly single-site local (dim(site) << dim(draft_plane)).
     Missing contract => Fail-Closed abort and return site to DRAFT.
  2. Pre-AST pair scan: before AST parse, A_checker runs same_stem(.rg, .trg) scan (ERR_ORPHAN_RG_TRG_PAIR)
     and verifies .trg spans (no repository-wide search for spans).
  3. A_checker runs ONLY on legally effective AUTHORIZED contracts (Section 3) and rejects any .trg edge with
     bond_id == "UNDECLARED".
  4. A_repair runs ONLY on A_checker findings for a single AUTHORIZED site (R/W impl/<rel> only; WRITE(proto/) forbidden).
     - Entropy overflow guard: if LOC > L_max (800; ERR_ENTROPY_OVERFLOW_800), A_repair immediately loses repair privilege;
       site returns to A_draft for topological fracture (Sec. 1.2.6).
     - Digest drift after repair: if a repair edit changes entry bytes so source_digest no longer matches, A_checker
       rejects the .trg until A_draft rebuilds that site's .trg index only (proto/ stays frozen unless TIER_0_HUMAN reopens).
  5. SPACE-root entry hub audit: every file at <repo_root>/ outside {proto/, impl/, test/, boundary/, spaces/, VCS/IDE dotdirs} MUST match a
     SPACE_PRG [[root_entry_hubs]] row (else Sec. 1.1.5 annihilation / ERR_IMPL_PROTO_LAYOUT_VIOLATION). For DELEGATE_HUB,
     A_checker enforces thin-hub purity (no inline logic/control-flow => ERR_HUB_AST_VIOLATION), verifies downward delegation
     lands strictly inside impl/<target_plane>/, and rejects any reverse import from impl/ or test/ to <repo_root>/.
  6. Boundary / SPACE-recursion audit (Sec. 1.1.2c–e / Sec. 1.2.2 / Sec. 1.2.8): enforce FATAL_ERR rows below; no prose expansion.
```

## 5. Boundary FATAL_ERR rows

| Code | Trigger |
|------|---------|
| `ERR_BOUNDARY_MISSING` | no `[[boundary]]` or `boundary/` missing at handoff when duty requires |
| `ERR_BOUNDARY_SCALE_VIOLATION` | `@B` as fake work plane / under SPACE proto plane stem |
| `ERR_WORK_DEPENDS_ON_BOUNDARY` | work depends on `@B` |
| `ERR_BOUNDARY_CONNECTOR_CONFLATION` | `@B` as CONNECTOR |
| `ERR_LEGACY_GLOBAL_E2E_FORBIDDEN` | `test/e2e/` or `test/_integration/` as lawful home |
| `ERR_BOUNDARY_CONTENT_VIOLATION` | site-unit / work logic / unregistered suite under `boundary/` |
| `ERR_BOUNDARY_CONTRACT_HOME` | boundary gate `.rg`/`.trg` not under `boundary/proto/` |
| `ERR_BOUNDARY_WORK_MIRROR` | requiring work trinity to mirror `boundary/<rel>` |

## 6. SPACE recursion / materialization / connector-scale FATAL_ERR rows

| Code | Trigger |
|------|---------|
| `ERR_PATH_WITHOUT_CENSUS` | disk path without census address |
| `ERR_CENSUS_PATH_MISSING` | required census+duty inhabitant path missing at handoff |
| `ERR_EMPTY_WORLD` | world directory with no lawful inhabitant |
| `ERR_SPACE_CHILD_UNREGISTERED` | child path without `[[child_spaces]]` row |
| `ERR_BRANCH_DOMAIN_SITE_AT_ROOT` | Domain business site at Branch root |
| `ERR_CONNECTOR_SCALE_CONFLATION` | CONNECTOR_PLANE on SPACE edge or CONNECTOR_SPACE on plane edge |
| `ERR_CONNECTOR_PLANE_STATEFUL` | CONNECTOR_PLANE state or forbidden I/O |
| `ERR_CONNECTOR_SPACE_PAYLOAD_MUTATION` | payload field arith/business branch in CONNECTOR_SPACE |
| `ERR_CONNECTOR_SPACE_SOR` | CONNECTOR_SPACE hosts business SoR |
| `ERR_CONNECTOR_TTL_VIOLATION` | transport state past ACK/dead-letter |
| `ERR_CONNECTOR_ENVELOPE_VOCAB` | Envelope key outside closed vocab |
| `ERR_UNMAPPED_SSOT_SPACE` | Branch shared inert types across child Domain SPACES, no SSOT SPACE |
| `ERR_SSOT_SPACE_NOT_INERT` | SSOT SPACE not inert |
