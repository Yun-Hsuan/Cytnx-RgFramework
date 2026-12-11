[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "unitensor_fermion_operate.hpp"
role = "DOMAIN_CORE"
site_id = "unitensor_fermion_operate"
human_audit = "PENDING"

[identity.cka_binding]
domain = "unitensor"
aggregate = "fermion"
action = "operate"

[[allowed_imports]]
target = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fermion_ut_to_identity"
reason = "Init UtKind Fermion validate"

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
symbol = "unitensor_fermion_operate::init_fparity_rank3_owned"
inputs = ["char[3][16]", "FermionNnz*", "uint64"]
outputs = ["FermionOwnedResult"]
intent = "FermionParity rank-3 sparse vector init via identity"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_fermion_operate::transpose_dual_owned"
inputs = ["FermionOwnedResult"]
outputs = ["FermionOwnedResult"]
intent = "F1 dual: bond-dir flip + label reverse"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_fermion_operate::contract_vector_f1_owned"
inputs = ["FermionOwnedResult", "FermionOwnedResult"]
outputs = ["FermionOwnedResult"]
intent = "F1 narrow contract with fixture sign table LOCAL_EPHEMERAL"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_fermion_operate::signflip_of"
inputs = ["FermionOwnedResult"]
outputs = ["bool"]
intent = "F1 result signflip stub read"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_fermion_operate::init_fparity_blocks_owned"
inputs = []
outputs = ["FermionOwnedResult"]
intent = "Two Ket blocks qnums 0,0 value 2 and 1,0 value 3; rowrank 0"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_fermion_operate::signflip_block"
inputs = ["FermionOwnedResult", "uint64", "ErrorCode*"]
outputs = ["bool"]
intent = "Read one block signflip bit; out of range is Invalid"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_fermion_operate::fermion_twists_owned"
inputs = ["FermionOwnedResult"]
outputs = ["FermionOwnedResult"]
intent = "Toggle signflip on Ket bonds when that block qnum is 1"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_fermion_operate::get_block_fparity"
inputs = ["FermionOwnedResult", "uint64"]
outputs = ["BlockValueResult"]
intent = "Read one scalar block value; out of range is Invalid"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "unitensor_fermion_operate::put_block_fparity"
inputs = ["FermionOwnedResult", "uint64", "double"]
outputs = ["FermionOwnedResult"]
intent = "Replace one scalar block value; signflip bits stay"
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
