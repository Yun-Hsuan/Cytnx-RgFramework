[header]
schema_version = "1.9"
trg_id = "trg_unitensor_krylov_solve_001"
rg_ref = "proto/modeling/unitensor_krylov_solve/unitensor_krylov_solve.rg"
site_id = "unitensor_krylov_solve"
law_rank = 0
lang = "cpp"
source_digest = "sha256:3c7c3f540ee51f6c030ea0ffab7c06eaa05a21ce732a860488bb55098b91c93e"

[[edges]]
edge_id = "e001"
caller_symbol = "unitensor_krylov_solve::lanczos_gnd_f64"
caller_file = "impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.cpp"
caller_line = 272
callee_symbol = "KrylovHop::matvec"
callee_site = "unitensor_krylov_solve"
bond_id = "edge_krylov_to_linop"
resolution = "explicit"
mechanism = "dynamic_dispatch"
target_file = "impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.hpp"
target_start_line = 19
target_end_line = 19

[[edges]]
edge_id = "e002"
caller_symbol = "unitensor_krylov_solve::lanczos_gnd_f64"
caller_file = "impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.cpp"
caller_line = 303
callee_symbol = "KrylovHop::matvec"
callee_site = "unitensor_krylov_solve"
bond_id = "edge_krylov_to_linop"
resolution = "explicit"
mechanism = "dynamic_dispatch"
target_file = "impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.hpp"
target_start_line = 19
target_end_line = 19

[[edges]]
edge_id = "e003"
caller_symbol = "unitensor_krylov_solve::lanczos_exp_f64"
caller_file = "impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.cpp"
caller_line = 430
callee_symbol = "KrylovHop::matvec"
callee_site = "unitensor_krylov_solve"
bond_id = "edge_krylov_to_linop"
resolution = "explicit"
mechanism = "dynamic_dispatch"
target_file = "impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.hpp"
target_start_line = 19
target_end_line = 19

[[edges]]
edge_id = "e004"
caller_symbol = "unitensor_krylov_solve::lanczos_exp_f64"
caller_file = "impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.cpp"
caller_line = 457
callee_symbol = "KrylovHop::matvec"
callee_site = "unitensor_krylov_solve"
bond_id = "edge_krylov_to_linop"
resolution = "explicit"
mechanism = "dynamic_dispatch"
target_file = "impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.hpp"
target_start_line = 19
target_end_line = 19

[[edges]]
edge_id = "e005"
caller_symbol = "unitensor_krylov_solve::arnoldi_exchange_f64"
caller_file = "impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.cpp"
caller_line = 534
callee_symbol = "KrylovHop::matvec"
callee_site = "unitensor_krylov_solve"
bond_id = "edge_krylov_to_linop"
resolution = "explicit"
mechanism = "dynamic_dispatch"
target_file = "impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.hpp"
target_start_line = 19
target_end_line = 19

[[edges]]
edge_id = "e006"
caller_symbol = "unitensor_krylov_solve::lanczos_gnd_f64"
caller_file = "impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.cpp"
caller_line = 227
callee_symbol = "conn_modeling_backend::stev_tridiag_f64"
callee_site = "conn_modeling_backend"
bond_id = "conn_modeling_backend"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.cpp"
target_start_line = 10
target_end_line = 13
