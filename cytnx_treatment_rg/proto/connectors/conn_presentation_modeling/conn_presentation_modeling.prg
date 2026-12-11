[identity]
schema_version = "1.9"
schema_type = "PRG"
prg_kind = "PLANE_PRG"
plane_class = "CONNECTOR"
law_rank = 10
plane_id = "@P_conn_presentation_modeling"
state = "DRAFT"
human_audit = "PENDING"
parent_cka = "NONE"

[identity.cka_binding]
domain = "conn"
aggregate = "presentation_modeling"
action = "bridge"

[layout]
proto_dir = "proto/connectors/conn_presentation_modeling"
impl_dir = "impl/connectors/conn_presentation_modeling"
test_dir = "test/connectors/conn_presentation_modeling"

[[subplanes]]

[[sites]]
role = "PORT"
impl_file = "protocol_schema_define.hpp"
interface_file = "NONE"
rg_file = "proto/connectors/conn_presentation_modeling/protocol_schema_define/protocol_schema_define.rg"
trg_file = "proto/connectors/conn_presentation_modeling/protocol_schema_define/protocol_schema_define.trg"
topo_subdir = "NONE"
intent = "wire schema"

[sites.cka_binding]
domain = "protocol"
aggregate = "schema"
action = "define"

[[sites]]
role = "ADAPTER"
impl_file = "protocol_adapt_forward.hpp"
interface_file = "NONE"
rg_file = "proto/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.rg"
trg_file = "proto/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.trg"
topo_subdir = "NONE"
intent = "forward adapt"

[sites.cka_binding]
domain = "protocol"
aggregate = "adapt"
action = "forward"

[[sites]]
role = "ADAPTER"
impl_file = "protocol_adapt_reverse.hpp"
interface_file = "NONE"
rg_file = "proto/connectors/conn_presentation_modeling/protocol_adapt_reverse/protocol_adapt_reverse.rg"
trg_file = "proto/connectors/conn_presentation_modeling/protocol_adapt_reverse/protocol_adapt_reverse.trg"
topo_subdir = "NONE"
intent = "reverse adapt"

[sites.cka_binding]
domain = "protocol"
aggregate = "adapt"
action = "reverse"

[[intra_plane_edges]]
edge_id = "edge_fwd_to_schema"
edge_kind = "PORT"
from_cka = "protocol.adapt.forward"
to_cka = "protocol.schema.define"
intent = "forward uses schema"

[[intra_plane_edges]]
edge_id = "edge_rev_to_schema"
edge_kind = "PORT"
from_cka = "protocol.adapt.reverse"
to_cka = "protocol.schema.define"
intent = "reverse uses schema"

[contract_syntax_profile]
core_non_derogation = true

[contract_syntax_profile.prg_profile]
node_kind = "PLANE_PRG"
architectural_pattern = "ports_and_adapters"
allowed_roles = ["DOMAIN_CORE", "PORT", "ADAPTER"]

[contract_syntax_profile.rg_profile.predicates]
hoare_mode = "OPTIONAL"
algorithm_bounds = "REQUIRED"
banned_ast_policy = "REQUIRED"

[contract_syntax_profile.rg_profile.rg_vocabulary.extensions]
strategy_tokens = ["PROTOCOL_ADAPT", "DTO_PROJECT"]
banned_ast_categories = ["DOMAIN_BUSINESS_LOGIC", "SHARED_MUTABLE_GLOBAL"]
memory_policy_tokens = []
ownership_model_tokens = []
failure_mode_subset = []

[contract_syntax_profile.rg_profile.rg_vocabulary.host_ast_map]

[contract_syntax_profile.trg_profile.trg_vocabulary.extensions]
mechanism_tokens = ["direct_call"]
bond_id_tokens = []
callee_site_tokens = []

[contract_syntax_profile.trg_profile.trg_vocabulary.column_map]

[naming_law]
impl_leaf_pattern = "<stem>.hpp"
export_spelling = "snake_case"
host_manifests = []

[ast_binding]
port_dto_check = "STRICT"
host_rules = ["CONNECTOR_PROTOCOL_ONLY"]

[capability_whitelist]
allowed_ambient_io = []

[domain_invariants]
rules = ["Connector mediates protocol/DTO only; no domain business logic; 1-to-1 only."]

[test_projection]
draft_test_rw = true
acceptance_gate = "OPTIONAL"
notes = []

[draft_fill_notes]
notes = ["Forward/reverse adapt sites; schema PORT."]
