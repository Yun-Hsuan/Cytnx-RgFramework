[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "protocol_schema_define.hpp"
role = "PORT"
site_id = "protocol_schema_define"
human_audit = "PENDING"

[identity.cka_binding]
domain = "protocol"
aggregate = "schema"
action = "define"

[[allowed_imports]]
target = "impl/ssot/schema_network_define/schema_network_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_presentation_modeling_ssot"
reason = "OpRequestSpec DTO shapes."

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_presentation_modeling_ssot"
reason = "DenseBufferView and lease types."

[[allowed_imports]]
target = "<cstdint>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<memory>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<string>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_presentation_modeling_ssot"
reason = "Read-only SSOT type reference."

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_presentation_modeling_ssot"
reason = "Read-only SSOT type reference."

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_presentation_modeling_ssot"
reason = "Read-only SSOT type reference."

[[allowed_imports]]
target = "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_conn_presentation_modeling_ssot"
reason = "Read-only SSOT type reference."

[[interfaces]]
symbol = "conn_presentation_modeling::ArrangeWire"
inputs = []
outputs = ["ArrangeWire"]
intent = "wire schema including FactorWire for multi-buffer factorization results"
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::FactorWire"
inputs = []
outputs = ["FactorWire"]
intent = "Multi-buffer factorization result wire."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::MatmulWire"
inputs = []
outputs = ["MatmulWire"]
intent = "Dense matrix result wire."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::ContractWire"
inputs = []
outputs = ["ContractWire"]
intent = "Contraction result wire."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::BlockPack"
inputs = []
outputs = ["BlockPack"]
intent = "Block contraction operand wire."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "conn_presentation_modeling::FermionPack"
inputs = []
outputs = ["FermionPack"]
intent = "Fermion contraction operand wire."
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
mode = "RETURN_STATUS"
error_domain = "Status"
