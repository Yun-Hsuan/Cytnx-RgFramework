[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "physics_operator_build.hpp"
role = "DOMAIN_CORE"
site_id = "physics_operator_build"
human_audit = "PENDING"

[identity.cka_binding]
domain = "physics"
aggregate = "operator"
action = "build"

[[allowed_imports]]
target = "impl/modeling/unitensor_identity_state/unitensor_identity_state.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_physics_to_identity"
reason = "Init validate for Pauli"

[[allowed_imports]]
target = "impl/modeling/bond_space_validate/bond_space_validate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_physics_to_bond"
reason = "QN factories check bond dim"

[[allowed_imports]]
target = "impl/modeling/symmetry_rule_validate/symmetry_rule_validate.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_physics_to_symmetry"
reason = "QN factories reject mixed symmetry"

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_ssot"
reason = "ErrorCode"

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
target = "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_modeling_tensor_ssot"
reason = "TensorMeta BondSpec"

[[interfaces]]
symbol = "physics_operator_build::build_pauli"
inputs = ["PauliGate", "Dtype"]
outputs = ["PauliFixture"]
intent = "Build Pauli X Y Z; Complex128 interleaved, Float64 real buf[0..3]"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "physics_operator_build::build_hadamard"
inputs = []
outputs = ["GateFixture"]
intent = "Build unnormalized Hadamard [[1,1],[1,-1]] Complex128"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "physics_operator_build::build_sz_shalf"
inputs = []
outputs = ["GateFixture"]
intent = "Build no-QN Sz_shalf diag(1,-1) Complex128"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "physics_operator_build::build_sp_shalf"
inputs = []
outputs = ["GateFixture"]
intent = "Build no-QN Sp_shalf (0,1)=1 Complex128"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "physics_operator_build::build_sn_shalf"
inputs = []
outputs = ["GateFixture"]
intent = "Build no-QN Sn_shalf (1,0)=1 Complex128"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "physics_operator_build::build_swap"
inputs = []
outputs = ["WideGate"]
intent = "Build qgates::swap Complex128 4x4 ones at (0,0) (3,3) (1,2) (2,1); rank 4 rowrank 2"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "physics_operator_build::build_toffoli"
inputs = []
outputs = ["WideGate"]
intent = "Build qgates::toffoli Float64 8x8 diag ones i=0..5 plus (6,7) (7,6); rank 6 rowrank 3"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "physics_operator_build::build_cntl_2q"
inputs = ["GateFixture"]
outputs = ["WideGate"]
intent = "Build qgates::cntl_gate_2q Complex128 4x4; identity corner plus copied 1q block; rank 4 rowrank 2"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "physics_operator_build::build_sz_shalf_qn"
inputs = []
outputs = ["QnSpinFixture"]
intent = "QN Sz_shalf charges 1 then -1, blocks 0.5 and -0.5, Ket/Bra U1 dim 2"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "physics_operator_build::build_sp_shalf_qn"
inputs = ["aux_dir"]
outputs = ["QnSpinFixture"]
intent = "QN Sp_shalf aux L Ket qnum 1 or R Bra qnum -1; block at (0,1,0) is 1"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "physics_operator_build::build_sn_shalf_qn"
inputs = ["aux_dir"]
outputs = ["QnSpinFixture"]
intent = "QN Sn_shalf aux L Ket qnum -1 or R Bra qnum 1; block at (1,0,0) is 1"
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "EAGER_ONE_OP"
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
error_domain = "ErrorCode"
