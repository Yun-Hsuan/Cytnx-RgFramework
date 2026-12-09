[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "vendor_probe_contract.hpp"
role = "PORT"
site_id = "vendor_probe_contract"
human_audit = "PENDING"

[identity.cka_binding]
domain = "vendor"
aggregate = "probe"
action = "contract"

[[interfaces]]
symbol = "vendor_probe_contract::VendorLinkProps"
inputs = []
outputs = ["Status"]
intent = "Pure interface for private vendor link properties."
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
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "NOEXCEPT_TOTAL"
error_domain = "NONE"
