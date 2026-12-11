[header]
schema_version = "1.9"
trg_id = "trg_protocol_adapt_forward_presentation_001"
rg_ref = "proto/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.rg"
site_id = "protocol_adapt_forward"
law_rank = 0
lang = "cpp"
source_digest = "sha256:558444b88f7999aa1b070d4cc0a6b88c305b2c2c3e4a62e7f10f9d262170c547"

[[edges]]
edge_id = "e001"
caller_symbol = "conn_presentation_modeling::adapt_forward_matmul"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 7
callee_symbol = "conn_presentation_modeling::adapt_forward_matmul"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 7
target_end_line = 10

[[edges]]
edge_id = "e002"
caller_symbol = "conn_presentation_modeling::adapt_forward_gemm"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 12
callee_symbol = "conn_presentation_modeling::adapt_forward_gemm"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 12
target_end_line = 15

[[edges]]
edge_id = "e003"
caller_symbol = "conn_presentation_modeling::adapt_forward_det"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 17
callee_symbol = "conn_presentation_modeling::adapt_forward_det"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 17
target_end_line = 18

[[edges]]
edge_id = "e004"
caller_symbol = "conn_presentation_modeling::adapt_forward_kron"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 20
callee_symbol = "conn_presentation_modeling::adapt_forward_kron"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 20
target_end_line = 23

[[edges]]
edge_id = "e005"
caller_symbol = "conn_presentation_modeling::adapt_forward_invm"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 25
callee_symbol = "conn_presentation_modeling::adapt_forward_invm"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 25
target_end_line = 26

[[edges]]
edge_id = "e006"
caller_symbol = "conn_presentation_modeling::adapt_forward_invm_inplace"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 28
callee_symbol = "conn_presentation_modeling::adapt_forward_invm_inplace"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 28
target_end_line = 29

[[edges]]
edge_id = "e007"
caller_symbol = "conn_presentation_modeling::adapt_forward_eye"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 31
callee_symbol = "conn_presentation_modeling::adapt_forward_eye"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 31
target_end_line = 31

[[edges]]
edge_id = "e008"
caller_symbol = "conn_presentation_modeling::adapt_forward_ones"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 32
callee_symbol = "conn_presentation_modeling::adapt_forward_ones"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 32
target_end_line = 32

[[edges]]
edge_id = "e009"
caller_symbol = "conn_presentation_modeling::adapt_forward_normal"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 33
callee_symbol = "conn_presentation_modeling::adapt_forward_normal"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 33
target_end_line = 34

[[edges]]
edge_id = "e010"
caller_symbol = "conn_presentation_modeling::adapt_forward_uniform"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 35
callee_symbol = "conn_presentation_modeling::adapt_forward_uniform"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 35
target_end_line = 36

[[edges]]
edge_id = "e011"
caller_symbol = "conn_presentation_modeling::adapt_forward_contract_pair"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 46
callee_symbol = "conn_presentation_modeling::adapt_forward_contract_pair"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 46
target_end_line = 48

[[edges]]
edge_id = "e012"
caller_symbol = "conn_presentation_modeling::adapt_forward_contract_diag"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 50
callee_symbol = "conn_presentation_modeling::adapt_forward_contract_diag"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 50
target_end_line = 50

[[edges]]
edge_id = "e013"
caller_symbol = "conn_presentation_modeling::adapt_forward_contract_fermion"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 52
callee_symbol = "conn_presentation_modeling::adapt_forward_contract_fermion"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 52
target_end_line = 52

[[edges]]
edge_id = "e014"
caller_symbol = "conn_presentation_modeling::adapt_forward_fermion_dual"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 54
callee_symbol = "conn_presentation_modeling::adapt_forward_fermion_dual"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 54
target_end_line = 54

[[edges]]
edge_id = "e015"
caller_symbol = "conn_presentation_modeling::adapt_forward_svd"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 56
callee_symbol = "conn_presentation_modeling::adapt_forward_svd"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 56
target_end_line = 57

[[edges]]
edge_id = "e016"
caller_symbol = "conn_presentation_modeling::adapt_forward_qr"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 58
callee_symbol = "conn_presentation_modeling::adapt_forward_qr"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 58
target_end_line = 58

[[edges]]
edge_id = "e017"
caller_symbol = "conn_presentation_modeling::adapt_forward_eigh"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 59
callee_symbol = "conn_presentation_modeling::adapt_forward_eigh"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 59
target_end_line = 60

[[edges]]
edge_id = "e018"
caller_symbol = "conn_presentation_modeling::adapt_forward_eig"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 61
callee_symbol = "conn_presentation_modeling::adapt_forward_eig"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 61
target_end_line = 62

[[edges]]
edge_id = "e019"
caller_symbol = "conn_presentation_modeling::adapt_forward_lstsq"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 63
callee_symbol = "conn_presentation_modeling::adapt_forward_lstsq"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 63
target_end_line = 64

[[edges]]
edge_id = "e020"
caller_symbol = "conn_presentation_modeling::adapt_forward_exph"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
caller_line = 65
callee_symbol = "conn_presentation_modeling::adapt_forward_exph"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
target_start_line = 65
target_end_line = 66

[[edges]]
edge_id = "e021"
caller_symbol = "conn_presentation_modeling::adapt_forward_sort"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 153
callee_symbol = "conn_presentation_modeling::adapt_forward_sort"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.cpp"
target_start_line = 153
target_end_line = 155

[[edges]]
edge_id = "e022"
caller_symbol = "conn_presentation_modeling::adapt_forward_concatenate"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 157
callee_symbol = "conn_presentation_modeling::adapt_forward_concatenate"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.cpp"
target_start_line = 157
target_end_line = 160

[[edges]]
edge_id = "e023"
caller_symbol = "conn_presentation_modeling::adapt_forward_vstack"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 162
callee_symbol = "conn_presentation_modeling::adapt_forward_vstack"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.cpp"
target_start_line = 162
target_end_line = 165

[[edges]]
edge_id = "e024"
caller_symbol = "conn_presentation_modeling::adapt_forward_hstack"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 167
callee_symbol = "conn_presentation_modeling::adapt_forward_hstack"
callee_site = "protocol_adapt_forward"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.cpp"
target_start_line = 167
target_end_line = 170

[[edges]]
edge_id = "e025"
caller_symbol = "conn_presentation_modeling::adapt_forward_matmul"
caller_file = "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.cpp"
caller_line = 36
callee_symbol = "modeling::matmul_owned"
callee_site = "array_matrix_multiply"
bond_id = "conn_presentation_modeling"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp"
target_start_line = 9
target_end_line = 45
