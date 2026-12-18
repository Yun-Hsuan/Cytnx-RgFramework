---
name: rg-prg-paradigm
description: "RFC 1.9 Chapter 3.1 .prg paradigm skill. Load when minting, editing, or validating any .prg file (proto/root_space_bind.prg SPACE_PRG, Domain/Connector/SSOT top PLANE_PRG, or nested DDD [[subplanes]] PLANE_PRG)."
---

## Chapter 3.1 `.prg` paradigm

## Sec. 3.1 `.prg` fill paradigm

### Principle

```text
.prg = census and routing only
  no Hoare budgets, effect axes, or line spans
prg_kind in {SPACE_PRG, PLANE_PRG} (Sec. 1.2.1)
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

### Lawful disk homes & cardinality (see Sec. 1.2.2 and Sec. 2.1)

Work contracts live under `<space_root>/proto/` (ADDRESS+DUTY). Work `<rel>` mirrors to `<space_root>/impl/<rel>` and `<space_root>/test/<rel>`. Boundary gate `.rg`/`.trg` live under `<space_root>/boundary/proto/` when that world exists. `boundary/` is not in the work trinity mirror.

```text
SPACE_PRG (1 per SPACE): <space_root>/proto/root_space_bind.prg; 0 (.rg,.trg) pairs directly at that proto/ root.
PLANE_PRG (1 per Domain, SSOT, Connector, or nested DDD subplane dir under work proto/):
  <space_root>/proto/<rel>/<region_stem>.prg; (.rg,.trg) pairs == len([[sites]]).
_topo_* : 0 .prg; N (.rg,.trg) pairs 1:1 with fracture leaves under work proto/<rel>/_topo_*/.
boundary gate: <space_root>/boundary/proto/... paired .rg/.trg when that world exists (not a .prg kind).
```

### Paradigm -- `SPACE_PRG`

SPACE_PRG censuses Domain/SSOT/Substrate Planes (`[[planes]]`), 1-to-1 CONNECTOR_PLANEs (`[[cross_plane_connectors]]`), optional lightweight directed read-only SSOT type-reference bindings (`[[ssot_bindings]]`), optional SPACE-root entry hubs (`[[root_entry_hubs]]`), mandatory hard-acceptance companion (`[[boundary]]`), and optional child SPACES (`[[child_spaces]]`; absent or `[]` => Leaf). It MUST NOT declare `[layout]`, Sites, or PORT edges.

`[identity]` required:

- `schema_version = "1.9"`
- `schema_type = "PRG"`
- `prg_kind = "SPACE_PRG"`
- `law_rank` -- non-negative integer; MUST be explicit (Sec. 1.1.0); greater wins on same mount
- `state` -- draft-facing `{DRAFT, FRACTURE_VERIFY, AUTHORIZED}` (who may set: Part 2)
- `human_audit` -- `PENDING` or Tier 0 record (Sec. 3.2.3)
- `cka_binding` table: `domain`, `aggregate`, `action` (SPACE-level anchor); optional `cka_id` MUST equal `domain.aggregate.action`

`[[planes]]` required columns:

- `plane_id` -- `@P_<snake_case_id>`
- `cka` -- top `PLANE_PRG` anchor
- `prg_path` -- `repo_root_relative_path` under `proto/` of the top `PLANE_PRG` (carries sections 0-6; Sec. 3.0.0)
- `default_lang` -- language tag for that plane
- `intent` -- short routing intent

`[[cross_plane_connectors]]` required columns (physical 1-to-1 Connector Planes `H_conn(i<->j)` for `Domain <-> Domain`):

- `connector_id`, `from_plane`, `to_plane`, `prg_path`, `default_lang`, `intent`

`[[ssot_bindings]]` (optional; `[]` or omitted when no SSOT plane) required columns per row (lightweight read-only directed authorization edge; zero physical Connector Plane directory or `PLANE_PRG`):

- `binding_id` -- unique edge identifier cited as `.rg` / `.trg` `bond_id`
- `from_plane` -- consuming Domain or Connector plane (`plane_class in {"DOMAIN", "CONNECTOR"}`; `@P_ssot` forbidden)
- `to_ssot_plane` -- target plane registered in `[[planes]]` whose `PLANE_PRG` has `plane_class = "SSOT"`
- `intent` -- short read-only type-reference intent

`[[root_entry_hubs]]` (optional; `[]` or omitted when no root entrypoints) required columns per row (fractal SPACE-root trampoline or inert repo metadata; binds strictly to `target_plane`, never to internal `SITE` CKAs; Sec. 1.2.2):

- `hub_id` -- unique hub identifier
- `root_path` -- `repo_root_relative_path` at `<repo_root>/` (e.g. `"CMakeLists.txt"`, `".github/workflows/ci.yml"`, `".gitignore"`)
- `hub_kind` -- closed enum `"DELEGATE_HUB" | "INERT_META"`
- `target_plane` -- registered `@P_<plane_id>` for `"DELEGATE_HUB"` (delegates 1-way into `impl/<target_plane>/`); `"NONE"` for `"INERT_META"`
- `intent` -- short delegation or metadata intent

`[[boundary]]` (mandatory; cardinality = 1) required columns:

- `boundary_id` -- `@B_<snake_case_id>`
- `boundary_path` -- `repo_root_relative_path` to the companion root (`"boundary/"` for root Leaf; `"spaces/<id>/boundary/"` for child)
- `intent` -- short hard-acceptance intent

`[[child_spaces]]` (optional; absent or `[]` => Leaf) required columns per row:

- `space_id` -- `@S_<snake_case_id>`
- `space_class` -- closed enum `"DOMAIN" | "CONNECTOR" | "SSOT"`
- `space_path` -- `repo_root_relative_path` (`spaces/<snake_id>/`)
- `prg_path` -- `repo_root_relative_path` to that child SPACE_PRG
- `intent` -- short routing intent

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

### Paradigm -- `PLANE_PRG` (Domain, SSOT, Connector, or nested DDD subplane region)

`[identity]` required:

- `schema_version = "1.9"`
- `schema_type = "PRG"`
- `prg_kind = "PLANE_PRG"`
- `plane_class` -- closed enum `"DOMAIN" | "CONNECTOR" | "SSOT"` (all three obey identical `PLANE_PRG` fractal governance)
- `law_rank` -- non-negative integer; MUST be explicit (Sec. 1.1.0)
- `plane_id` -- matches SPACE `[[planes]].plane_id` (or `@P_<connector_id>` for a Connector Plane)
- `state`, `human_audit`
- region `cka_binding` (`domain` / `aggregate` / `action`); optional `cka_id` MUST equal `domain.aggregate.action`
- `parent_cka` -- `"NONE"` at the plane root; otherwise the parent region's cka

`[layout]` required (each value is `repo_root_relative_path` mirroring `<rel>` across `proto/`, `impl/`, `test/`):

- `proto_dir`, `impl_dir`, `test_dir`

`[[subplanes]]` (may be `[]`; arbitrary DDD nesting depth allowed):

- child region `cka`, `prg_path` (`repo_root_relative_path` under `proto/`), `intent`

`[[sites]]` required columns per row:

- `cka_binding` (`domain`, `aggregate`, `action`); optional `site_cka` alias MUST equal `domain.aggregate.action`
- `role` -- closed enum in `{DOMAIN_CORE, PORT, ADAPTER}` (Sec. 1.2.7; not Terms L1 edge geometry). A `plane_law_pack` may forbid a subset; it MUST NOT add a fourth role or an inter-plane CONNECTOR (Sec. 1.1.3).
- `impl_file`
- `interface_file` or `"NONE"`
- `rg_file`, `trg_file` -- each `repo_root_relative_path` under `proto/`
- `topo_subdir` or `"NONE"`
- `intent`

Protocol / site stem for the row is `domain + "_" + aggregate + "_" + action` (Sec. 1.2.6). It is not derived from `impl_file` by case-folding.

`[[intra_plane_edges]]` required columns:

- `edge_id`
- `edge_kind = "PORT"` (sole lawful intra-plane edge kind for all Sec. 1.1.1 cross-site pairs, regardless of endpoint `role`; `ADAPTER` is a site `role`, not an edge kind)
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

`plane_law_pack` (required sections 0-6 on the top `PLANE_PRG`) may forbid a subset of `{DOMAIN_CORE, PORT, ADAPTER}` and tighten naming. It must not add a fourth site role, add a second intra-plane `edge_kind`, add a third `.prg` kind, place connectors on `PLANE_PRG`, or mint per-site `.prg` files. Every top `PLANE_PRG` (`[[planes]].prg_path` and `[[cross_plane_connectors]].prg_path`) MUST cover sections 0-6 (Sec. 3.0.0).
