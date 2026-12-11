[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "schema_dtype_define.hpp"
role = "PORT"
site_id = "schema_dtype_define"
human_audit = "PENDING"

[identity.cka_binding]
domain = "schema"
aggregate = "dtype"
action = "define"

[[interfaces]]
symbol = "cytnx::ssot::Dtype"
inputs = []
outputs = ["Dtype"]
intent = "Dtype enum Bool Int32 Int64 Float32 Float64 Complex64 Complex128 Uint64 Uint32 Int16 Uint16"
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
