[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "unitensor_dense_operate.hpp"
role = "DOMAIN_CORE"
site_id = "unitensor_dense_operate"
human_audit = "PENDING"

[identity.cka_binding]
domain = "unitensor"
aggregate = "dense"
action = "operate"

[[allowed_imports]]
target = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_dense_ut_to_identity"
reason = "Init validate surface"

[[allowed_imports]]
target = "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_modeling_planner"
reason = "Cold path via connector"

[[allowed_imports]]
target = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_modeling_backend"
reason = "Hot path via connector"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "ErrorCode"

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "DenseBufferView"

[[allowed_imports]]
target = "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_tensor_ssot"
reason = "TensorMeta"

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "OpRequestSpec OpKind"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "Dtype"

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "RankNLayout"

[[allowed_imports]]
target = "impl/modeling/array_diag_operate/array_diag_operate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_diagut_to_diag"
reason = "UT wrap of normalize_diag and diag_inv"

[[interfaces]]
symbol = "unitensor_dense_operate::flattened_dimension"
inputs = ["TensorMeta"]
outputs = ["uint64"]
intent = "Product of bond dims (scalar empty-rank = 1)"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::from_buffer"
inputs = ["TensorMeta", "void*", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Owned f64 copy bind from buffer nbytes"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::relabel_owned"
inputs = ["TensorMeta", "char[][16]", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Meta-only relabel; empty keep_alive / BufferHandle id 0 ephemeral non-owned gap; Invalid on count mismatch"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::set_rowrank_owned"
inputs = ["TensorMeta", "void*", "uint64", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Owned copy with rowrank; Invalid if rowrank > rank"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::permute_owned"
inputs = ["TensorMeta", "void*", "uint64", "uint64*", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "View permute: write mapper and invmapper, contiguous false"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::contiguous_owned"
inputs = ["DenseOwnedResult"]
outputs = ["DenseOwnedResult"]
intent = "Materialize a non-contiguous view through the planner permute row"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::reshape_owned"
inputs = ["TensorMeta", "void*", "uint64", "uint64*", "uint64", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Meta reshape when product dims equals nelem; LOCAL_EPHEMERAL copy"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::combine_bonds_owned"
inputs = ["TensorMeta", "void*", "uint64", "uint64*", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Merge contiguous axes into one bond; LOCAL_EPHEMERAL copy"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::transpose_owned"
inputs = ["TensorMeta", "void*", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Reverse all axes via permute path"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::dagger_owned"
inputs = ["TensorMeta", "void*", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Float64 dagger equals transpose"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::conj_owned"
inputs = ["TensorMeta", "void*", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Float64 conj equals LOCAL_EPHEMERAL copy"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::trace_owned"
inputs = ["TensorMeta", "void*", "uint64", "uint64", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Pair-axis f64 trace; LOCAL_EPHEMERAL sum loop"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::mul_scalar_owned"
inputs = ["TensorMeta", "void*", "uint64", "double"]
outputs = ["DenseOwnedResult"]
intent = "Elementwise scalar mul f64 LOCAL_EPHEMERAL"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::add_same_owned"
inputs = ["TensorMeta", "void*", "uint64", "void*", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Same-shape elementwise add f64 LOCAL_EPHEMERAL"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::to_dense_from_diag_owned"
inputs = ["TensorMeta", "void*", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Expand is_diag length-N storage to NxN dense"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::clone_owned"
inputs = ["TensorMeta", "void*", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Deep-copy owned Float64 buffer"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::item_scalar"
inputs = ["TensorMeta", "void*", "uint64", "ErrorCode*"]
outputs = ["double"]
intent = "Rank-0 Float64 scalar extract"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::put_block_owned"
inputs = ["TensorMeta", "void*", "uint64", "void*", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Copy a length-n block onto is_diag rank-2 storage"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::normalize_diag_owned"
inputs = ["TensorMeta", "void*", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "UT wrap of normalize_diag; preserve is_diag"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::diag_inv_owned"
inputs = ["TensorMeta", "void*", "uint64", "double"]
outputs = ["DenseOwnedResult"]
intent = "UT wrap of diag_inv; preserve is_diag"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_dense_operate::truncate_owned_stub"
inputs = ["TensorMeta", "void*", "uint64"]
outputs = ["DenseOwnedResult"]
intent = "Explicit Invalid stub; full truncate deferred P3/P5"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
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
mode = "RETURN_STATUS"
error_domain = "ErrorCode"
