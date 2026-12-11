[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "protocol_adapt_forward.hpp"
role = "ADAPTER"
site_id = "protocol_adapt_forward"
human_audit = "PENDING"

[identity.cka_binding]
domain = "protocol"
aggregate = "adapt"
action = "forward"

[[allowed_imports]]
target = "impl/connectors/conn_presentation_modeling/protocol_schema_define/protocol_schema_define.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_fwd_to_schema"
reason = "Use connector schema PORT."

[[allowed_imports]]
target = "impl/modeling/array_matrix_multiply/array_matrix_multiply.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling matmul_owned inside .cpp only."

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_presentation_modeling_ssot"
reason = "OpRequestSpec DTO shapes."

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_presentation_modeling_ssot"
reason = "DenseBufferView surface."

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_presentation_modeling_ssot"
reason = "ErrorCode status channel."

[[allowed_imports]]
target = "<memory>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "opaque keep_alive on the forwarded result."

[[allowed_imports]]
target = "impl/modeling/array_gemm_operate/array_gemm_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling gemm_owned inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/array_det_operate/array_det_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling det_owned inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/array_kron_operate/array_kron_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling kron_owned inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/array_invm_operate/array_invm_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling invm_owned inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/array_svd_operate/array_svd_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling svd_owned inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/array_gesvd_operate/array_gesvd_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling gesvd_owned inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/array_qr_operate/array_qr_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling qr_owned inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/array_eigh_operate/array_eigh_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling eigh_owned inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/array_eig_operate/array_eig_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling eig_owned inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/array_lstsq_operate/array_lstsq_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling lstsq_owned inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/array_exph_operate/array_exph_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling exph_owned inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/array_fill_operate/array_fill_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling fill factories inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/unitensor_pair_contract/unitensor_pair_contract.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling contract_pair_owned inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/unitensor_block_operate/unitensor_block_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling block contract inside .cpp only."

[[allowed_imports]]
target = "impl/modeling/unitensor_fermion_operate/unitensor_fermion_operate.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Mediator reaches modeling fermion contract inside .cpp only."

[[allowed_imports]]
target = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "impl/modeling/array_algo_arrange/array_algo_arrange.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_modeling"
reason = "Connector reaches modeling through the registered 1-to-1 connector."

[[allowed_imports]]
target = "<cstring>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_matmul"
inputs = ["dtype_a", "dtype_b", "layout_a", "layout_b", "a", "b"]
outputs = ["MatmulWire"]
intent = "Forward contiguous matching-dtype operands to modeling matmul_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_gemm"
inputs = ["dtype_a", "dtype_b", "layout_a", "layout_b", "a", "b", "alpha", "beta"]
outputs = ["MatmulWire"]
intent = "Forward rank-2 operands to modeling gemm_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_det"
inputs = ["dtype", "layout", "a"]
outputs = ["MatmulWire"]
intent = "Forward a square matrix to modeling det_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_kron"
inputs = ["dtype_a", "dtype_b", "layout_a", "layout_b", "a", "b"]
outputs = ["MatmulWire"]
intent = "Forward operands to modeling kron_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_invm"
inputs = ["dtype", "layout", "a"]
outputs = ["MatmulWire"]
intent = "Forward a square matrix to modeling invm_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_invm_inplace"
inputs = ["dtype", "layout", "a"]
outputs = ["ErrorCode"]
intent = "Forward an in-place matrix inverse that writes the supplied buffer."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_eye"
inputs = ["dtype", "out", "n"]
outputs = ["ErrorCode"]
intent = "Forward identity fill to modeling eye."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_ones"
inputs = ["dtype", "out", "n"]
outputs = ["ErrorCode"]
intent = "Forward ones fill to modeling ones."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_normal"
inputs = ["dtype", "out", "n", "mean", "stddev", "seed"]
outputs = ["ErrorCode"]
intent = "Forward normal fill to modeling normal."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_uniform"
inputs = ["dtype", "out", "n", "low", "high", "seed"]
outputs = ["ErrorCode"]
intent = "Forward uniform fill to modeling uniform_."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_sort"
inputs = ["a", "rank", "shape"]
outputs = ["ArrangeWire"]
intent = "Forward a sort request to modeling arrange."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_concatenate"
inputs = ["a", "rank_a", "na", "b", "rank_b", "nb"]
outputs = ["ArrangeWire"]
intent = "Forward a concatenate request to modeling arrange."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_vstack"
inputs = ["a", "rows_a", "cols_a", "b", "rows_b", "cols_b"]
outputs = ["ArrangeWire"]
intent = "Forward a vertical stack request to modeling arrange."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_hstack"
inputs = ["a", "rows_a", "cols_a", "b", "rows_b", "cols_b"]
outputs = ["ArrangeWire"]
intent = "Forward a horizontal stack request to modeling arrange."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_contract_pair"
inputs = ["a_meta", "a", "a_nbytes", "b_meta", "b", "b_nbytes"]
outputs = ["ContractWire"]
intent = "Forward pairwise dense contraction to modeling contract_pair_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_contract_diag"
inputs = ["left", "right"]
outputs = ["ContractWire"]
intent = "Forward diagonal block contraction to modeling contract_diag_full_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_contract_fermion"
inputs = ["left", "right"]
outputs = ["ContractWire"]
intent = "Forward fermion vector contraction to modeling contract_vector_f1_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_fermion_dual"
inputs = ["in"]
outputs = ["ContractWire"]
intent = "Forward fermion dual transpose to modeling transpose_dual_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_svd"
inputs = ["dtype", "layout", "a", "gesdd"]
outputs = ["FactorWire"]
intent = "Forward a rank-2 matrix to modeling svd_owned or gesvd_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_qr"
inputs = ["dtype", "layout", "a"]
outputs = ["FactorWire"]
intent = "Forward a rank-2 matrix to modeling qr_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_eigh"
inputs = ["dtype", "layout", "a", "compute_v"]
outputs = ["FactorWire"]
intent = "Forward a square matrix to modeling eigh_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_eig"
inputs = ["dtype", "layout", "a", "compute_v"]
outputs = ["FactorWire"]
intent = "Forward a square matrix to modeling eig_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_lstsq"
inputs = ["dtype", "layout_a", "layout_b", "a", "b"]
outputs = ["FactorWire"]
intent = "Forward a least-squares request to modeling lstsq_owned."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::adapt_forward_exph"
inputs = ["dtype", "layout", "a", "scale"]
outputs = ["MatmulWire"]
intent = "Forward a Hermitian matrix exponential to modeling exph_owned."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "PROTOCOL_ADAPT"
time_complexity = "O(n)"
space_complexity = "O(1)"

[memory_and_effects]
memory_policy = "BOUNDED_DYNAMIC"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "LOCAL_EPHEMERAL"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "DOMAIN_BUSINESS_LOGIC"]

[failure_mode]
mode = "RETURN_STATUS"
error_domain = "Status"
