[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "CMakePresets.json"
role = "DOMAIN_CORE"
site_id = "build_preset_define"
human_audit = "PENDING"

[identity.cka_binding]
domain = "build"
aggregate = "preset"
action = "define"

[[interfaces]]
symbol = "build_preset_define::openblas_cpu"
inputs = []
outputs = ["CMakePreset"]
intent = "Declare slim openblas-cpu configure/build presets for this env gate."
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
mutation = "PURE"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "HOST_TOOLCHAIN_SIDE_EFFECT"]

[failure_mode]
mode = "CALLER_PRECONDITION"
error_domain = "NONE"
