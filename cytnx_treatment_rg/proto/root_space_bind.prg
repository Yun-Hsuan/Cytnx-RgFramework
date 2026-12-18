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

[[planes]]
plane_id = "@P_presentation"
cka = "presentation.surface.admit"
prg_path = "proto/presentation/presentation_surface_admit.prg"
default_lang = "cpp"
intent = "public UniTensor facade over RankNLayout"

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

[[cross_plane_connectors]]
connector_id = "conn_presentation_modeling"
from_plane = "@P_presentation"
to_plane = "@P_modeling"
prg_path = "proto/connectors/conn_presentation_modeling/conn_presentation_modeling.prg"
default_lang = "cpp"
intent = "1-to-1 protocol mediation from presentation to modeling"

[[cross_plane_connectors]]
connector_id = "conn_presentation_memory"
from_plane = "@P_presentation"
to_plane = "@P_memory_layout"
prg_path = "proto/connectors/conn_presentation_memory/conn_presentation_memory.prg"
default_lang = "cpp"
intent = "presentation ArenaLease allocate and materialize"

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
binding_id = "bind_modeling_tensor_ssot"
from_plane = "@P_modeling"
to_ssot_plane = "@P_ssot"
intent = "TensorMeta BondSpec SymmetryKind for UT identity"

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
binding_id = "bind_conn_planner_memory_ssot"
from_plane = "@P_conn_planner_memory"
to_ssot_plane = "@P_ssot"
intent = "DTO and ArenaLease types for planner-memory mediation"

[[ssot_bindings]]
binding_id = "bind_conn_modeling_planner_ssot"
from_plane = "@P_conn_modeling_planner"
to_ssot_plane = "@P_ssot"
intent = "OpRequest and ColdPlanResult DTOs for modeling-planner mediation"

[[ssot_bindings]]
binding_id = "bind_conn_modeling_backend_ssot"
from_plane = "@P_conn_modeling_backend"
to_ssot_plane = "@P_ssot"
intent = "OpRequest and ArenaLease DTOs for modeling-backend mediation"

[[ssot_bindings]]
binding_id = "bind_conn_planner_backend_ssot"
from_plane = "@P_conn_planner_backend"
to_ssot_plane = "@P_ssot"
intent = "OpRequest and KernelScheduleSpec for planner-backend mediation"

[[ssot_bindings]]
binding_id = "bind_conn_memory_backend_ssot"
from_plane = "@P_conn_memory_backend"
to_ssot_plane = "@P_ssot"
intent = "ArenaLease DTO for memory-backend mediation"

[[ssot_bindings]]
binding_id = "bind_conn_packaging_backend_ssot"
from_plane = "@P_conn_packaging_backend"
to_ssot_plane = "@P_ssot"
intent = "Error and schema types for packaging-backend mediation"

[[ssot_bindings]]
binding_id = "bind_presentation_ssot"
from_plane = "@P_presentation"
to_ssot_plane = "@P_ssot"
intent = "RankNLayout TensorMeta dtype device handle types"

[[ssot_bindings]]
binding_id = "bind_conn_presentation_modeling_ssot"
from_plane = "@P_conn_presentation_modeling"
to_ssot_plane = "@P_ssot"
intent = "DTO types for presentation-modeling mediation"

[[ssot_bindings]]
binding_id = "bind_conn_presentation_memory_ssot"
from_plane = "@P_conn_presentation_memory"
to_ssot_plane = "@P_ssot"
intent = "MemoryArenaPlan and ArenaLease for presentation-memory mediation"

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

[[root_entry_hubs]]
hub_id = "hub_ci_pixi_matmul"
root_path = ".github/workflows/pixi_matmul.yml"
hub_kind = "DELEGATE_HUB"
target_plane = "@P_packaging"
intent = "thin CI trampoline: Pixi configure/build/gtest for Matmul wedge"
