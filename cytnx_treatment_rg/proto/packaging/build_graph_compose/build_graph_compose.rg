[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "CMakeLists.txt"
role = "ADAPTER"
site_id = "build_graph_compose"
human_audit = "PENDING"

[identity.cka_binding]
domain = "build"
aggregate = "graph"
action = "compose"

[[allowed_imports]]
target = "impl/packaging/build_preset_define/CMakePresets.json"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_compose_to_preset"
reason = "Compose graph against registered presets."

[[allowed_imports]]
target = "impl/packaging/version_manifest_sync/version.cmake"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_compose_to_version"
reason = "Compose graph includes version authority."

[[allowed_imports]]
target = "impl/packaging/env_recipe_define/pixi.toml"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_compose_to_env"
reason = "Compose graph documents env recipe as toolchain authority."

[[allowed_imports]]
target = "impl/ssot/schema_build_define/schema_build_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_packaging_ssot"
reason = "Read-only BuildManifest types for version include alignment."

[[interfaces]]
symbol = "build_graph_compose::root_package"
inputs = []
outputs = ["CMakeTargetGraph"]
intent = "Compose packaging-only CMake graph; receive thin root hub delegation."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DELEGATE_ONLY"
time_complexity = "O(1)"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "NONE"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "FILESYSTEM"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "HOST_TOOLCHAIN_SIDE_EFFECT"]

[failure_mode]
mode = "ABORT_FATAL"
error_domain = "CMakeConfigure"
