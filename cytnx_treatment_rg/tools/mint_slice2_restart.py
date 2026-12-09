#!/usr/bin/env python3
"""Mint Slice-2 strangler contracts/mirrors. DRAFT only. ASCII."""
from __future__ import annotations

import os
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def write(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")


LAW_DOMAIN = '''
[contract_syntax_profile]
core_non_derogation = true

[contract_syntax_profile.prg_profile]
node_kind = "PLANE_PRG"
architectural_pattern = "ports_and_adapters"
allowed_roles = ["DOMAIN_CORE", "PORT", "ADAPTER"]

[contract_syntax_profile.rg_profile.predicates]
hoare_mode = "OPTIONAL"
algorithm_bounds = "REQUIRED"
banned_ast_policy = "REQUIRED"

[contract_syntax_profile.rg_profile.rg_vocabulary.extensions]
strategy_tokens = ["DECLARATIVE_CONFIG", "DELEGATE_ONLY", "EAGER_ONE_OP", "DENSE_BLAS_MATMUL", "NATIVE_INTEGER_MATMUL"]
banned_ast_categories = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]
memory_policy_tokens = []
ownership_model_tokens = []
failure_mode_subset = []

[contract_syntax_profile.rg_profile.rg_vocabulary.host_ast_map]

[contract_syntax_profile.trg_profile.trg_vocabulary.extensions]
mechanism_tokens = ["lifecycle_hook", "direct_call"]
bond_id_tokens = []
callee_site_tokens = []

[contract_syntax_profile.trg_profile.trg_vocabulary.column_map]

[naming_law]
impl_leaf_pattern = "<stem>.hpp"
export_spelling = "snake_case"
host_manifests = []

[ast_binding]
port_dto_check = "STRICT"
host_rules = ["NO_DIRECT_DOMAIN_DOMAIN_IMPORT"]

[capability_whitelist]
allowed_ambient_io = []

[domain_invariants]
rules = [
  "Slice-2 strangler only; no presentation/persistence.",
  "Illegal Domain-Domain AST import must fail closed.",
  "Build and test only under Pixi packaging env."
]

[test_projection]
draft_test_rw = true
acceptance_gate = "OPTIONAL"
notes = ["Unit mirrors under test/<plane>/<site>/."]

[draft_fill_notes]
notes = ["Matmul unlabeled CPU only; DRAFT state."]
'''.lstrip()

LAW_SSOT = '''
[contract_syntax_profile]
core_non_derogation = true

[contract_syntax_profile.prg_profile]
node_kind = "PLANE_PRG"
architectural_pattern = "ports_and_adapters"
allowed_roles = ["PORT"]

[contract_syntax_profile.rg_profile.predicates]
hoare_mode = "OPTIONAL"
algorithm_bounds = "REQUIRED"
banned_ast_policy = "REQUIRED"

[contract_syntax_profile.rg_profile.rg_vocabulary.extensions]
strategy_tokens = ["DECLARATIVE_DATA_ONLY"]
banned_ast_categories = ["SHARED_MUTABLE_GLOBAL", "STATIC_MUTABLE_STORAGE", "BEHAVIORAL_FUNCTION_BODY", "SINGLETON_REGISTRY", "AMBIENT_IO_CALL"]
memory_policy_tokens = []
ownership_model_tokens = []
failure_mode_subset = ["NOEXCEPT_TOTAL"]

[contract_syntax_profile.rg_profile.rg_vocabulary.host_ast_map]

[contract_syntax_profile.trg_profile.trg_vocabulary.extensions]
mechanism_tokens = []
bond_id_tokens = []
callee_site_tokens = []

[contract_syntax_profile.trg_profile.trg_vocabulary.column_map]

[naming_law]
impl_leaf_pattern = "<stem>.hpp"
export_spelling = "snake_case"
host_manifests = []

[ast_binding]
port_dto_check = "STRICT"
host_rules = ["SSOT_INERT_TYPES_ONLY"]

[capability_whitelist]
allowed_ambient_io = []

[domain_invariants]
rules = ["SSOT inert types only; zero runtime state."]

[test_projection]
draft_test_rw = true
acceptance_gate = "OPTIONAL"
notes = ["DUMMY OK for pure-type sites."]

[draft_fill_notes]
notes = ["Do not import Domain/Connector into SSOT."]
'''.lstrip()

LAW_CONN = '''
[contract_syntax_profile]
core_non_derogation = true

[contract_syntax_profile.prg_profile]
node_kind = "PLANE_PRG"
architectural_pattern = "ports_and_adapters"
allowed_roles = ["DOMAIN_CORE", "PORT", "ADAPTER"]

[contract_syntax_profile.rg_profile.predicates]
hoare_mode = "OPTIONAL"
algorithm_bounds = "REQUIRED"
banned_ast_policy = "REQUIRED"

[contract_syntax_profile.rg_profile.rg_vocabulary.extensions]
strategy_tokens = ["PROTOCOL_ADAPT", "DTO_PROJECT"]
banned_ast_categories = ["DOMAIN_BUSINESS_LOGIC", "SHARED_MUTABLE_GLOBAL"]
memory_policy_tokens = []
ownership_model_tokens = []
failure_mode_subset = []

[contract_syntax_profile.rg_profile.rg_vocabulary.host_ast_map]

[contract_syntax_profile.trg_profile.trg_vocabulary.extensions]
mechanism_tokens = ["direct_call"]
bond_id_tokens = []
callee_site_tokens = []

[contract_syntax_profile.trg_profile.trg_vocabulary.column_map]

[naming_law]
impl_leaf_pattern = "<stem>.hpp"
export_spelling = "snake_case"
host_manifests = []

[ast_binding]
port_dto_check = "STRICT"
host_rules = ["CONNECTOR_PROTOCOL_ONLY"]

[capability_whitelist]
allowed_ambient_io = []

[domain_invariants]
rules = ["Connector mediates protocol/DTO only; no domain business logic; 1-to-1 only."]

[test_projection]
draft_test_rw = true
acceptance_gate = "OPTIONAL"
notes = []

[draft_fill_notes]
notes = ["Forward/reverse adapt sites; schema PORT."]
'''.lstrip()


def site_block(role: str, impl: str, stem: str, plane_dir: str, d: str, a: str, act: str, intent: str) -> str:
    return f'''[[sites]]
role = "{role}"
impl_file = "{impl}"
interface_file = "NONE"
rg_file = "proto/{plane_dir}/{stem}/{stem}.rg"
trg_file = "proto/{plane_dir}/{stem}/{stem}.trg"
topo_subdir = "NONE"
intent = "{intent}"

[sites.cka_binding]
domain = "{d}"
aggregate = "{a}"
action = "{act}"
'''


def edge(eid: str, frm: str, to: str, intent: str) -> str:
    return f'''[[intra_plane_edges]]
edge_id = "{eid}"
edge_kind = "PORT"
from_cka = "{frm}"
to_cka = "{to}"
intent = "{intent}"
'''


def rg_ssot(stem: str, d: str, a: str, act: str, symbol: str, intent: str) -> str:
    return f'''[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "{stem}.hpp"
role = "PORT"
site_id = "{stem}"
human_audit = "PENDING"

[identity.cka_binding]
domain = "{d}"
aggregate = "{a}"
action = "{act}"

[[interfaces]]
symbol = "{symbol}"
inputs = []
outputs = ["{symbol.split('::')[-1]}"]
intent = "{intent}"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_DATA_ONLY"
time_complexity = "NOT_APPLICABLE"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "NONE"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "PURE"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "STATIC_MUTABLE_STORAGE", "BEHAVIORAL_FUNCTION_BODY", "SINGLETON_REGISTRY", "AMBIENT_IO_CALL"]

[failure_mode]
mode = "NOEXCEPT_TOTAL"
error_domain = "NONE"
'''


def rg_site(
    stem: str,
    impl: str,
    role: str,
    d: str,
    a: str,
    act: str,
    symbol: str,
    intent: str,
    strategy: str,
    imports: list[tuple[str, str, str, str]],
    lang_effects: str = "NONE",
    fail: str = "RETURN_STATUS",
    err: str = "Status",
) -> str:
    imp = ""
    for target, sk, bond, reason in imports:
        imp += f'''[[allowed_imports]]
target = "{target}"
source_kind = "{sk}"
bond_id = "{bond}"
reason = "{reason}"

'''
    return f'''[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "{impl}"
role = "{role}"
site_id = "{stem}"
human_audit = "PENDING"

[identity.cka_binding]
domain = "{d}"
aggregate = "{a}"
action = "{act}"

{imp}[[interfaces]]
symbol = "{symbol}"
inputs = []
outputs = ["Status"]
intent = "{intent}"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "{strategy}"
time_complexity = "O(n)"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "BOUNDED_DYNAMIC"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "{lang_effects}"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "{fail}"
error_domain = "{err}"
'''


def trg(stem: str, plane_dir: str, lang: str = "cpp") -> str:
    return f'''[header]
schema_version = "1.9"
trg_id = "trg_{stem}_001"
rg_ref = "proto/{plane_dir}/{stem}/{stem}.rg"
site_id = "{stem}"
law_rank = 0
lang = "{lang}"
source_digest = "sha256:PENDING_IMPL"

[[edges]]
'''


def mint_pair(plane_dir: str, stem: str, rg: str, lang: str = "cpp") -> None:
    write(ROOT / f"proto/{plane_dir}/{stem}/{stem}.rg", rg)
    write(ROOT / f"proto/{plane_dir}/{stem}/{stem}.trg", trg(stem, plane_dir, lang))


def main() -> None:
    # ---- SPACE_PRG ----
    write(
        ROOT / "proto/root_space_bind.prg",
        '''[identity]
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
plane_id = "@P_ssot"
cka = "ssot.schema.catalog"
prg_path = "proto/ssot/ssot_schema_catalog.prg"
default_lang = "cpp"
intent = "inert SSOT schemas for Slice2 Matmul wedge"

[[planes]]
plane_id = "@P_packaging"
cka = "packaging.build.graph"
prg_path = "proto/packaging/packaging_build_graph.prg"
default_lang = "cmake"
intent = "Pixi env, version, presets, vendor BLAS isolation"

[[planes]]
plane_id = "@P_modeling"
cka = "modeling.domain.shell"
prg_path = "proto/modeling/modeling_domain_shell.prg"
default_lang = "cpp"
intent = "owns array_matrix_multiply unlabeled Matmul"

[[planes]]
plane_id = "@P_planner"
cka = "planner.control.path"
prg_path = "proto/planner/planner_control_path.prg"
default_lang = "cpp"
intent = "eager one-op plan and arena plan for Matmul"

[[planes]]
plane_id = "@P_memory_layout"
cka = "memory.layout.arena"
prg_path = "proto/memory_layout/memory_layout_arena.prg"
default_lang = "cpp"
intent = "dense buffers and ArenaLease"

[[planes]]
plane_id = "@P_kernel_backend"
cka = "kernel.backend.dispatch"
prg_path = "proto/kernel_backend/kernel_backend_dispatch.prg"
default_lang = "cpp"
intent = "BLAS and native Matmul executors"

[[cross_plane_connectors]]
connector_id = "conn_packaging_backend"
from_plane = "@P_packaging"
to_plane = "@P_kernel_backend"
prg_path = "proto/connectors/conn_packaging_backend/conn_packaging_backend.prg"
default_lang = "cmake"
intent = "private vendor link props into kernel only"

[[cross_plane_connectors]]
connector_id = "conn_modeling_planner"
from_plane = "@P_modeling"
to_plane = "@P_planner"
prg_path = "proto/connectors/conn_modeling_planner/conn_modeling_planner.prg"
default_lang = "cpp"
intent = "cold OpRequestSpec to PlanHandle"

[[cross_plane_connectors]]
connector_id = "conn_planner_memory"
from_plane = "@P_planner"
to_plane = "@P_memory_layout"
prg_path = "proto/connectors/conn_planner_memory/conn_planner_memory.prg"
default_lang = "cpp"
intent = "MemoryArenaPlan materialization"

[[cross_plane_connectors]]
connector_id = "conn_planner_backend"
from_plane = "@P_planner"
to_plane = "@P_kernel_backend"
prg_path = "proto/connectors/conn_planner_backend/conn_planner_backend.prg"
default_lang = "cpp"
intent = "KernelScheduleSpec bind"

[[cross_plane_connectors]]
connector_id = "conn_memory_backend"
from_plane = "@P_memory_layout"
to_plane = "@P_kernel_backend"
prg_path = "proto/connectors/conn_memory_backend/conn_memory_backend.prg"
default_lang = "cpp"
intent = "cold-once ArenaLease"

[[cross_plane_connectors]]
connector_id = "conn_modeling_backend"
from_plane = "@P_modeling"
to_plane = "@P_kernel_backend"
prg_path = "proto/connectors/conn_modeling_backend/conn_modeling_backend.prg"
default_lang = "cpp"
intent = "hot execute PlanHandle Matmul"

[[ssot_bindings]]
binding_id = "bind_packaging_ssot"
from_plane = "@P_packaging"
to_ssot_plane = "@P_ssot"
intent = "BuildManifest and schema types"

[[ssot_bindings]]
binding_id = "bind_modeling_ssot"
from_plane = "@P_modeling"
to_ssot_plane = "@P_ssot"
intent = "dtype layout handle OpRequest types"

[[ssot_bindings]]
binding_id = "bind_planner_ssot"
from_plane = "@P_planner"
to_ssot_plane = "@P_ssot"
intent = "schedule and arena plan DTOs"

[[ssot_bindings]]
binding_id = "bind_memory_ssot"
from_plane = "@P_memory_layout"
to_ssot_plane = "@P_ssot"
intent = "layout and lease types"

[[ssot_bindings]]
binding_id = "bind_kernel_ssot"
from_plane = "@P_kernel_backend"
to_ssot_plane = "@P_ssot"
intent = "kernel schedule and dtype types"

[[ssot_bindings]]
binding_id = "bind_conn_packaging_backend_ssot"
from_plane = "@P_conn_packaging_backend"
to_ssot_plane = "@P_ssot"
intent = "connector schema types"

[[ssot_bindings]]
binding_id = "bind_conn_modeling_planner_ssot"
from_plane = "@P_conn_modeling_planner"
to_ssot_plane = "@P_ssot"
intent = "connector schema types"

[[ssot_bindings]]
binding_id = "bind_conn_planner_memory_ssot"
from_plane = "@P_conn_planner_memory"
to_ssot_plane = "@P_ssot"
intent = "connector schema types"

[[ssot_bindings]]
binding_id = "bind_conn_planner_backend_ssot"
from_plane = "@P_conn_planner_backend"
to_ssot_plane = "@P_ssot"
intent = "connector schema types"

[[ssot_bindings]]
binding_id = "bind_conn_memory_backend_ssot"
from_plane = "@P_conn_memory_backend"
to_ssot_plane = "@P_ssot"
intent = "connector schema types"

[[ssot_bindings]]
binding_id = "bind_conn_modeling_backend_ssot"
from_plane = "@P_conn_modeling_backend"
to_ssot_plane = "@P_ssot"
intent = "connector schema types"

[[root_entry_hubs]]
hub_id = "hub_root_pixi"
root_path = "pixi.toml"
hub_kind = "DELEGATE_HUB"
target_plane = "@P_packaging"
intent = "thin Pixi trampoline into impl/packaging/env_recipe_define"

[[root_entry_hubs]]
hub_id = "hub_root_cmake"
root_path = "CMakeLists.txt"
hub_kind = "DELEGATE_HUB"
target_plane = "@P_packaging"
intent = "thin CMake trampoline into impl/packaging/build_graph_compose"

[[root_entry_hubs]]
hub_id = "hub_root_presets"
root_path = "CMakePresets.json"
hub_kind = "DELEGATE_HUB"
target_plane = "@P_packaging"
intent = "thin preset trampoline into impl/packaging/build_preset_define"

[[root_entry_hubs]]
hub_id = "hub_root_gitignore"
root_path = ".gitignore"
hub_kind = "INERT_META"
target_plane = "NONE"
intent = "inert VCS ignore including project-local .pixi"
''',
    )

    # Fix connector plane_ids in ssot bindings - RFC says from_plane is Domain or Connector
    # Connector planes use plane_id like @P_<connector_id> typically. Looking at skill example
    # connectors are registered in cross_plane_connectors, and ssot_bindings from_plane can be
    # CONNECTOR plane. The plane_id for connector is often the connector_id with @P_ prefix.
    # Actually in the skill: from_plane MUST be plane_class in {"DOMAIN", "CONNECTOR"}
    # For connectors, the plane_id on PLANE_PRG is typically @P_conn_foo matching... 
    # Looking at earlier premature mint they used from_plane = domain planes only for ssot.
    # Sec 1.1.2: from_plane MUST be plane_class in {"DOMAIN", "CONNECTOR"}
    # Connector plane_id in PLANE_PRG: plane_id matches - for connectors often `@P_<connector_id>`
    # But SPACE_PRG [[planes]] doesn't list connectors - they're in cross_plane_connectors.
    # So bind from connector: from_plane should be the connector's plane_id.
    # I'll use connector_id as from_plane? Skill says `@P_<...>` for plane_id.
    # Earlier broken mint used bind_packaging_ssot from domains only.
    # Safer: only Domain -> SSOT bindings; connectors get types via domain side.
    # Re-write SPACE without connector ssot binds to avoid invalid @P_conn_* not in [[planes]].

    write(
        ROOT / "proto/root_space_bind.prg",
        Path(ROOT / "proto/root_space_bind.prg").read_text(encoding="utf-8")
        .replace(
            '''[[ssot_bindings]]
binding_id = "bind_conn_packaging_backend_ssot"
from_plane = "@P_conn_packaging_backend"
to_ssot_plane = "@P_ssot"
intent = "connector schema types"

[[ssot_bindings]]
binding_id = "bind_conn_modeling_planner_ssot"
from_plane = "@P_conn_modeling_planner"
to_ssot_plane = "@P_ssot"
intent = "connector schema types"

[[ssot_bindings]]
binding_id = "bind_conn_planner_memory_ssot"
from_plane = "@P_conn_planner_memory"
to_ssot_plane = "@P_ssot"
intent = "connector schema types"

[[ssot_bindings]]
binding_id = "bind_conn_planner_backend_ssot"
from_plane = "@P_conn_planner_backend"
to_ssot_plane = "@P_ssot"
intent = "connector schema types"

[[ssot_bindings]]
binding_id = "bind_conn_memory_backend_ssot"
from_plane = "@P_conn_memory_backend"
to_ssot_plane = "@P_ssot"
intent = "connector schema types"

[[ssot_bindings]]
binding_id = "bind_conn_modeling_backend_ssot"
from_plane = "@P_conn_modeling_backend"
to_ssot_plane = "@P_ssot"
intent = "connector schema types"

''',
            "",
        ),
    )

    # ---- SSOT plane ----
    ssot_sites = [
        ("schema_build_define", "schema", "build", "define", "cytnx::ssot::BuildManifest", "BuildManifest catalog"),
        ("schema_dtype_define", "schema", "dtype", "define", "cytnx::ssot::Dtype", "Dtype enum"),
        ("schema_device_define", "schema", "device", "define", "cytnx::ssot::Device", "Device enum"),
        ("schema_error_define", "schema", "error", "define", "cytnx::ssot::ErrorCode", "Error codes"),
        ("schema_handle_define", "schema", "handle", "define", "cytnx::ssot::PlanHandle", "Opaque plan handle"),
        ("schema_layout_define", "schema", "layout", "define", "cytnx::ssot::LayoutDesc", "Dense layout descriptor"),
        ("schema_network_define", "schema", "network", "define", "cytnx::ssot::OpRequestSpec", "Cold OpRequestSpec DTO"),
    ]
    ssot_site_toml = "\n".join(
        site_block("PORT", f"{s}.hpp", s, "ssot", d, a, act, intent)
        for s, d, a, act, _, intent in ssot_sites
    )
    write(
        ROOT / "proto/ssot/ssot_schema_catalog.prg",
        f'''[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "SSOT"
law_rank = 10
plane_id = "@P_ssot"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "NONE"

[identity.cka_binding]
domain = "ssot"
aggregate = "schema"
action = "catalog"

[layout]
proto_dir = "proto/ssot"
impl_dir = "impl/ssot"
test_dir = "test/ssot"

[[subplanes]]

{ssot_site_toml}
[[intra_plane_edges]]

{LAW_SSOT}
''',
    )
    for s, d, a, act, sym, intent in ssot_sites:
        mint_pair("ssot", s, rg_ssot(s, d, a, act, sym, intent))

    # ---- Packaging extend sites (append vendor) ----
    # Keep existing env/version/preset/compose contracts; rewrite PLANE_PRG with all sites
    pkg_sites_toml = "\n".join(
        [
            site_block("ADAPTER", "pixi.toml", "env_recipe_define", "packaging", "env", "recipe", "define", "slim Pixi env"),
            site_block("DOMAIN_CORE", "version.cmake", "version_manifest_sync", "packaging", "version", "manifest", "sync", "version authority"),
            site_block("DOMAIN_CORE", "CMakePresets.json", "build_preset_define", "packaging", "build", "preset", "define", "openblas-cpu presets"),
            site_block("ADAPTER", "CMakeLists.txt", "build_graph_compose", "packaging", "build", "graph", "compose", "compose packaging graph"),
            site_block("PORT", "vendor_probe_contract.hpp", "vendor_probe_contract", "packaging", "vendor", "probe", "contract", "vendor probe PORT"),
            site_block("ADAPTER", "vendor_blas_resolve.cmake", "vendor_blas_resolve", "packaging", "vendor", "blas", "resolve", "OpenBLAS resolve via Pixi"),
        ]
    )
    pkg_edges = "\n".join(
        [
            edge("edge_compose_to_preset", "build.graph.compose", "build.preset.define", "compose reads presets"),
            edge("edge_compose_to_version", "build.graph.compose", "version.manifest.sync", "compose reads version"),
            edge("edge_compose_to_env", "build.graph.compose", "env.recipe.define", "compose discovers env"),
            edge("edge_env_to_preset", "env.recipe.define", "build.preset.define", "env aligns presets"),
            edge("edge_compose_to_vendor_probe", "build.graph.compose", "vendor.probe.contract", "compose uses vendor PORT"),
            edge("edge_blas_to_probe", "vendor.blas.resolve", "vendor.probe.contract", "BLAS adapter fills probe"),
        ]
    )
    # reuse packaging law from existing file tail - write full
    write(
        ROOT / "proto/packaging/packaging_build_graph.prg",
        f'''[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "DOMAIN"
law_rank = 10
plane_id = "@P_packaging"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "NONE"

[identity.cka_binding]
domain = "packaging"
aggregate = "build"
action = "graph"

[layout]
proto_dir = "proto/packaging"
impl_dir = "impl/packaging"
test_dir = "test/packaging"

[[subplanes]]

{pkg_sites_toml}
{pkg_edges}
{LAW_DOMAIN}
'''.replace(
            'impl_leaf_pattern = "<stem>.hpp"',
            'impl_leaf_pattern = "<stem>.<ext>"',
        ).replace(
            "allowed_ambient_io = []",
            'allowed_ambient_io = ["FILESYSTEM", "PROCESS_ENV"]',
        ),
    )
    mint_pair(
        "packaging",
        "vendor_probe_contract",
        rg_site(
            "vendor_probe_contract",
            "vendor_probe_contract.hpp",
            "PORT",
            "vendor",
            "probe",
            "contract",
            "vendor_probe_contract::VendorLinkProps",
            "Pure interface for private vendor link properties.",
            "DECLARATIVE_CONFIG",
            [],
            fail="NOEXCEPT_TOTAL",
            err="NONE",
        ),
    )
    mint_pair(
        "packaging",
        "vendor_blas_resolve",
        rg_site(
            "vendor_blas_resolve",
            "vendor_blas_resolve.cmake",
            "ADAPTER",
            "vendor",
            "blas",
            "resolve",
            "vendor_blas_resolve::resolve_openblas",
            "Resolve OpenBLAS from Pixi env into private link props.",
            "DECLARATIVE_CONFIG",
            [
                (
                    "impl/packaging/vendor_probe_contract/vendor_probe_contract.hpp",
                    "SAME_PLANE_PORT",
                    "edge_blas_to_probe",
                    "Fill vendor probe PORT.",
                ),
                (
                    "impl/ssot/schema_build_define/schema_build_define.hpp",
                    "SSOT_TYPE_REF",
                    "bind_packaging_ssot",
                    "BuildManifest feature flags.",
                ),
            ],
            lang_effects="FILESYSTEM",
        ),
        lang="cmake",
    )

    def domain_plane(
        plane_id: str,
        plane_dir: str,
        cka_d: str,
        cka_a: str,
        cka_act: str,
        prg_stem: str,
        sites: list[tuple],
        edges: list[tuple],
    ) -> None:
        blocks = []
        for role, impl, stem, d, a, act, intent in sites:
            blocks.append(site_block(role, impl, stem, plane_dir, d, a, act, intent))
        eblocks = [edge(eid, frm, to, intent) for eid, frm, to, intent in edges]
        write(
            ROOT / f"proto/{plane_dir}/{prg_stem}.prg",
            f'''[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "DOMAIN"
law_rank = 10
plane_id = "{plane_id}"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "NONE"

[identity.cka_binding]
domain = "{cka_d}"
aggregate = "{cka_a}"
action = "{cka_act}"

[layout]
proto_dir = "proto/{plane_dir}"
impl_dir = "impl/{plane_dir}"
test_dir = "test/{plane_dir}"

[[subplanes]]

{"".join(blocks)}
{"".join(eblocks) if eblocks else "[[intra_plane_edges]]\\n"}
{LAW_DOMAIN}
''',
        )

    # Modeling
    domain_plane(
        "@P_modeling",
        "modeling",
        "modeling",
        "domain",
        "shell",
        "modeling_domain_shell",
        [
            ("ADAPTER", "modeling_graph_compose.hpp", "modeling_graph_compose", "modeling", "graph", "compose", "compose modeling graph"),
            ("DOMAIN_CORE", "dtype_promote_resolve.hpp", "dtype_promote_resolve", "dtype", "promote", "resolve", "dtype promotion"),
            ("DOMAIN_CORE", "array_matrix_multiply.hpp", "array_matrix_multiply", "array", "matrix", "multiply", "unlabeled Matmul entry"),
            ("PORT", "planner_submit_contract.hpp", "planner_submit_contract", "planner", "submit", "contract", "cold submit PORT"),
            ("PORT", "backend_launch_contract.hpp", "backend_launch_contract", "backend", "launch", "contract", "hot launch PORT"),
        ],
        [
            ("edge_compose_to_matmul", "modeling.graph.compose", "array.matrix.multiply", "compose wires matmul"),
            ("edge_matmul_to_dtype", "array.matrix.multiply", "dtype.promote.resolve", "matmul uses dtype promote"),
            ("edge_matmul_to_planner_port", "array.matrix.multiply", "planner.submit.contract", "matmul cold submit"),
            ("edge_matmul_to_launch_port", "array.matrix.multiply", "backend.launch.contract", "matmul hot launch"),
        ],
    )

    # Planner
    domain_plane(
        "@P_planner",
        "planner",
        "planner",
        "control",
        "path",
        "planner_control_path",
        [
            ("ADAPTER", "planner_pipeline_compose.hpp", "planner_pipeline_compose", "planner", "pipeline", "compose", "compose planner"),
            ("DOMAIN_CORE", "plan_signature_cache.hpp", "plan_signature_cache", "plan", "signature", "cache", "eager micro plan cache"),
            ("DOMAIN_CORE", "layout_backend_negotiate.hpp", "layout_backend_negotiate", "layout", "backend", "negotiate", "Dense+BLAS wire"),
            ("DOMAIN_CORE", "memory_arena_plan.hpp", "memory_arena_plan", "memory", "arena", "plan", "arena plan"),
            ("PORT", "layout_plan_contract.hpp", "layout_plan_contract", "layout", "plan", "contract", "layout plan PORT"),
            ("PORT", "backend_plan_contract.hpp", "backend_plan_contract", "backend", "plan", "contract", "backend plan PORT"),
        ],
        [
            ("edge_pipe_to_cache", "planner.pipeline.compose", "plan.signature.cache", "pipeline uses cache"),
            ("edge_pipe_to_negotiate", "planner.pipeline.compose", "layout.backend.negotiate", "pipeline negotiates"),
            ("edge_pipe_to_arena", "planner.pipeline.compose", "memory.arena.plan", "pipeline arena plan"),
            ("edge_pipe_to_layout_port", "planner.pipeline.compose", "layout.plan.contract", "pipeline layout port"),
            ("edge_pipe_to_backend_port", "planner.pipeline.compose", "backend.plan.contract", "pipeline backend port"),
        ],
    )

    # Memory
    domain_plane(
        "@P_memory_layout",
        "memory_layout",
        "memory",
        "layout",
        "arena",
        "memory_layout_arena",
        [
            ("ADAPTER", "memory_layout_compose.hpp", "memory_layout_compose", "memory", "layout", "compose", "compose memory"),
            ("PORT", "layout_format_contract.hpp", "layout_format_contract", "layout", "format", "contract", "layout format PORT"),
            ("ADAPTER", "layout_dense_contiguous.hpp", "layout_dense_contiguous", "layout", "dense", "contiguous", "dense contiguous"),
            ("DOMAIN_CORE", "arena_workspace_pool.hpp", "arena_workspace_pool", "arena", "workspace", "pool", "workspace pool"),
            ("DOMAIN_CORE", "arena_lease_issue.hpp", "arena_lease_issue", "arena", "lease", "issue", "issue ArenaLease"),
            ("ADAPTER", "memory_host_allocate.hpp", "memory_host_allocate", "memory", "host", "allocate", "host allocate"),
        ],
        [
            ("edge_compose_to_format", "memory.layout.compose", "layout.format.contract", "compose format"),
            ("edge_compose_to_dense", "memory.layout.compose", "layout.dense.contiguous", "compose dense"),
            ("edge_compose_to_pool", "memory.layout.compose", "arena.workspace.pool", "compose pool"),
            ("edge_compose_to_lease", "memory.layout.compose", "arena.lease.issue", "compose lease"),
            ("edge_compose_to_host", "memory.layout.compose", "memory.host.allocate", "compose host alloc"),
            ("edge_lease_to_pool", "arena.lease.issue", "arena.workspace.pool", "lease from pool"),
            ("edge_dense_to_format", "layout.dense.contiguous", "layout.format.contract", "dense obeys format"),
            ("edge_host_to_format", "memory.host.allocate", "layout.format.contract", "alloc obeys format"),
        ],
    )

    # Kernel
    domain_plane(
        "@P_kernel_backend",
        "kernel_backend",
        "kernel",
        "backend",
        "dispatch",
        "kernel_backend_dispatch",
        [
            ("ADAPTER", "backend_dispatch_compose.hpp", "backend_dispatch_compose", "backend", "dispatch", "compose", "compose dispatch"),
            ("PORT", "kernel_family_contract.hpp", "kernel_family_contract", "kernel", "family", "contract", "kernel family PORT"),
            ("DOMAIN_CORE", "plan_schedule_bind.hpp", "plan_schedule_bind", "plan", "schedule", "bind", "bind schedule"),
            ("DOMAIN_CORE", "op_fastpath_execute.hpp", "op_fastpath_execute", "op", "fastpath", "execute", "hot Matmul execute"),
            ("ADAPTER", "kernel_dense_blas.hpp", "kernel_dense_blas", "kernel", "dense", "blas", "OpenBLAS Matmul"),
            ("ADAPTER", "kernel_host_native.hpp", "kernel_host_native", "kernel", "host", "native", "native integer Matmul"),
        ],
        [
            ("edge_dispatch_to_family", "backend.dispatch.compose", "kernel.family.contract", "dispatch family"),
            ("edge_dispatch_to_bind", "backend.dispatch.compose", "plan.schedule.bind", "dispatch bind"),
            ("edge_dispatch_to_fast", "backend.dispatch.compose", "op.fastpath.execute", "dispatch fastpath"),
            ("edge_fast_to_blas", "op.fastpath.execute", "kernel.dense.blas", "fastpath BLAS"),
            ("edge_fast_to_native", "op.fastpath.execute", "kernel.host.native", "fastpath native"),
            ("edge_blas_to_family", "kernel.dense.blas", "kernel.family.contract", "blas family"),
            ("edge_native_to_family", "kernel.host.native", "kernel.family.contract", "native family"),
        ],
    )

    def mint_connector(cid: str, intent: str) -> None:
        plane_dir = f"connectors/{cid}"
        sites = [
            ("PORT", "protocol_schema_define.hpp", "protocol_schema_define", "protocol", "schema", "define", "wire schema"),
            ("ADAPTER", "protocol_adapt_forward.hpp", "protocol_adapt_forward", "protocol", "adapt", "forward", "forward adapt"),
            ("ADAPTER", "protocol_adapt_reverse.hpp", "protocol_adapt_reverse", "protocol", "adapt", "reverse", "reverse adapt"),
        ]
        blocks = [site_block(r, impl, stem, plane_dir, d, a, act, intent_s) for r, impl, stem, d, a, act, intent_s in sites]
        edges = "\n".join(
            [
                edge("edge_fwd_to_schema", "protocol.adapt.forward", "protocol.schema.define", "forward uses schema"),
                edge("edge_rev_to_schema", "protocol.adapt.reverse", "protocol.schema.define", "reverse uses schema"),
            ]
        )
        write(
            ROOT / f"proto/{plane_dir}/{cid}.prg",
            f'''[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "CONNECTOR"
law_rank = 10
plane_id = "@P_{cid}"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "NONE"

[identity.cka_binding]
domain = "conn"
aggregate = "{cid.replace("conn_", "")}"
action = "bridge"

[layout]
proto_dir = "proto/{plane_dir}"
impl_dir = "impl/{plane_dir}"
test_dir = "test/{plane_dir}"

[[subplanes]]

{"".join(blocks)}
{edges}
{LAW_CONN}
''',
        )
        for role, impl, stem, d, a, act, intent_s in sites:
            imports = []
            if role == "ADAPTER":
                imports = [
                    (
                        f"impl/{plane_dir}/protocol_schema_define/protocol_schema_define.hpp",
                        "SAME_PLANE_PORT",
                        "edge_fwd_to_schema" if "forward" in stem else "edge_rev_to_schema",
                        "Use connector schema PORT.",
                    )
                ]
            mint_pair(
                plane_dir,
                stem,
                rg_site(stem, impl, role, d, a, act, f"{stem}::apply", intent_s, "PROTOCOL_ADAPT" if role == "ADAPTER" else "DECLARATIVE_CONFIG", imports),
            )

    for cid, intent in [
        ("conn_packaging_backend", "vendor props packaging to kernel"),
        ("conn_modeling_planner", "cold OpRequest to plan"),
        ("conn_planner_memory", "arena plan to memory"),
        ("conn_planner_backend", "schedule to kernel"),
        ("conn_memory_backend", "lease to kernel"),
        ("conn_modeling_backend", "hot PlanHandle Matmul"),
    ]:
        mint_connector(cid, intent)

    # ---- Site .rg for domain planes (non-packaging existing) ----
    # Modeling sites
    mint_pair(
        "modeling",
        "modeling_graph_compose",
        rg_site(
            "modeling_graph_compose",
            "modeling_graph_compose.hpp",
            "ADAPTER",
            "modeling",
            "graph",
            "compose",
            "modeling_graph_compose::wire",
            "Wire modeling Matmul graph.",
            "DELEGATE_ONLY",
            [
                (
                    "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp",
                    "SAME_PLANE_PORT",
                    "edge_compose_to_matmul",
                    "Compose to matmul core.",
                )
            ],
        ),
    )
    mint_pair(
        "modeling",
        "dtype_promote_resolve",
        rg_site(
            "dtype_promote_resolve",
            "dtype_promote_resolve.hpp",
            "DOMAIN_CORE",
            "dtype",
            "promote",
            "resolve",
            "dtype_promote_resolve::promote",
            "Promote operand dtypes for Matmul.",
            "DECLARATIVE_CONFIG",
            [
                (
                    "impl/ssot/schema_dtype_define/schema_dtype_define.hpp",
                    "SSOT_TYPE_REF",
                    "bind_modeling_ssot",
                    "Dtype enum.",
                )
            ],
        ),
    )
    mint_pair(
        "modeling",
        "array_matrix_multiply",
        rg_site(
            "array_matrix_multiply",
            "array_matrix_multiply.hpp",
            "DOMAIN_CORE",
            "array",
            "matrix",
            "multiply",
            "array_matrix_multiply::matmul",
            "Unlabeled CPU Matmul entry: cold plan then hot execute.",
            "EAGER_ONE_OP",
            [
                (
                    "impl/modeling/dtype_promote_resolve/dtype_promote_resolve.hpp",
                    "SAME_PLANE_PORT",
                    "edge_matmul_to_dtype",
                    "Promote dtypes.",
                ),
                (
                    "impl/modeling/planner_submit_contract/planner_submit_contract.hpp",
                    "SAME_PLANE_PORT",
                    "edge_matmul_to_planner_port",
                    "Cold submit PORT.",
                ),
                (
                    "impl/modeling/backend_launch_contract/backend_launch_contract.hpp",
                    "SAME_PLANE_PORT",
                    "edge_matmul_to_launch_port",
                    "Hot launch PORT.",
                ),
                (
                    "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp",
                    "CROSS_PLANE_CONNECTOR",
                    "conn_modeling_planner",
                    "Cold path via connector.",
                ),
                (
                    "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp",
                    "CROSS_PLANE_CONNECTOR",
                    "conn_modeling_backend",
                    "Hot path via connector.",
                ),
                (
                    "impl/ssot/schema_network_define/schema_network_define.hpp",
                    "SSOT_TYPE_REF",
                    "bind_modeling_ssot",
                    "OpRequestSpec.",
                ),
                (
                    "impl/ssot/schema_handle_define/schema_handle_define.hpp",
                    "SSOT_TYPE_REF",
                    "bind_modeling_ssot",
                    "PlanHandle.",
                ),
                (
                    "impl/ssot/schema_dtype_define/schema_dtype_define.hpp",
                    "SSOT_TYPE_REF",
                    "bind_modeling_ssot",
                    "Dtype.",
                ),
                (
                    "impl/ssot/schema_layout_define/schema_layout_define.hpp",
                    "SSOT_TYPE_REF",
                    "bind_modeling_ssot",
                    "LayoutDesc.",
                ),
            ],
        ),
    )
    mint_pair(
        "modeling",
        "planner_submit_contract",
        rg_site(
            "planner_submit_contract",
            "planner_submit_contract.hpp",
            "PORT",
            "planner",
            "submit",
            "contract",
            "planner_submit_contract::submit",
            "Pure cold submit interface.",
            "DECLARATIVE_CONFIG",
            [],
            fail="NOEXCEPT_TOTAL",
            err="NONE",
        ),
    )
    mint_pair(
        "modeling",
        "backend_launch_contract",
        rg_site(
            "backend_launch_contract",
            "backend_launch_contract.hpp",
            "PORT",
            "backend",
            "launch",
            "contract",
            "backend_launch_contract::launch",
            "Pure hot launch interface.",
            "DECLARATIVE_CONFIG",
            [],
            fail="NOEXCEPT_TOTAL",
            err="NONE",
        ),
    )

    # Planner site rgs
    planner_defs = [
        ("planner_pipeline_compose", "ADAPTER", "planner", "pipeline", "compose", "planner_pipeline_compose::run", "DELEGATE_ONLY",
         [("impl/planner/plan_signature_cache/plan_signature_cache.hpp", "SAME_PLANE_PORT", "edge_pipe_to_cache", "cache"),
          ("impl/planner/layout_backend_negotiate/layout_backend_negotiate.hpp", "SAME_PLANE_PORT", "edge_pipe_to_negotiate", "negotiate"),
          ("impl/planner/memory_arena_plan/memory_arena_plan.hpp", "SAME_PLANE_PORT", "edge_pipe_to_arena", "arena"),
          ("impl/planner/layout_plan_contract/layout_plan_contract.hpp", "SAME_PLANE_PORT", "edge_pipe_to_layout_port", "layout port"),
          ("impl/planner/backend_plan_contract/backend_plan_contract.hpp", "SAME_PLANE_PORT", "edge_pipe_to_backend_port", "backend port"),
          ("impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.hpp", "CROSS_PLANE_CONNECTOR", "conn_planner_memory", "to memory"),
          ("impl/connectors/conn_planner_backend/protocol_adapt_forward/protocol_adapt_forward.hpp", "CROSS_PLANE_CONNECTOR", "conn_planner_backend", "to kernel"),
          ("impl/ssot/schema_network_define/schema_network_define.hpp", "SSOT_TYPE_REF", "bind_planner_ssot", "OpRequest"),
          ("impl/ssot/schema_handle_define/schema_handle_define.hpp", "SSOT_TYPE_REF", "bind_planner_ssot", "PlanHandle")]),
        ("plan_signature_cache", "DOMAIN_CORE", "plan", "signature", "cache", "plan_signature_cache::get_or_build", "EAGER_ONE_OP",
         [("impl/ssot/schema_handle_define/schema_handle_define.hpp", "SSOT_TYPE_REF", "bind_planner_ssot", "PlanHandle")]),
        ("layout_backend_negotiate", "DOMAIN_CORE", "layout", "backend", "negotiate", "layout_backend_negotiate::negotiate", "DECLARATIVE_CONFIG",
         [("impl/ssot/schema_layout_define/schema_layout_define.hpp", "SSOT_TYPE_REF", "bind_planner_ssot", "Layout")]),
        ("memory_arena_plan", "DOMAIN_CORE", "memory", "arena", "plan", "memory_arena_plan::plan", "DECLARATIVE_CONFIG",
         [("impl/ssot/schema_layout_define/schema_layout_define.hpp", "SSOT_TYPE_REF", "bind_planner_ssot", "Layout")]),
        ("layout_plan_contract", "PORT", "layout", "plan", "contract", "layout_plan_contract::apply", "DECLARATIVE_CONFIG", []),
        ("backend_plan_contract", "PORT", "backend", "plan", "contract", "backend_plan_contract::apply", "DECLARATIVE_CONFIG", []),
    ]
    for stem, role, d, a, act, sym, strat, imps in planner_defs:
        mint_pair(
            "planner",
            stem,
            rg_site(stem, f"{stem}.hpp", role, d, a, act, sym, stem, strat, imps,
                    fail="NOEXCEPT_TOTAL" if role == "PORT" else "RETURN_STATUS",
                    err="NONE" if role == "PORT" else "Status"),
        )

    memory_defs = [
        ("memory_layout_compose", "ADAPTER", "memory", "layout", "compose", "memory_layout_compose::materialize", "DELEGATE_ONLY",
         [("impl/memory_layout/layout_format_contract/layout_format_contract.hpp", "SAME_PLANE_PORT", "edge_compose_to_format", "format"),
          ("impl/memory_layout/layout_dense_contiguous/layout_dense_contiguous.hpp", "SAME_PLANE_PORT", "edge_compose_to_dense", "dense"),
          ("impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp", "SAME_PLANE_PORT", "edge_compose_to_pool", "pool"),
          ("impl/memory_layout/arena_lease_issue/arena_lease_issue.hpp", "SAME_PLANE_PORT", "edge_compose_to_lease", "lease"),
          ("impl/memory_layout/memory_host_allocate/memory_host_allocate.hpp", "SAME_PLANE_PORT", "edge_compose_to_host", "host"),
          ("impl/connectors/conn_memory_backend/protocol_adapt_forward/protocol_adapt_forward.hpp", "CROSS_PLANE_CONNECTOR", "conn_memory_backend", "lease to kernel"),
          ("impl/ssot/schema_layout_define/schema_layout_define.hpp", "SSOT_TYPE_REF", "bind_memory_ssot", "Layout")]),
        ("layout_format_contract", "PORT", "layout", "format", "contract", "layout_format_contract::describe", "DECLARATIVE_CONFIG", []),
        ("layout_dense_contiguous", "ADAPTER", "layout", "dense", "contiguous", "layout_dense_contiguous::build", "DECLARATIVE_CONFIG",
         [("impl/memory_layout/layout_format_contract/layout_format_contract.hpp", "SAME_PLANE_PORT", "edge_dense_to_format", "format")]),
        ("arena_workspace_pool", "DOMAIN_CORE", "arena", "workspace", "pool", "arena_workspace_pool::acquire", "BOUNDED_DYNAMIC",
         [("impl/ssot/schema_layout_define/schema_layout_define.hpp", "SSOT_TYPE_REF", "bind_memory_ssot", "Layout")]),
        ("arena_lease_issue", "DOMAIN_CORE", "arena", "lease", "issue", "arena_lease_issue::issue", "BOUNDED_DYNAMIC",
         [("impl/memory_layout/arena_workspace_pool/arena_workspace_pool.hpp", "SAME_PLANE_PORT", "edge_lease_to_pool", "pool"),
          ("impl/ssot/schema_handle_define/schema_handle_define.hpp", "SSOT_TYPE_REF", "bind_memory_ssot", "lease handle")]),
        ("memory_host_allocate", "ADAPTER", "memory", "host", "allocate", "memory_host_allocate::allocate", "BOUNDED_DYNAMIC",
         [("impl/memory_layout/layout_format_contract/layout_format_contract.hpp", "SAME_PLANE_PORT", "edge_host_to_format", "format")]),
    ]
    for stem, role, d, a, act, sym, strat, imps in memory_defs:
        mint_pair(
            "memory_layout",
            stem,
            rg_site(stem, f"{stem}.hpp", role, d, a, act, sym, stem, strat, imps,
                    fail="NOEXCEPT_TOTAL" if role == "PORT" else "RETURN_STATUS",
                    err="NONE" if role == "PORT" else "Status"),
        )

    kernel_defs = [
        ("backend_dispatch_compose", "ADAPTER", "backend", "dispatch", "compose", "backend_dispatch_compose::dispatch", "DELEGATE_ONLY",
         [("impl/kernel_backend/kernel_family_contract/kernel_family_contract.hpp", "SAME_PLANE_PORT", "edge_dispatch_to_family", "family"),
          ("impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.hpp", "SAME_PLANE_PORT", "edge_dispatch_to_bind", "bind"),
          ("impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.hpp", "SAME_PLANE_PORT", "edge_dispatch_to_fast", "fast"),
          ("impl/connectors/conn_packaging_backend/protocol_adapt_forward/protocol_adapt_forward.hpp", "CROSS_PLANE_CONNECTOR", "conn_packaging_backend", "vendor props"),
          ("impl/ssot/schema_handle_define/schema_handle_define.hpp", "SSOT_TYPE_REF", "bind_kernel_ssot", "PlanHandle")]),
        ("kernel_family_contract", "PORT", "kernel", "family", "contract", "kernel_family_contract::family", "DECLARATIVE_CONFIG", []),
        ("plan_schedule_bind", "DOMAIN_CORE", "plan", "schedule", "bind", "plan_schedule_bind::bind", "EAGER_ONE_OP",
         [("impl/ssot/schema_network_define/schema_network_define.hpp", "SSOT_TYPE_REF", "bind_kernel_ssot", "schedule")]),
        ("op_fastpath_execute", "DOMAIN_CORE", "op", "fastpath", "execute", "op_fastpath_execute::execute", "DENSE_BLAS_MATMUL",
         [("impl/kernel_backend/kernel_dense_blas/kernel_dense_blas.hpp", "SAME_PLANE_PORT", "edge_fast_to_blas", "blas"),
          ("impl/kernel_backend/kernel_host_native/kernel_host_native.hpp", "SAME_PLANE_PORT", "edge_fast_to_native", "native"),
          ("impl/ssot/schema_dtype_define/schema_dtype_define.hpp", "SSOT_TYPE_REF", "bind_kernel_ssot", "Dtype")]),
        ("kernel_dense_blas", "ADAPTER", "kernel", "dense", "blas", "kernel_dense_blas::gemm", "DENSE_BLAS_MATMUL",
         [("impl/kernel_backend/kernel_family_contract/kernel_family_contract.hpp", "SAME_PLANE_PORT", "edge_blas_to_family", "family")],
         "NONE"),
        ("kernel_host_native", "ADAPTER", "kernel", "host", "native", "kernel_host_native::matmul_i64", "NATIVE_INTEGER_MATMUL",
         [("impl/kernel_backend/kernel_family_contract/kernel_family_contract.hpp", "SAME_PLANE_PORT", "edge_native_to_family", "family")]),
    ]
    for item in kernel_defs:
        stem, role, d, a, act, sym, strat, imps = item[:8]
        mint_pair(
            "kernel_backend",
            stem,
            rg_site(stem, f"{stem}.hpp", role, d, a, act, sym, stem, strat, imps,
                    fail="NOEXCEPT_TOTAL" if role == "PORT" else "RETURN_STATUS",
                    err="NONE" if role == "PORT" else "Status"),
        )

    print("mint contracts done")


if __name__ == "__main__":
    main()
