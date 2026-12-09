---
name: rg-trg-paradigm
description: "RFC 1.9 Chapter 3.3 .trg paradigm skill. Load when bootstrapping (PENDING_IMPL), rebuilding (real SHA-256 and 12-key line spans), or auditing any .trg machine-only surgical span index file."
---

## Chapter 3.3 `.trg` paradigm

## Sec. 3.3.0 `.trg` machine-only surgical span index

### Principle

```text
.trg = machine-only surgical span index for independent post-freeze audit
  sole lawful span manifest paired 1:1 with .rg
.rg keeps surface contract and legal import paths
.trg indexes resolved uses of symbols already registered on the paired .rg
Fill: no omitted key; no comment-as-column; no prose row summary; repeated values required
caller_symbol on a .trg edge MUST be registered on the paired .rg (else outside Sec. 1.1.5 contract union)
Actor timing: Part 2
```


### Limits

- TOML v1.0. One `[header]` table and one `[[edges]]` array of tables. No `#[...]` and no `@...` attributes.
- Strings use double quotes. Paths are `repo_root_relative_path` (Sec. 3.1) and use `/`. File encoding is UTF-8.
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
- `law_rank`: non-negative integer; MUST be explicit (Sec. 1.1.0); SITE default write `0`; SHOULD match paired `.rg`.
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
- `bond_id`: `"LOCAL"` | `[[intra_plane_edges]].edge_id` | `[[cross_plane_connectors]].connector_id` | `[[ssot_bindings]].binding_id` | `"UNDECLARED"` (reject). CONNECTOR != site role (Sec. 1.1.3).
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
Plane trg vocabulary: embedded trg_vocabulary table in the top PLANE_PRG (Sec. 3.0.0 / Sec. 1.3.2)
MAY extend allowed strings for mechanism | bond_id | callee_site
MAY map host syntax onto the twelve edge columns
MUST NOT add a thirteenth edge key
Token absent from base set and from this table => reject
Embedded table MUST exist even when extension lists are empty
bond_id null tokens: .trg LOCAL | UNDECLARED; .rg imports NONE for LOCAL_SITE | EXTERNAL
```
