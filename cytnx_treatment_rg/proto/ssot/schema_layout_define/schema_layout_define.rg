[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "schema_layout_define.hpp"
role = "PORT"
site_id = "schema_layout_define"
human_audit = "PENDING"

[identity.cka_binding]
domain = "schema"
aggregate = "layout"
action = "define"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_layout_to_dtype"
reason = "dtype width"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_layout_to_error"
reason = "status"

[[interfaces]]
symbol = "cytnx::ssot::k_rank_n_cap"
inputs = []
outputs = ["uint64"]
intent = "Single rank cap constexpr. Value 32."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::ssot::contiguous_rank2"
inputs = ["uint64", "uint64"]
outputs = ["RankNLayout"]
intent = "Identity contiguous rank-2 view"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::ssot::RankNLayout"
inputs = []
outputs = ["RankNLayout"]
intent = "Sole geometry POD: rank dims mapper invmapper contiguous row_major. dtype_nbytes widths include Uint64 Uint32 Int16 Uint16."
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
banned_ast = ["SHARED_MUTABLE_GLOBAL", "STATIC_MUTABLE_STORAGE", "SINGLETON_REGISTRY", "AMBIENT_IO_CALL"]

[failure_mode]
mode = "NOEXCEPT_TOTAL"
error_domain = "NONE"
