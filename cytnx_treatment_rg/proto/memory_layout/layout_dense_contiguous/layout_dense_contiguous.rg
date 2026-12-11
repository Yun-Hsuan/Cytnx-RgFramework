[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "layout_dense_contiguous.hpp"
role = "ADAPTER"
site_id = "layout_dense_contiguous"
human_audit = "PENDING"

[identity.cka_binding]
domain = "layout"
aggregate = "dense"
action = "contiguous"

[[allowed_imports]]
target = "impl/memory_layout/layout_format_contract/layout_format_contract.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_dense_to_format"
reason = "format"

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_memory_ssot"
reason = "RankNLayout"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_memory_ssot"
reason = "Dtype nbytes"

[[interfaces]]
symbol = "layout_dense_contiguous::fold_matrix_extents"
inputs = ["RankNLayout", "uint64"]
outputs = ["ErrorCode"]
intent = "Sole m,n fold at a contiguous view"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "layout_dense_contiguous::dense_byte_count"
inputs = ["RankNLayout", "Dtype"]
outputs = ["uint64"]
intent = "dim product times dtype width"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "layout_dense_contiguous::dtype_nbytes"
inputs = []
outputs = ["uint64"]
intent = "element byte width"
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
mutation = "LOCAL_EPHEMERAL"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "Status"
