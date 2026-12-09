[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "vendor_blas_resolve.cmake"
role = "ADAPTER"
site_id = "vendor_blas_resolve"
human_audit = "PENDING"

[identity.cka_binding]
domain = "vendor"
aggregate = "blas"
action = "resolve"

[[allowed_imports]]
target = "impl/packaging/vendor_probe_contract/vendor_probe_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_blas_to_probe"
reason = "Fill vendor probe PORT."

[[allowed_imports]]
target = "impl/ssot/schema_build_define/schema_build_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_packaging_ssot"
reason = "BuildManifest feature flags."

[[interfaces]]
symbol = "vendor_blas_resolve::resolve_openblas"
inputs = []
outputs = ["Status"]
intent = "Resolve OpenBLAS from Pixi env into private link props."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_CONFIG"
time_complexity = "O(n)"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "BOUNDED_DYNAMIC"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "FILESYSTEM"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "Status"
