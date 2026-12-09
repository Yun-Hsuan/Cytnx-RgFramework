[header]
schema_version = "1.9"
trg_id = "trg_backend_dispatch_compose_001"
rg_ref = "proto/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.rg"
site_id = "backend_dispatch_compose"
law_rank = 0
lang = "cpp"
source_digest = "sha256:608f9b2619adb579bb07eda986de79afab55d59e553367622bcb312c124db8a4"

[[edges]]
edge_id = "e001"
caller_symbol = "kernel::dispatch_execute"
caller_file = "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.cpp"
caller_line = 12
callee_symbol = "bind_schedule"
callee_site = "plan_schedule_bind"
bond_id = "edge_dispatch_to_bind"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.hpp"
target_start_line = 5
target_end_line = 6

[[edges]]
edge_id = "e002"
caller_symbol = "kernel::dispatch_execute"
caller_file = "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.cpp"
caller_line = 14
callee_symbol = "execute"
callee_site = "op_fastpath_execute"
bond_id = "edge_dispatch_to_fast"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.hpp"
target_start_line = 7
target_end_line = 9

[[edges]]
edge_id = "e003"
caller_symbol = "kernel::dispatch_bind"
caller_file = "impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.cpp"
caller_line = 7
callee_symbol = "bind_schedule"
callee_site = "plan_schedule_bind"
bond_id = "edge_dispatch_to_bind"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.hpp"
target_start_line = 5
target_end_line = 6
