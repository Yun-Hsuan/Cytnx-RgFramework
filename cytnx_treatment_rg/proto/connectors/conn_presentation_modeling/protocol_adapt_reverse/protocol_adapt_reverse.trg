[header]
schema_version = "1.9"
trg_id = "trg_protocol_adapt_reverse_presentation_001"
rg_ref = "proto/connectors/conn_presentation_modeling/protocol_adapt_reverse/protocol_adapt_reverse.rg"
site_id = "protocol_adapt_reverse"
law_rank = 0
lang = "cpp"
source_digest = "sha256:d20f2dba173c2a07c2eab9e9c3539483768811781baa30eb3e0b228d0e3ac4e1"

[[edges]]
edge_id = "e001"
caller_symbol = "conn_presentation_modeling::reverse_noop"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_reverse/protocol_adapt_reverse.hpp"
caller_line = 6
callee_symbol = "conn_presentation_modeling::reverse_noop"
callee_site = "protocol_adapt_reverse"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_reverse/protocol_adapt_reverse.hpp"
target_start_line = 6
target_end_line = 6
