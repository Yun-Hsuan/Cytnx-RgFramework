[header]
schema_version = "1.9"
trg_id = "trg_facade_unitensor_wrap_001"
rg_ref = "proto/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.rg"
site_id = "facade_unitensor_wrap"
law_rank = 0
lang = "cpp"
source_digest = "sha256:d4a97a1d39c043c7e33baa7544d18c767717821bd415896ae58dc8414f3418ac"

[[edges]]
edge_id = "e001"
caller_symbol = "cytnx::UniTensor::svd"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 524
callee_symbol = "cytnx::UniTensor::svd"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 536
target_end_line = 539

[[edges]]
edge_id = "e002"
caller_symbol = "cytnx::UniTensor::eigh"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 529
callee_symbol = "cytnx::UniTensor::eigh"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 541
target_end_line = 544

[[edges]]
edge_id = "e003"
caller_symbol = "cytnx::UniTensor::norm"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 272
callee_symbol = "cytnx::UniTensor::norm"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 280
target_end_line = 293

[[edges]]
edge_id = "e004"
caller_symbol = "cytnx::UniTensor::inv"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 60
callee_symbol = "cytnx::UniTensor::inv"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 433
target_end_line = 437

[[edges]]
edge_id = "e005"
caller_symbol = "cytnx::UniTensor::inv_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 60
callee_symbol = "cytnx::UniTensor::inv_"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 435
target_end_line = 435

[[edges]]
edge_id = "e006"
caller_symbol = "cytnx::UniTensor::conj"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 167
callee_symbol = "cytnx::UniTensor::conj"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 168
target_end_line = 172

[[edges]]
edge_id = "e007"
caller_symbol = "cytnx::UniTensor::conj_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 143
callee_symbol = "cytnx::UniTensor::conj_"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 170
target_end_line = 170

[[edges]]
edge_id = "e008"
caller_symbol = "cytnx::UniTensor::pow"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 97
callee_symbol = "cytnx::UniTensor::pow"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 102
target_end_line = 102

[[edges]]
edge_id = "e009"
caller_symbol = "cytnx::UniTensor::pow_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 97
callee_symbol = "cytnx::UniTensor::pow_"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 405
target_end_line = 405

[[edges]]
edge_id = "e010"
caller_symbol = "cytnx::UniTensor::trace"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 183
callee_symbol = "cytnx::UniTensor::trace"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 183
target_end_line = 197

[[edges]]
edge_id = "e011"
caller_symbol = "cytnx::UniTensor::transpose"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 451
callee_symbol = "cytnx::UniTensor::transpose"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 463
target_end_line = 467

[[edges]]
edge_id = "e012"
caller_symbol = "cytnx::UniTensor::transpose_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 453
callee_symbol = "cytnx::UniTensor::transpose_"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 465
target_end_line = 465

[[edges]]
edge_id = "e013"
caller_symbol = "cytnx::UniTensor::dagger"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 473
callee_symbol = "cytnx::UniTensor::dagger"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 485
target_end_line = 489

[[edges]]
edge_id = "e014"
caller_symbol = "cytnx::UniTensor::dagger_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 475
callee_symbol = "cytnx::UniTensor::dagger_"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 487
target_end_line = 487

[[edges]]
edge_id = "e015"
caller_symbol = "cytnx::UniTensor::normalize"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 485
callee_symbol = "cytnx::UniTensor::normalize"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 497
target_end_line = 501

[[edges]]
edge_id = "e016"
caller_symbol = "cytnx::UniTensor::normalize_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 487
callee_symbol = "cytnx::UniTensor::normalize_"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 499
target_end_line = 499

[[edges]]
edge_id = "e017"
caller_symbol = "cytnx::UniTensor::inv_m"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 534
callee_symbol = "cytnx::UniTensor::inv_m"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 546
target_end_line = 546

[[edges]]
edge_id = "e018"
caller_symbol = "cytnx::UniTensor::inv_m_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 536
callee_symbol = "cytnx::UniTensor::inv_m_"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 536
target_end_line = 590

[[edges]]
edge_id = "e019"
caller_symbol = "cytnx::UniTensor::abs_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 301
callee_symbol = "cytnx::UniTensor::abs_"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 309
target_end_line = 359

[[edges]]
edge_id = "e020"
caller_symbol = "cytnx::UniTensor::exp_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 360
callee_symbol = "cytnx::UniTensor::exp_"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 368
target_end_line = 401

[[edges]]
edge_id = "e021"
caller_symbol = "cytnx::UniTensor::trace_"
caller_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
caller_line = 261
callee_symbol = "cytnx::UniTensor::trace_"
callee_site = "facade_unitensor_wrap"
bond_id = "LOCAL"
resolution = "explicit"
mechanism = "direct_call"
target_file = "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
target_start_line = 262
target_end_line = 274
