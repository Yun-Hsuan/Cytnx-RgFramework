[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "unitensor_block_operate.hpp"
role = "DOMAIN_CORE"
site_id = "unitensor_block_operate"
human_audit = "PENDING"

[identity.cka_binding]
domain = "unitensor"
aggregate = "block"
action = "operate"

[[allowed_imports]]
target = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_block_ut_to_identity"
reason = "Init UtKind Block validate"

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
reason = "TensorMeta SymmetryKind"

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "Dtype"

[[interfaces]]
symbol = "unitensor_block_operate::init_diag_u1_owned"
inputs = ["BlockDiagSector*", "uint64", "char[16]", "char[16]"]
outputs = ["BlockOwnedResult"]
intent = "Diag U1 Block shell init via identity; LOCAL_EPHEMERAL buffer"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_block_operate::put_sector_fill_owned"
inputs = ["BlockOwnedResult", "uint64", "double"]
outputs = ["BlockOwnedResult"]
intent = "Fill one diag sector with constant"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_block_operate::get_sector_view"
inputs = ["BlockOwnedResult", "uint64", "double**", "uint64*"]
outputs = ["BlockOwnedResult"]
intent = "Borrow view into one diag sector"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_block_operate::contract_diag_full_owned"
inputs = ["BlockOwnedResult", "BlockOwnedResult"]
outputs = ["BlockOwnedResult"]
intent = "F2 narrow full-leg diag contract LOCAL_EPHEMERAL; no pair_contract"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_block_operate::permute_diag_owned"
inputs = ["BlockOwnedResult", "uint64*", "uint64"]
outputs = ["BlockOwnedResult"]
intent = "Swap or keep the two diag labels; diagonal buffer order stays"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_block_operate::group_basis_diag_owned"
inputs = ["BlockOwnedResult"]
outputs = ["BlockOwnedResult"]
intent = "Merge diag sectors that share a u1 qnum; first-seen order"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_block_operate::combine_bonds_diag_owned"
inputs = ["BlockOwnedResult", "uint64*", "uint64"]
outputs = ["BlockOwnedResult"]
intent = "Rank-reducing combine does not fit this diag shell; always Invalid"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_block_operate::trace_diag_owned"
inputs = ["BlockOwnedResult"]
outputs = ["BlockOwnedResult"]
intent = "Sum the diag shell into a rank-0 scalar; no contract call"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_block_operate::elem_exists_diag"
inputs = ["BlockOwnedResult", "uint64", "uint64"]
outputs = ["ElemExistsResult"]
intent = "Diag index exists; off-diag is Ok and absent; oob is Invalid"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_block_operate::truncate_diag_owned"
inputs = ["BlockOwnedResult", "uint64"]
outputs = ["BlockOwnedResult"]
intent = "Keep a diagonal prefix; shorten a straddling sector"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
time_complexity = "O(n)"
space_complexity = "O(n)"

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
