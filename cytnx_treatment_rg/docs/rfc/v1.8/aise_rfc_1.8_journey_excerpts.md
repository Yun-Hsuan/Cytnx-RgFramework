# AISE RFC 1.8 — Journey / pedagogy excerpts

**Status: DO NOT LOAD as living law / NOT a test oracle / UNREGISTERED / NOT for Tier 0 registration.**

Agents running design or local tests MUST use `aise_rfc_1.8.md` only (via `rg-00`). This file is a verbatim extract library. Do not treat excerpts here as fill menus, as a second Core, or as workflow order.

Each block is copied without rewrite. `from:` names the prior home in `aise_rfc_1.8.md`.

---

## from: Chapter 1.2 header (retired Chapter II)

Source file (archived pre-1.8): `docs/rfc/archive/rules_pre_1.8_registration/rg-02-constitutional-norms.mdc`
Registered identity: `doc_id = rg_02_constitutional_norms`, `tier = TIER_2_CONSTITUTION`, `mutability = LOW_FREQ_EXTENSIBLE`.

These norms are required in every conforming system. Enumerations below are canonical archetypes, not closed ceilings. Extension follows the Delegation Ordinance and requires TIER_0_HUMAN AUTHORIZED lock. No extension may derogate Tier 1 (rg-01).

Terms: Layer 1 geometry and Layer 2 control-file kinds keep the meanings fixed above.

---

## from: Chapter 1.3 header (retired Chapter III)

Source file (archived pre-1.8): `docs/rfc/archive/rules_pre_1.8_registration/rg-03-delegation-ordinance.mdc`
Registered identity: `doc_id = rg_03_delegation_ordinance`, `tier = TIER_4_PARADIGM`, `mutability = META_NORMATIVE`.

This chapter is the always-loaded anchor for how `.prg`, `.rg`, and `.trg` are specialized per **plane**. The full directive catalog (`Sigma_syntax`) is the Root Syntax Codex and is loaded on demand. Plane-local emphasis, naming, AST binding, capabilities, invariants, tests, and draft steps live in that plane_law_pack (Slots 0-6), not in this chapter.

This ordinance does not derogate rg-01 or rg-02 except where this draft's Terms table and Appendix Z explicitly mark a pending registration.

---

## from: §1.3.1 lead-in (retired C.1; partial)

This ordinance states the principle only. Concrete Core table and field shapes live in the paradigm chapters:

---

## from: §1.3.3 wording (retired C.3)

NOT in this always-loaded chapter:

---

## from: Part 2 header (retired Part L)

Status: UNREGISTERED extension. This part is the **only** normative process timeline in this draft. Definitions in A.6–A.8 remain; triad/`test/` path rights are B.2. After this part, Part B must not re-teach workflow.

---

## from: Part 3 header (retired Part B)

Status of every clause in this part: UNREGISTERED in the three rule files. No process timeline here (see Part L). Fill order in this part: `.prg` (B-P.0), then `.trg` (B-X.0), then `.rg` (B-X.2), then delegation schemas (B-D.0). Part A C.1 is the non-waivable Core principle; full Core shapes are these paradigm chapters.

---

## from: §2.6 Alive path lead-in (retired L.6)

This chapter forbids **dead ends** for `A_draft`. First-round census and `.rg` values are structured guesses. Imperfection is expected. The loop shape may resemble vibe coding; the difference is that the guess surface is protocol (census / `.rg`), which opens the contract black box—it does **not** cancel iteration.

---

## from: §3.3.0 Principle (retired B-X.0; pre-compress)

`.trg` is a machine-only span index for Checker and Repair. It is not a human review surface (humans read `.prg` and `.rg`; see Part L). Checker and Repair do not parse the language AST and do not search the repository; the `.trg` is the only legal span lookup. `.rg` keeps the surface contract and legal import paths. `.trg` flattens the resolved use of each symbol the `.rg` already registered, including implicit coupling.

Fill discipline: no pretty-print, no omitted key, no comment substituted for a column, no prose summary of a row. Repeated values across rows are required.

A.5 residual annihilation still deletes impl symbols outside the contract union. A `.trg` edge whose `caller_symbol` is registered on the paired `.rg` is inside that union.

---

## from: §3.2.0 Principle (retired B-X.2; pre-compress)

`.rg` is the human-readable surface contract: identity (including Core `role` and structured `cka_binding`), legal imports, exported symbols, declarative algorithm budgets, memory and effect axes, and the boundary failure channel. `role` and `cka_binding` must match the owning `PLANE_PRG` census row (B.2). It does not record line spans (those belong in `.trg`, B-X.0). Actor timing for who writes or authorizes `.rg` is Part L only.

`.trg` carries neither `state` nor `human_audit`. Pairing attributes: `rg_ref` + `site_id` (same-stem under `proto/<site>/`).

Draft-facing `state` values on `.rg` are only `{DRAFT, FRACTURE_VERIFY, AUTHORIZED}`. Lawful writers of each value: Part L. Purge sentinel is outside draft-facing alphabet (Part L.4).

---

## from: §3.1 Principle (retired B-P.0; pre-compress; already near-N)

`.prg` is census and routing only. It does not carry Hoare budgets, effect axes, or line spans. Exactly two kinds (B.1): `SPACE_PRG` | `PLANE_PRG`. Sites are not `.prg` files. Actor timing: Part L.

---

## from: §3.3.0 Paradigm long glosses (retired B-X.0; pre-compress)

- `schema_version`: `.trg` schema version. This draft uses `"1.8"`. It is not the application version and not the `.rg` revision.
- `trg_id`: repository-unique primary key, minted once and kept for the life of this file.
- `rg_ref`: `repo_root_relative_path` of the one `.rg` whose registered symbols this file indexes.
- `site_id`: site directory stem, the same stem as under that region's `proto/<site>/`.
- `law_rank`: non-negative integer; MUST be explicit (H.0). New SITE files use `0` unless the project sets otherwise. SHOULD match the paired `.rg` `law_rank`.
- `lang`: language tag of the entry source named by that `.rg`, such as `"cpp"`, `"python"`, `"rust"`, or `"ts"`.
- `source_digest`: `sha256:` plus the hex digest of that entry file. A mismatch discards every edge and requires a rebuild.

`.trg` MUST NOT derogate the paired `.rg` surface-contract semantics by raising `law_rank` above that `.rg` or by any other header device. Span index follows `.rg`; it does not outrank it.

`[[edges]]`, all required on every row:

- `edge_id`: unique inside the file. With `trg_id`, the row key.
- `caller_symbol`: symbol that contains the trigger, already registered on `rg_ref`. A module-level trigger uses the module symbol.
- `caller_file`: `repo_root_relative_path` of the file that contains the trigger.
- `caller_line`: one 1-based line where the callee is named, or where the implicit trigger is written. One line, not a range.
- `callee_symbol`: symbol that actually runs or is accessed after overload and override resolution. Not the unresolved spelling at the call site when a final symbol exists.
- `callee_site`: owner of `callee_symbol`. Same site repeats `[header].site_id`. Third-party uses `"EXTERNAL"`. A runtime mount with no local caller uses `"FRAMEWORK"`.
- `bond_id`: boundary this edge crosses. `"LOCAL"` when `callee_site` equals `[header].site_id`. A cross-site edge inside one plane uses the `edge_id` from owning `PLANE_PRG` `[[intra_plane_edges]]` (PORT/ADAPTER). A cross-plane edge uses the `connector_id` from `SPACE_PRG` `[[cross_plane_connectors]]`. If the edge leaves the site and no declaration names it, `"UNDECLARED"`. The checker rejects `"UNDECLARED"`. Port and connector are not one role (`A.3`).
- `resolution`: `"explicit"` when that caller line names `callee_symbol`. `"implicit"` when the callee is reached without that name appearing there.
- `mechanism`: trigger kind. Independent of `resolution`. Base vocabulary: `direct_call`, `type_coercion`, `operator_overload`, `metaprogramming`, `lifecycle_hook`, `dynamic_dispatch`, `state_access`.
- `target_file`: `repo_root_relative_path` the checker or repair agent may open. For `"EXTERNAL"`, the local binding file, not the package source.
- `target_start_line` and `target_end_line`: inclusive slice in `target_file`. The checker accepts the row only when `1 <= target_start_line <= target_end_line`.

`"FRAMEWORK"` rows use `resolution = "implicit"` and `mechanism = "lifecycle_hook"`. `caller_symbol` is the module symbol registered on the `.rg`. `caller_file` is the site file the runtime mounts.

Base `mechanism` vocabulary, common to every plane:

- `"direct_call"`: ordinary explicit function or method call.
- `"type_coercion"`: implicit conversion or implicit constructor.
- `"operator_overload"`: operator overload.
- `"metaprogramming"`: macro, decorator, or template expansion.
- `"lifecycle_hook"`: construction, destruction, enter, exit, or static initialization.
- `"dynamic_dispatch"`: virtual call, trait object, callback, or event hook.
- `"state_access"`: cross-scope global, cache, or singleton read or write.

Example shape (machine-only; not for human review):

---

## from: §3.3.0 Delegation path lead-in (retired B-X.0; pre-compress)

The base chapter does not contain language mappings. One plane ordinarily has one syntax, so the extra tokens live once under that plane, inside its `proto/` tree. Stored path is `repo_root_relative_path`:

`<plane_dir>` is the directory registered for `@P_<plane>` under `repo_root`. The file is not a site trinity. It is the plane token list. The three-segment CKA stem rule in B.3 does not apply to this filename. The parent plane's `contract_syntax_profile` records this path through `trg_profile.vocabulary_path` (C.2).

The vocabulary file uses the same TOML scalar rules. It may only add allowed strings for `mechanism`, `bond_id`, and `callee_site`, plus a map from that plane's syntax onto the existing twelve edge columns. It must not add a column. A site `.trg` under that plane that uses a token absent from the base list and absent from this file is rejected. If the plane uses only the base vocabulary, the file still exists and its extension lists are empty, so the checker has a closed list to load.

`bond_id` dialect note: on `.trg` edges, same-site uses `"LOCAL"` and an undeclared cross-boundary edge uses `"UNDECLARED"` (rejected). On `.rg` imports, local/external rows use `bond_id = "NONE"`. Same concept; different null tokens.


---

## from: Appendix Z (full pre-thin ledger; verbatim; pre-§ renumber)

# Appendix Z. Conflict ledger, target Core, and open gaps

Status: editorial inventory for this draft. Not a sealed rule. UNREGISTERED / not living law.

Journey/pedagogy excerpts: `aise_rfc_1.8_journey_excerpts.md` (UNREGISTERED).

**Always-on / archive split (G1):** Live always-on carrier is only `.cursor/rules/rg-00-rfc18-design-pointer.mdc` (points here). Pre-1.8 `rg-01` / `rg-02` / `rg-03` were **moved** to `docs/rfc/archive/rules_pre_1.8_registration/` so other chats are not loaded with recursive-SPACE / `SITE_PRG` geometry. Delete that archive only after RFC 1.8 is registered into formal rules **and** corresponding skill tests pass. Until registration, **do not** treat archived sealed wording as living law inside this RFC body.

**Retired plane-law aliases:** workflow "Tier 3" / `tier3_law_ref` / `tier3_law_pack` / `law_manifest` = `plane_law_pack` / `law_pack_ref` (Part L). Part A Tier 1 / Tier 2 constitutional labels and `TIER_0_HUMAN` are unchanged.

Not a copy source: `docs/rfc/aise_rfc_1.7.md` (historical draft; clauses not imported).

Sealed title / admission vocabulary swept from Part A (informative only): A.1 sealed title was "Intra-Space Virtual Bond"; B.0 sealed spoke recursive SPACE vertices; B.8 sealed used SPACE_ADMISSION for every orthogonal vertex (living law is PLANE_ADMISSION + frozen token `ERR_SPACE_ADMISSION_VIOLATION`).

Frozen token notes: `ERR_SPACE_ADMISSION_VIOLATION` means plane-admission violation; `ERR_UNMAPPED_SSOT_PLANE` — SSOT is a plane, not SPACE. Byte-stable until a later rename wave.

Retired table name: Part B `[effects]` → `[memory_and_effects]` (ownership + `banned_ast` with effect axes).

## Z.1 Ontology conflict (PRIMARY)

| Sealed rules (rg-01 / rg-02) | This RFC 1.8 draft |
|------------------------------|--------------------|
| SPACE = every orthogonal vertex; recursive child `SPACE_PRG` | SPACE = one project root only |
| `@P_<id>` names a SPACE | `@P_<id>` names a **plane** |
| Inter-**space** connector | Inter-**plane** connector on `SPACE_PRG` only |
| Two `.prg` kinds: `SPACE_PRG`, `SITE_PRG` | Two kinds: `SPACE_PRG`, `PLANE_PRG` only |
| Per-site `.prg` (`SITE_PRG`) | Site = `.rg` + `.trg` + census row; **no** `SITE_PRG` |
| `DIR_PRG` / older B-P.0 site paradigms | **Superseded**; not normative (`prg_kind ∈ {SPACE_PRG, PLANE_PRG}` only in Terms) |
| Planes nest as child spaces | Distinct `@P_` plane_ids do not nest; nested **folders** under one plane are isomorphic `PLANE_PRG` regions of the same `plane_id` |

Editorial (not agent obligations): archived recursive-SPACE / `SITE_PRG` / `DIR_PRG` wording is reference-only until registration. Normative agent path uses Terms formal restrictions only. Frozen `ERR_*` identifiers that still contain historical SPACE/PLANE syllables remain byte-stable until a later rename wave.

## Z.2 Other hard / soft conflicts

0. **Terms layers** — Terms are top-down: Layer 1 geometry (no file kinds); Layer 2 control files (`SPACE_PRG` / `PLANE_PRG` as `.prg` kinds; SITE listed by `PLANE_PRG`, no site `.prg`); field schemas stay in paradigm chapters. Normative prose is noun→definition→constraint; migration chatter stays in this appendix.
0b. **H.0 precedence** — sealed H.0 uses filename order `rg-01 > rg-02 > rg-03 > …`. This draft: mount on Terms geometry + same-node `law_rank` (higher wins; required explicit; SITE default write `0`); no flat filetype ladder; sibling PLANEs not ranked by H.0 (A.2).
1. **C.1 vs B-X.2** — **aligned in this draft**: C.1 keeps the non-waivable Core principle only; full `.rg` Universal Core tables live solely in B-X.2 (inventory mirror: Z.3). Older short field lists and sealed rg-03 copies are migration history, not a second fill menu.
2. **`rg_profile` shape** — resolved in this draft as a composite: `predicates` + `vocabulary_path` (C.2). Sealed rg-03 still describes predicates only; `trg_profile` in sealed rules still lists lineage fields.
3. **`.trg` state / `target_node` / `UPSTREAM_LINKS` / `LAST_AUTHORIZED_HASH`** — deleted from this draft; sealed C.1 still lists them.
4. **B.6 / B.7** — amended vs sealed (no site `.prg`; micro `.trg` no state; undeclared edge reject; trinity = census + `.rg` + `.trg`).
5. **B.7 Hoare vs C.2 / B-X.2** — Hoare named on `.rg`; profile may prohibit; B-X.2 uses empty `[]` when off.
6. **`bond_id` dialects** — `.trg`: `LOCAL` / `UNDECLARED`; `.rg`: `NONE` for local/external (documented under B-X.0).
7. **SSOT** — plane in this draft; frozen error token `ERR_UNMAPPED_SSOT_PLANE` kept.
8. **A.2 whitelist-only** — sealed prose allowed intra-plane import under whitelist alone; this draft requires whitelist **and** registered `[[intra_plane_edges]]` for Site↔Site coupling.
9. **Layout triad + unit tests** — sealed `impl/`+`proto/` and sealed A.9 "Decoupled Test Lattice". This draft: **B.2** integrates `proto/`+`impl/`+`test/` paths with unit-test rights (`A_draft` MAY R/W and run `test/<site>/` after A.8; tests must not auto-rewrite AUTHORIZED proto).

## Z.3 `.rg` Universal Core inventory (mirror of B-X.2; not a second home)

C.1 does not copy this table. Every `.rg` MUST carry these tables as defined in B-X.2 (no soft merge with product nouns). Formal `rg-03` / `Sigma_syntax` registration still cites B-X.2 as the shape authority.

| Table | Core fields |
|-------|-------------|
| `[identity]` | `schema_type`, `state`, `law_rank`, `target_node`, `role`, `site_id`, `human_audit`, `cka_binding.{domain,aggregate,action}` |
| `[[allowed_imports]]` | `target`, `reason`, `source_kind`, `bond_id` |
| `[[interfaces]]` | `symbol`, `inputs`, `outputs`, `intent` (Hoare `requires`/`ensures`/`invariant` remain Profile) |
| `[algorithm]` | `strategy`, `time_complexity`, `space_complexity` |
| `[memory_and_effects]` | `memory_policy`, `ownership_model`, `global_state`, `mutation`, `ambient_io`, `banned_ast` |
| `[failure_mode]` | `mode`, `error_domain` |

`role` is an intra-plane architectural token whose lawful set comes from the plane pattern / `plane_law_pack` (B-X.2 / C.2); it is not a Terms L1 geometry enum. Census equality for `role` and `cka_binding` is normative in B.2 / B-X.2.

## Z.4 Open gaps (remaining after Part L / B-P.0 / B-D.0)

Landed in this draft wave: Part L census-first Lifecycle; **L.6 Alive path**; **B.2 triad paths + unit-test rights**; Terms Layer 1/2 + normative prose; **H.0 mount + `law_rank`** (replaces filename ladder); B-P.0 / B-X.0 / B-X.2 `law_rank` identity keys; B-P.0 `SPACE_PRG` + isomorphic `PLANE_PRG` census; B-X.2 `role` + structured `cka_binding`; A.2 whitelist+edge; B-D.0 Slots 0–6 + vocabulary schemas.

Still open:

- `Sigma_syntax` promotion procedure and catalog versioning
- Purge sentinel carrier (concrete name, storage, wave rotation) — **Checker-scope; deferred**; not a draft/collaboration Lifecycle topic (L.4 states the rule without a carrier)
- OPAQUE_HANDLE lifetime — when needed (often UI/front-plane ports): **plane-local `.rg` extension** on that plane's designated path (`plane_law_pack` / vocabulary); **not** Universal Core; **not** `.trg` span index
- `source_digest` vs sealed `LAST_AUTHORIZED_HASH` mapping
- Rename wave for frozen `ERR_*_PLANE_*` / `ERR_SPACE_ADMISSION_VIOLATION` / `ERR_SPACE_SITE_PRG_KIND_MISMATCH` identifiers (optional later)
- Registration of Part L + paradigms into formal `rg-01` / `rg-02` / `rg-03` (replaces `rg-00-rfc18-design-pointer`; then archive may be deleted after skill tests pass)

## Z.5 Retired Appendix Z evacuation (moved out of living RFC 1.8)

Evacuated verbatim from the former Appendix Z of `aise_rfc_1.8.md` (not living law; DO NOT LOAD as a test oracle):

### Section ID migration (retired letter codes)

| Retired cite | New cite |
|--------------|----------|
| Part A | Part 1 Constitution |
| Chapter I / H.0 / A.1–A.8 | Chapter 1.1 / §1.1.0–§1.1.8 |
| Chapter II / B.0–B.8 | Chapter 1.2 / §1.2.0–§1.2.8 |
| Chapter III / C.0–C.3 | Chapter 1.3 / §1.3.0–§1.3.3 |
| Part L / L.1–L.6 | Part 2 / §2.1–§2.6 |
| Part B (paradigm) / B-P.0 | Part 3 / §3.1 |
| B-X.0 / B-X.1 | §3.3.0 / §3.0.1 |
| B-X.2–B-X.6 | §3.2.0–§3.2.4 |
| B-D.0 | §3.0.0 |
| Part 3 internal reorder (shared gate + three file kinds) | §3.0.0–§3.0.1, §3.1, §3.2.0–§3.2.4, §3.3.0 |
| `law_pack_ref` / `Slot` / standalone `*.toml` vocab file narrative | Retired: `plane_law_pack` = required sections 0–6 in top `PLANE_PRG`; embedded vocab tables (§2.2 / §3.0.0) |

### Open gaps snapshot at Appendix Z removal

- `Sigma_syntax` promotion procedure and catalog versioning
- Purge sentinel carrier (concrete name, storage, wave rotation) — **Checker-scope; deferred**; not a draft/collaboration Lifecycle topic (§2.4 states the rule without a carrier)
- OPAQUE_HANDLE lifetime — when needed (often UI/front-plane ports): **plane-local `.rg` extension** via that plane's top `PLANE_PRG` pack / embedded vocabulary; **not** Universal Core; **not** `.trg` span index
- `source_digest` vs sealed `LAST_AUTHORIZED_HASH` mapping
- Rename wave for frozen `ERR_*_PLANE_*` / `ERR_SPACE_ADMISSION_VIOLATION` / `ERR_SPACE_SITE_PRG_KIND_MISMATCH` identifiers (optional later)
- Registration of Part 2 + paradigms into formal `rg-01` / `rg-02` / `rg-03` (replaces `rg-00-rfc18-design-pointer`; then archive may be deleted after skill tests pass)


