---
name: rg-shared-gate-and-lawpack
description: "RFC 1.9 Chapter 3.0 shared gate and plane_law_pack skill. Load before bootstrapping a SPACE or PLANE, authoring any top PLANE_PRG plane_law_pack (sections 0-6 and embedded rg_vocabulary/trg_vocabulary), checking valid_read, or running .rg/.trg pair-scan pre-checks."
---

## Chapter 3.0 Shared paradigm rules (gate)

## Sec. 3.0.0 Plane law pack: required sections 0-6 and embedded vocabulary tables

Nouns `plane_law_pack` / required sections: Part 2. This clause states attributes and counts only. Carrier: the plane's top `PLANE_PRG` (`.prg`). TOML is the serialization format of that file, not a fourth control-file kind.

### Required sections 0-6 inventory

Every top `PLANE_PRG` named by `SPACE_PRG` `[[planes]].prg_path` or `[[cross_plane_connectors]].prg_path` MUST include all seven required sections below as in-file tables/sections. Missing any section => `ERR_INCOMPLETE_DOMAIN_LAW_SKILL` and blocks impl writes (`ERR_UNBOUND_PLANE_LAW_SKILL`).

Audit surface for "section covered": each section name below has its registered TOML table and keys **inside that top `PLANE_PRG`** per the canonical section 0-6 schema below. Empty arrays `[]` are lawful when a plane grants nothing or adds no notes (no-NULL). Inventing contract keys outside Universal Core and the registered section 0-6 schema below => `ERR_UNREGISTERED_CONTRACT_SYNTAX`.

| Section | Name | Must bind |
|---------|------|-----------|
| 0 | `contract_syntax_profile` | `prg_profile`, `rg_profile` (predicates + embedded `rg_vocabulary`), `trg_profile` (embedded `trg_vocabulary`), `core_non_derogation` |
| 1 | `naming_law` | Lawful impl leaf and export spelling for this plane |
| 2 | `ast_binding` | Host AST node map onto abstract `banned_ast` / port-DTO checks |
| 3 | `capability_whitelist` | Ambient capabilities the plane may grant sites |
| 4 | `domain_invariants` | Plane-wide invariants (including SSOT inert bindings when this is the SSOT plane) |
| 5 | `test_projection` | How this plane uses `test/` site mirrors for unit tests; optional AUTHORIZED acceptance projection after independent audit (Sec. 1.2.2 / Part 2). MUST NOT forbid `A_draft` R/W or run of `test/` while DRAFT. |
| 6 | `draft_fill_notes` | Plane-local fill constraints (not a second Lifecycle; no actor timeline) |

### Canonical section 0-6 TOML schema (registered in `Sigma_syntax`)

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
allowed_ambient_io = []            # subset of Sec. 3.2.0 ambient_io closed tokens

[domain_invariants]
rules = []                         # plane-wide normative invariant statements

[test_projection]
draft_test_rw = true               # MUST stay true (Sec. 1.2.2)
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
- Extensions may only **add** tokens or map host nodes onto existing abstract categories. They must not remove Universal Core tables or weaken Sec. 3.2.4 on the SSOT plane.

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

For Sec. 1.1.8 / Part 2, `valid_read` on a `.prg` or `.rg` means: file exists; TOML parses; required Core keys for that kind are present; `state` is in `{DRAFT, FRACTURE_VERIFY, AUTHORIZED}`; kind-specific registries match Sec. 3.1 / Sec. 3.2.0. For a **top** `PLANE_PRG` (the file at `SPACE_PRG` `[[planes]].prg_path` or `[[cross_plane_connectors]].prg_path`), required sections 0-6 MUST also be covered (Sec. 3.0.0 inventory). It does not mean AUTHORIZED. Paired `.trg` presence is governed by Sec. 3.0.1 (pair scan), not redefined here.

## Sec. 3.0.1 Contract file pair scan

Independent audit scans protocol files and requires `.rg` and `.trg` to appear as same-stem pairs.

```text
same_stem(.rg, .trg) is required
orphan .rg | orphan .trg => FATAL_ERR: ERR_ORPHAN_RG_TRG_PAIR
```

This scan does not waive Sec. 1.1.5. A directory that holds implementation remains governed by the contract union (owning `PLANE_PRG` census row + `.rg` + `.trg`) as Sec. 1.1.5 states it. This scan does not waive Sec. 1.2.6. A fractured impl leaf still gets a micro-contract `.rg` marked `FRACTURE_VERIFY` and a paired micro `.trg` with no `state` field, and the original site `.rg` stays the public boundary.
