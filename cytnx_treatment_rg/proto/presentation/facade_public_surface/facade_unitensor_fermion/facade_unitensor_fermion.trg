[header]
schema_version = "1.9"
trg_id = "trg_facade_unitensor_fermion_001"
rg_ref = "proto/presentation/facade_public_surface/facade_unitensor_fermion/facade_unitensor_fermion.rg"
site_id = "facade_unitensor_fermion"
law_rank = 0
lang = "cpp"
source_digest = "sha256:d4a97a1d39c043c7e33baa7544d18c767717821bd415896ae58dc8414f3418ac"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::UniTensor::fermion_twists_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_fermion/facade_unitensor_fermion.cpp"
caller_line = 29
callee_symbol = "cytnx::UniTensor::twist_"
callee_site = "facade_unitensor_fermion"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_fermion/facade_unitensor_fermion.cpp"
target_start_line = 29
target_end_line = 38
