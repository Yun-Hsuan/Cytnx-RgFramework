[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "version.cmake"
role = "DOMAIN_CORE"
site_id = "version_manifest_sync"
human_audit = "PENDING"

[identity.cka_binding]
domain = "version"
aggregate = "manifest"
action = "sync"

[[allowed_imports]]
target = "impl/ssot/schema_build_define/schema_build_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_packaging_ssot"
reason = "Emit version fields matching inert BuildManifest shape."

[[interfaces]]
symbol = "version_manifest_sync::cytnx_version"
inputs = []
outputs = ["BuildManifest"]
intent = "Single-source version.cmake authority for packaging consumers."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_CONFIG"
time_complexity = "O(1)"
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
