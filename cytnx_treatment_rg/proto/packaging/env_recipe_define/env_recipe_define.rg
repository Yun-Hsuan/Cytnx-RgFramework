[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "pixi.toml"
role = "ADAPTER"
site_id = "env_recipe_define"
human_audit = "PENDING"

[identity.cka_binding]
domain = "env"
aggregate = "recipe"
action = "define"

[[allowed_imports]]
target = "impl/packaging/build_preset_define/CMakePresets.json"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_env_to_preset"
reason = "Align slim env recipe with named openblas-cpu presets."

[[allowed_imports]]
target = "impl/ssot/schema_build_define/schema_build_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_packaging_ssot"
reason = "Read-only BuildManifest field names for env feature recording."

[[interfaces]]
symbol = "env_recipe_define::pixi_manifest"
inputs = []
outputs = ["PixiManifest"]
intent = "Own slim conda-forge Pixi pins; tools available only via pixi run or pixi shell."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_CONFIG"
time_complexity = "NOT_APPLICABLE"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "NONE"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "FILESYSTEM"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "HOST_TOOLCHAIN_SIDE_EFFECT"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "EnvRecipeStatus"
