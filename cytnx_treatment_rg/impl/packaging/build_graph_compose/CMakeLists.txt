# Packaging plane build graph (DRAFT Slice-2). Pixi toolchain only.
# build_graph_compose::root_package
cmake_minimum_required(VERSION 3.31)
project(cytnx_treatment_rg LANGUAGES CXX)

include("${CMAKE_CURRENT_LIST_DIR}/../version_manifest_sync/version.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/../vendor_blas_resolve/vendor_blas_resolve.cmake")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CYTNX_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")

execute_process(
  COMMAND bash "${CYTNX_ROOT}/test/packaging/vendor_blas_resolve/vendor_isolation_check.sh"
  RESULT_VARIABLE _cytnx_vendor_iso
)
if(NOT _cytnx_vendor_iso EQUAL 0)
  message(FATAL_ERROR "vendor isolation check failed")
endif()

add_library(cytnx_ssot INTERFACE)
target_include_directories(cytnx_ssot INTERFACE "${CYTNX_ROOT}")

add_library(cytnx_memory_layout
  "${CYTNX_ROOT}/impl/memory_layout/memory_layout_compose/memory_layout_compose.cpp"
)
target_include_directories(cytnx_memory_layout PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_memory_layout PUBLIC cytnx_ssot)

add_library(cytnx_kernel_backend
  "${CYTNX_ROOT}/impl/kernel_backend/vendor_dense_host/kernel_dense_blas/kernel_dense_blas.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/vendor_host_native/kernel_host_native/kernel_host_native.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_op_handlers.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/op_fastpath_execute/_topo_handlers/fastpath_table_registry.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.cpp"
)
target_include_directories(cytnx_kernel_backend PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_kernel_backend PUBLIC cytnx_ssot)
cytnx_resolve_openblas(cytnx_kernel_backend)

# Per-connector libs: PUBLIC SSOT; Domain PRIVATE. No fat multi-Domain INTERFACE.
add_library(cytnx_conn_planner_memory
  "${CYTNX_ROOT}/impl/connectors/conn_planner_memory/protocol_adapt_forward/protocol_adapt_forward.cpp"
)
target_include_directories(cytnx_conn_planner_memory PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_conn_planner_memory
  PUBLIC cytnx_ssot
  PRIVATE cytnx_memory_layout
)

add_library(cytnx_planner
  "${CYTNX_ROOT}/impl/planner/planner_pipeline_compose/planner_pipeline_compose.cpp"
)
target_include_directories(cytnx_planner PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_planner
  PUBLIC cytnx_ssot
  PRIVATE cytnx_conn_planner_memory
)

add_library(cytnx_conn_modeling_planner
  "${CYTNX_ROOT}/impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.cpp"
)
target_include_directories(cytnx_conn_modeling_planner PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_conn_modeling_planner
  PUBLIC cytnx_ssot
  PRIVATE cytnx_planner
)

add_library(cytnx_conn_modeling_backend
  "${CYTNX_ROOT}/impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.cpp"
)
target_include_directories(cytnx_conn_modeling_backend PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_conn_modeling_backend
  PUBLIC cytnx_ssot
  PRIVATE cytnx_kernel_backend
)

add_library(cytnx_conn_planner_backend
  "${CYTNX_ROOT}/impl/connectors/conn_planner_backend/protocol_adapt_forward/protocol_adapt_forward.cpp"
)
target_include_directories(cytnx_conn_planner_backend PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_conn_planner_backend
  PUBLIC cytnx_ssot
  PRIVATE cytnx_kernel_backend
)

add_library(cytnx_conn_packaging_backend
  "${CYTNX_ROOT}/impl/connectors/conn_packaging_backend/protocol_adapt_forward/protocol_adapt_forward.cpp"
)
target_include_directories(cytnx_conn_packaging_backend PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_conn_packaging_backend PUBLIC cytnx_ssot)

# Header-only SSOT passthrough; no memory+kernel aggregation.
add_library(cytnx_conn_memory_backend INTERFACE)
target_include_directories(cytnx_conn_memory_backend INTERFACE "${CYTNX_ROOT}")
target_link_libraries(cytnx_conn_memory_backend INTERFACE cytnx_ssot)

add_library(cytnx_modeling
  "${CYTNX_ROOT}/impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_gemm_operate/array_gemm_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_det_operate/array_det_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_invm_operate/array_invm_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_qr_operate/array_qr_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_gesvd_operate/array_gesvd_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_svd_operate/array_svd_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_eigh_operate/array_eigh_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_eig_operate/array_eig_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_lstsq_operate/array_lstsq_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/unitensor_dense_operate/unitensor_dense_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/unitensor_pair_contract/unitensor_pair_contract.cpp"
  "${CYTNX_ROOT}/impl/modeling/unitensor_block_operate/unitensor_block_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/unitensor_fermion_operate/unitensor_fermion_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/unitensor_block_decompose/unitensor_block_decompose.cpp"
  "${CYTNX_ROOT}/impl/modeling/linop_matvec_apply/linop_matvec_apply.cpp"
  "${CYTNX_ROOT}/impl/modeling/unitensor_krylov_solve/unitensor_krylov_solve.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_fill_operate/array_fill_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_kron_operate/array_kron_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_exph_operate/array_exph_operate.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_algo_arrange/array_algo_arrange.cpp"
  "${CYTNX_ROOT}/impl/modeling/array_stat_histogram/array_stat_histogram.cpp"
  "${CYTNX_ROOT}/impl/modeling/network_ncon_execute/network_ncon_execute.cpp"
)
target_include_directories(cytnx_modeling PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_modeling
  PUBLIC cytnx_ssot
  PRIVATE
    cytnx_conn_modeling_planner
    cytnx_conn_modeling_backend
)

add_library(cytnx_conn_presentation_memory
  "${CYTNX_ROOT}/impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.cpp"
)
target_include_directories(cytnx_conn_presentation_memory PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_conn_presentation_memory
  PUBLIC cytnx_ssot
  PRIVATE cytnx_memory_layout
)

add_library(cytnx_conn_presentation_modeling
  "${CYTNX_ROOT}/impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.cpp"
)
target_include_directories(cytnx_conn_presentation_modeling PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_conn_presentation_modeling
  PUBLIC cytnx_ssot
  PRIVATE cytnx_modeling
)

add_library(cytnx_presentation
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_state_read/unitensor_state_read.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_state_write/unitensor_state_write.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_linalg_matmul/facade_linalg_matmul.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_arith/facade_unitensor_arith.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_convert/facade_unitensor_convert.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_product_free/linalg_product_free.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_factor_free/linalg_factor_free.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_expm_free/linalg_expm_free.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_linalg_ops/_topo_linalg_krylov_free/linalg_krylov_free.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_array_factory/facade_array_factory.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_algo_arrange/facade_algo_arrange.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_random_fill/facade_random_fill.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_physics_array/facade_physics_array.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_linop_apply/facade_linop_apply.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_label/facade_unitensor_label.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_store/facade_unitensor_store.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_bond_space/_topo_scalar_value_apply/scalar_value_apply.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_block/facade_unitensor_block.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_contract/facade_unitensor_contract.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_fermion/facade_unitensor_fermion.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_unitensor_factory/facade_unitensor_factory.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_storage_bytes/facade_storage_bytes.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_network_launch/_topo_network_parse_text/network_parse_text.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_network_launch/_topo_network_order_search/network_order_search.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_ncon_launch/facade_ncon_launch.cpp"
  "${CYTNX_ROOT}/impl/presentation/facade_public_surface/facade_gncon_launch/facade_gncon_launch.cpp"
)
target_include_directories(cytnx_presentation PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_presentation
  PUBLIC cytnx_ssot cytnx_conn_presentation_modeling cytnx_conn_presentation_memory
)

enable_testing()
find_package(GTest REQUIRED)

add_executable(facade_unitensor_shell_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell_test.cpp"
)
target_include_directories(facade_unitensor_shell_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_unitensor_shell_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_unitensor_shell_test COMMAND facade_unitensor_shell_test)

add_executable(unitensor_core_init_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_core_init/unitensor_core_init_test.cpp"
)
target_include_directories(unitensor_core_init_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(unitensor_core_init_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME unitensor_core_init_test COMMAND unitensor_core_init_test)

add_executable(unitensor_state_read_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_state_read/unitensor_state_read_test.cpp"
)
target_include_directories(unitensor_state_read_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(unitensor_state_read_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME unitensor_state_read_test COMMAND unitensor_state_read_test)

add_executable(unitensor_state_write_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_shell/_topo_unitensor_state_write/unitensor_state_write_test.cpp"
)
target_include_directories(unitensor_state_write_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(unitensor_state_write_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME unitensor_state_write_test COMMAND unitensor_state_write_test)

add_executable(facade_unitensor_layout_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout_test.cpp"
)
target_include_directories(facade_unitensor_layout_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_unitensor_layout_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_unitensor_layout_test COMMAND facade_unitensor_layout_test)

add_executable(facade_linalg_matmul_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_linalg_matmul/facade_linalg_matmul_test.cpp"
)
target_include_directories(facade_linalg_matmul_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_linalg_matmul_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_linalg_matmul_test COMMAND facade_linalg_matmul_test)

add_executable(facade_unitensor_access_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access_test.cpp"
)
target_include_directories(facade_unitensor_access_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_unitensor_access_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_unitensor_access_test COMMAND facade_unitensor_access_test)

add_executable(facade_unitensor_arith_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_arith/facade_unitensor_arith_test.cpp"
)
target_include_directories(facade_unitensor_arith_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_unitensor_arith_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_unitensor_arith_test COMMAND facade_unitensor_arith_test)

add_executable(facade_unitensor_convert_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_convert/facade_unitensor_convert_test.cpp"
)
target_include_directories(facade_unitensor_convert_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_unitensor_convert_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_unitensor_convert_test COMMAND facade_unitensor_convert_test)

add_executable(facade_linop_apply_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_linop_apply/facade_linop_apply_test.cpp"
)
target_include_directories(facade_linop_apply_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_linop_apply_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_linop_apply_test COMMAND facade_linop_apply_test)

add_executable(facade_later_groups_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops_test.cpp"
)
target_include_directories(facade_later_groups_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_later_groups_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_later_groups_test COMMAND facade_later_groups_test)

add_executable(facade_gncon_launch_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_gncon_launch/facade_gncon_launch_test.cpp"
)
target_include_directories(facade_gncon_launch_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_gncon_launch_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_gncon_launch_test COMMAND facade_gncon_launch_test)

add_executable(facade_network_launch_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_network_launch/facade_network_launch_test.cpp"
)
target_include_directories(facade_network_launch_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_network_launch_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_network_launch_test COMMAND facade_network_launch_test)

add_executable(network_parse_text_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_network_launch/_topo_network_parse_text/network_parse_text_test.cpp"
)
target_include_directories(network_parse_text_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(network_parse_text_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME network_parse_text_test COMMAND network_parse_text_test)

add_executable(network_order_search_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_network_launch/_topo_network_order_search/network_order_search_test.cpp"
)
target_include_directories(network_order_search_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(network_order_search_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME network_order_search_test COMMAND network_order_search_test)

add_executable(facade_ncon_launch_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_ncon_launch/facade_ncon_launch_test.cpp"
)
target_include_directories(facade_ncon_launch_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_ncon_launch_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_ncon_launch_test COMMAND facade_ncon_launch_test)

add_executable(facade_storage_bytes_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_storage_bytes/facade_storage_bytes_test.cpp"
)
target_include_directories(facade_storage_bytes_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_storage_bytes_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_storage_bytes_test COMMAND facade_storage_bytes_test)

add_executable(facade_bond_space_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_bond_space/facade_bond_space_test.cpp"
)
target_include_directories(facade_bond_space_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_bond_space_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_bond_space_test COMMAND facade_bond_space_test)

add_executable(symmetry_rule_apply_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_bond_space/_topo_symmetry_rule_apply/symmetry_rule_apply_test.cpp"
)
target_include_directories(symmetry_rule_apply_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(symmetry_rule_apply_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME symmetry_rule_apply_test COMMAND symmetry_rule_apply_test)

add_executable(bond_value_apply_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_bond_space/_topo_bond_value_apply/bond_value_apply_test.cpp"
)
target_include_directories(bond_value_apply_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(bond_value_apply_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME bond_value_apply_test COMMAND bond_value_apply_test)

add_executable(scalar_value_apply_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_bond_space/_topo_scalar_value_apply/scalar_value_apply_test.cpp"
)
target_include_directories(scalar_value_apply_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(scalar_value_apply_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME scalar_value_apply_test COMMAND scalar_value_apply_test)

add_executable(facade_unitensor_label_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_label/facade_unitensor_label_test.cpp"
)
target_include_directories(facade_unitensor_label_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_unitensor_label_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_unitensor_label_test COMMAND facade_unitensor_label_test)

add_executable(facade_unitensor_block_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_block/facade_unitensor_block_test.cpp"
)
target_include_directories(facade_unitensor_block_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_unitensor_block_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_unitensor_block_test COMMAND facade_unitensor_block_test)

add_executable(facade_unitensor_contract_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_contract/facade_unitensor_contract_test.cpp"
)
target_include_directories(facade_unitensor_contract_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_unitensor_contract_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_unitensor_contract_test COMMAND facade_unitensor_contract_test)

add_executable(facade_unitensor_fermion_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_fermion/facade_unitensor_fermion_test.cpp"
)
target_include_directories(facade_unitensor_fermion_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_unitensor_fermion_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_unitensor_fermion_test COMMAND facade_unitensor_fermion_test)

add_executable(facade_unitensor_store_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_store/facade_unitensor_store_test.cpp"
)
target_include_directories(facade_unitensor_store_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_unitensor_store_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_unitensor_store_test COMMAND facade_unitensor_store_test)

add_executable(facade_unitensor_factory_test
  "${CYTNX_ROOT}/test/presentation/facade_public_surface/facade_unitensor_factory/facade_unitensor_factory_test.cpp"
)
target_include_directories(facade_unitensor_factory_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(facade_unitensor_factory_test PRIVATE cytnx_presentation GTest::gtest GTest::gtest_main)
add_test(NAME facade_unitensor_factory_test COMMAND facade_unitensor_factory_test)
add_executable(array_matrix_multiply_test
  "${CYTNX_ROOT}/test/modeling/array_matrix_multiply/array_matrix_multiply_test.cpp"
)
target_include_directories(array_matrix_multiply_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_matrix_multiply_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_matrix_multiply_test COMMAND array_matrix_multiply_test)

add_executable(array_gemm_operate_test
  "${CYTNX_ROOT}/test/modeling/array_gemm_operate/array_gemm_operate_test.cpp"
)
target_include_directories(array_gemm_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_gemm_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_gemm_operate_test COMMAND array_gemm_operate_test)

add_executable(array_det_operate_test
  "${CYTNX_ROOT}/test/modeling/array_det_operate/array_det_operate_test.cpp"
)
target_include_directories(array_det_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_det_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_det_operate_test COMMAND array_det_operate_test)

add_executable(array_pair_compose_test
  "${CYTNX_ROOT}/test/modeling/array_pair_compose/array_pair_compose_test.cpp"
)
target_include_directories(array_pair_compose_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_pair_compose_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_pair_compose_test COMMAND array_pair_compose_test)

add_executable(array_sv_truncate_test
  "${CYTNX_ROOT}/test/modeling/array_sv_truncate/array_sv_truncate_test.cpp"
)
target_include_directories(array_sv_truncate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_sv_truncate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_sv_truncate_test COMMAND array_sv_truncate_test)

add_executable(array_diag_operate_test
  "${CYTNX_ROOT}/test/modeling/array_diag_operate/array_diag_operate_test.cpp"
)
target_include_directories(array_diag_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_diag_operate_test PRIVATE cytnx_ssot GTest::gtest GTest::gtest_main)
add_test(NAME array_diag_operate_test COMMAND array_diag_operate_test)

add_executable(layout_dense_contiguous_test
  "${CYTNX_ROOT}/test/memory_layout/layout_dense_contiguous/layout_dense_contiguous_test.cpp"
)
target_include_directories(layout_dense_contiguous_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(layout_dense_contiguous_test PRIVATE cytnx_ssot GTest::gtest GTest::gtest_main)
add_test(NAME layout_dense_contiguous_test COMMAND layout_dense_contiguous_test)

add_executable(protocol_adapt_forward_presentation_memory_test
  "${CYTNX_ROOT}/test/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward_test.cpp"
)
target_include_directories(protocol_adapt_forward_presentation_memory_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(protocol_adapt_forward_presentation_memory_test PRIVATE cytnx_conn_presentation_memory GTest::gtest GTest::gtest_main)
add_test(NAME protocol_adapt_forward_presentation_memory_test COMMAND protocol_adapt_forward_presentation_memory_test)

add_executable(protocol_adapt_forward_presentation_test
  "${CYTNX_ROOT}/test/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward_test.cpp"
)
target_include_directories(protocol_adapt_forward_presentation_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(protocol_adapt_forward_presentation_test PRIVATE cytnx_conn_presentation_modeling GTest::gtest GTest::gtest_main)
add_test(NAME protocol_adapt_forward_presentation_test COMMAND protocol_adapt_forward_presentation_test)

add_executable(protocol_adapt_reverse_presentation_test
  "${CYTNX_ROOT}/test/connectors/conn_presentation_modeling/protocol_adapt_reverse/protocol_adapt_reverse_test.cpp"
)
target_include_directories(protocol_adapt_reverse_presentation_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(protocol_adapt_reverse_presentation_test PRIVATE cytnx_ssot GTest::gtest GTest::gtest_main)
add_test(NAME protocol_adapt_reverse_presentation_test COMMAND protocol_adapt_reverse_presentation_test)

add_executable(protocol_schema_define_presentation_test
  "${CYTNX_ROOT}/test/connectors/conn_presentation_modeling/protocol_schema_define/protocol_schema_define_test.cpp"
)
target_include_directories(protocol_schema_define_presentation_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(protocol_schema_define_presentation_test PRIVATE cytnx_ssot GTest::gtest GTest::gtest_main)
add_test(NAME protocol_schema_define_presentation_test COMMAND protocol_schema_define_presentation_test)

add_executable(kernel_dense_lapack_test
  "${CYTNX_ROOT}/test/kernel_backend/vendor_dense_host/kernel_dense_lapack/kernel_dense_lapack_test.cpp"
)
target_include_directories(kernel_dense_lapack_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(kernel_dense_lapack_test PRIVATE cytnx_kernel_backend GTest::gtest GTest::gtest_main)
add_test(NAME kernel_dense_lapack_test COMMAND kernel_dense_lapack_test)

add_executable(kernel_host_native_permute_test
  "${CYTNX_ROOT}/test/kernel_backend/vendor_host_native/kernel_host_native/kernel_host_native_permute_test.cpp"
)
target_include_directories(kernel_host_native_permute_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(kernel_host_native_permute_test PRIVATE cytnx_kernel_backend GTest::gtest GTest::gtest_main)
add_test(NAME kernel_host_native_permute_test COMMAND kernel_host_native_permute_test)

add_executable(op_fastpath_table_test
  "${CYTNX_ROOT}/test/kernel_backend/op_fastpath_execute/_topo_handlers/op_fastpath_table_test.cpp"
)
target_include_directories(op_fastpath_table_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(op_fastpath_table_test PRIVATE cytnx_kernel_backend GTest::gtest GTest::gtest_main)
add_test(NAME op_fastpath_table_test COMMAND op_fastpath_table_test)

add_executable(array_invm_operate_test
  "${CYTNX_ROOT}/test/modeling/array_invm_operate/array_invm_operate_test.cpp"
)
target_include_directories(array_invm_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_invm_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_invm_operate_test COMMAND array_invm_operate_test)

add_executable(array_lstsq_operate_test
  "${CYTNX_ROOT}/test/modeling/array_lstsq_operate/array_lstsq_operate_test.cpp"
)
target_include_directories(array_lstsq_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_lstsq_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_lstsq_operate_test COMMAND array_lstsq_operate_test)

add_executable(array_eig_operate_test
  "${CYTNX_ROOT}/test/modeling/array_eig_operate/array_eig_operate_test.cpp"
)
target_include_directories(array_eig_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_eig_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_eig_operate_test COMMAND array_eig_operate_test)

add_executable(array_eigh_operate_test
  "${CYTNX_ROOT}/test/modeling/array_eigh_operate/array_eigh_operate_test.cpp"
)
target_include_directories(array_eigh_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_eigh_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_eigh_operate_test COMMAND array_eigh_operate_test)

add_executable(array_svd_operate_test
  "${CYTNX_ROOT}/test/modeling/array_svd_operate/array_svd_operate_test.cpp"
)
target_include_directories(array_svd_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_svd_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_svd_operate_test COMMAND array_svd_operate_test)

add_executable(array_gesvd_operate_test
  "${CYTNX_ROOT}/test/modeling/array_gesvd_operate/array_gesvd_operate_test.cpp"
)
target_include_directories(array_gesvd_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_gesvd_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_gesvd_operate_test COMMAND array_gesvd_operate_test)

add_executable(array_qr_operate_test
  "${CYTNX_ROOT}/test/modeling/array_qr_operate/array_qr_operate_test.cpp"
)
target_include_directories(array_qr_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_qr_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_qr_operate_test COMMAND array_qr_operate_test)

add_executable(unitensor_identity_state_test
  "${CYTNX_ROOT}/test/modeling/unitensor_identity_state/unitensor_identity_state_test.cpp"
)
target_include_directories(unitensor_identity_state_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(unitensor_identity_state_test PRIVATE cytnx_ssot GTest::gtest GTest::gtest_main)
add_test(NAME unitensor_identity_state_test COMMAND unitensor_identity_state_test)

add_executable(unitensor_dense_operate_test
  "${CYTNX_ROOT}/test/modeling/unitensor_dense_operate/unitensor_dense_operate_test.cpp"
)
target_include_directories(unitensor_dense_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(unitensor_dense_operate_test PRIVATE cytnx_modeling cytnx_kernel_backend GTest::gtest GTest::gtest_main)
add_test(NAME unitensor_dense_operate_test COMMAND unitensor_dense_operate_test)

add_executable(unitensor_pair_contract_test
  "${CYTNX_ROOT}/test/modeling/unitensor_pair_contract/unitensor_pair_contract_test.cpp"
)
target_include_directories(unitensor_pair_contract_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(unitensor_pair_contract_test PRIVATE cytnx_modeling cytnx_kernel_backend GTest::gtest GTest::gtest_main)
add_test(NAME unitensor_pair_contract_test COMMAND unitensor_pair_contract_test)

add_executable(unitensor_block_operate_test
  "${CYTNX_ROOT}/test/modeling/unitensor_block_operate/unitensor_block_operate_test.cpp"
)
target_include_directories(unitensor_block_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(unitensor_block_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME unitensor_block_operate_test COMMAND unitensor_block_operate_test)

add_executable(unitensor_fermion_operate_test
  "${CYTNX_ROOT}/test/modeling/unitensor_fermion_operate/unitensor_fermion_operate_test.cpp"
)
target_include_directories(unitensor_fermion_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(unitensor_fermion_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME unitensor_fermion_operate_test COMMAND unitensor_fermion_operate_test)

add_executable(unitensor_block_decompose_test
  "${CYTNX_ROOT}/test/modeling/unitensor_block_decompose/unitensor_block_decompose_test.cpp"
)
target_include_directories(unitensor_block_decompose_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(unitensor_block_decompose_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME unitensor_block_decompose_test COMMAND unitensor_block_decompose_test)

add_executable(linop_matvec_apply_test
  "${CYTNX_ROOT}/test/modeling/linop_matvec_apply/linop_matvec_apply_test.cpp"
)
target_include_directories(linop_matvec_apply_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(linop_matvec_apply_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME linop_matvec_apply_test COMMAND linop_matvec_apply_test)

add_executable(array_fill_operate_test
  "${CYTNX_ROOT}/test/modeling/array_fill_operate/array_fill_operate_test.cpp"
)
target_include_directories(array_fill_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_fill_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_fill_operate_test COMMAND array_fill_operate_test)

add_executable(array_algo_arrange_test
  "${CYTNX_ROOT}/test/modeling/array_algo_arrange/array_algo_arrange_test.cpp"
)
target_include_directories(array_algo_arrange_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_algo_arrange_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_algo_arrange_test COMMAND array_algo_arrange_test)

add_executable(array_stat_histogram_test
  "${CYTNX_ROOT}/test/modeling/array_stat_histogram/array_stat_histogram_test.cpp"
)
target_include_directories(array_stat_histogram_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_stat_histogram_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_stat_histogram_test COMMAND array_stat_histogram_test)

add_executable(network_ncon_execute_test
  "${CYTNX_ROOT}/test/modeling/network_ncon_execute/network_ncon_execute_test.cpp"
)
target_include_directories(network_ncon_execute_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(network_ncon_execute_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME network_ncon_execute_test COMMAND network_ncon_execute_test)

add_executable(array_kron_operate_test
  "${CYTNX_ROOT}/test/modeling/array_kron_operate/array_kron_operate_test.cpp"
)
target_include_directories(array_kron_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_kron_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_kron_operate_test COMMAND array_kron_operate_test)

add_executable(array_exph_operate_test
  "${CYTNX_ROOT}/test/modeling/array_exph_operate/array_exph_operate_test.cpp"
)
target_include_directories(array_exph_operate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_exph_operate_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_exph_operate_test COMMAND array_exph_operate_test)

add_executable(unitensor_krylov_solve_test
  "${CYTNX_ROOT}/test/modeling/unitensor_krylov_solve/unitensor_krylov_solve_test.cpp"
)
target_include_directories(unitensor_krylov_solve_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(unitensor_krylov_solve_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME unitensor_krylov_solve_test COMMAND unitensor_krylov_solve_test)

add_executable(bond_space_validate_test
  "${CYTNX_ROOT}/test/modeling/bond_space_validate/bond_space_validate_test.cpp"
)
target_include_directories(bond_space_validate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(bond_space_validate_test PRIVATE cytnx_ssot GTest::gtest GTest::gtest_main)
add_test(NAME bond_space_validate_test COMMAND bond_space_validate_test)

add_executable(symmetry_rule_validate_test
  "${CYTNX_ROOT}/test/modeling/symmetry_rule_validate/symmetry_rule_validate_test.cpp"
)
target_include_directories(symmetry_rule_validate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(symmetry_rule_validate_test PRIVATE cytnx_ssot GTest::gtest GTest::gtest_main)
add_test(NAME symmetry_rule_validate_test COMMAND symmetry_rule_validate_test)

add_executable(physics_operator_build_test
  "${CYTNX_ROOT}/test/modeling/physics_operator_build/physics_operator_build_test.cpp"
)
target_include_directories(physics_operator_build_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(physics_operator_build_test PRIVATE cytnx_ssot GTest::gtest GTest::gtest_main)
add_test(NAME physics_operator_build_test COMMAND physics_operator_build_test)

add_executable(layout_backend_negotiate_test
  "${CYTNX_ROOT}/test/planner/layout_backend_negotiate/layout_backend_negotiate_test.cpp"
)
target_include_directories(layout_backend_negotiate_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(layout_backend_negotiate_test PRIVATE cytnx_ssot GTest::gtest GTest::gtest_main)
add_test(NAME layout_backend_negotiate_test COMMAND layout_backend_negotiate_test)

add_executable(arena_reuse_harness_test
  "${CYTNX_ROOT}/test/e2e/arena_reuse_harness_test.cpp"
)
target_include_directories(arena_reuse_harness_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(arena_reuse_harness_test PRIVATE
  cytnx_conn_modeling_planner
  cytnx_conn_modeling_backend
  GTest::gtest
  GTest::gtest_main
)
add_test(NAME arena_reuse_harness_test COMMAND arena_reuse_harness_test)

add_executable(unitensor_integration_gates_test
  "${CYTNX_ROOT}/test/e2e/unitensor_integration_gates_test.cpp"
)
target_include_directories(unitensor_integration_gates_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(unitensor_integration_gates_test PRIVATE
  cytnx_modeling
  cytnx_kernel_backend
  GTest::gtest
  GTest::gtest_main
)
add_test(NAME unitensor_integration_gates_test COMMAND unitensor_integration_gates_test)

add_executable(itebd_dense_tfim_test
  "${CYTNX_ROOT}/test/e2e/itebd_dense_tfim_test.cpp"
)
target_include_directories(itebd_dense_tfim_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(itebd_dense_tfim_test PRIVATE
  cytnx_presentation
  GTest::gtest
  GTest::gtest_main
)
add_test(NAME itebd_dense_tfim_test COMMAND itebd_dense_tfim_test)

# O2a: modeling sources must not include Domain paths or non-endpoint connectors.
file(GLOB_RECURSE CYTNX_MODELING_SOURCES
  "${CYTNX_ROOT}/impl/modeling/*.*"
)
foreach(_src IN LISTS CYTNX_MODELING_SOURCES)
  file(READ "${_src}" _src_txt)
  if(_src_txt MATCHES "impl/memory_layout/")
    message(FATAL_ERROR "O2 include gate: ${_src} must not include impl/memory_layout/")
  endif()
  if(_src_txt MATCHES "impl/planner/")
    message(FATAL_ERROR "O2 include gate: ${_src} must not include impl/planner/")
  endif()
  if(_src_txt MATCHES "impl/kernel_backend/")
    message(FATAL_ERROR "O2 include gate: ${_src} must not include impl/kernel_backend/")
  endif()
  if(_src_txt MATCHES "impl/connectors/conn_planner_memory/")
    message(FATAL_ERROR
      "O2 include gate: ${_src} must not include conn_planner_memory (non-endpoint)")
  endif()
  if(_src_txt MATCHES "impl/connectors/conn_memory_backend/")
    message(FATAL_ERROR
      "O2 include gate: ${_src} must not include conn_memory_backend (non-endpoint)")
  endif()
endforeach()

# O2b: connector public headers must not include Domain plane paths.
file(GLOB_RECURSE CYTNX_CONN_HEADERS
  "${CYTNX_ROOT}/impl/connectors/*/protocol_adapt_forward/protocol_adapt_forward.hpp"
)
foreach(_src IN LISTS CYTNX_CONN_HEADERS)
  file(READ "${_src}" _src_txt)
  if(_src_txt MATCHES "impl/planner/")
    message(FATAL_ERROR "O2 connector hpp gate: ${_src} must not include impl/planner/")
  endif()
  if(_src_txt MATCHES "impl/memory_layout/")
    message(FATAL_ERROR "O2 connector hpp gate: ${_src} must not include impl/memory_layout/")
  endif()
  if(_src_txt MATCHES "impl/kernel_backend/")
    message(FATAL_ERROR "O2 connector hpp gate: ${_src} must not include impl/kernel_backend/")
  endif()
  if(_src_txt MATCHES "impl/packaging/")
    message(FATAL_ERROR "O2 connector hpp gate: ${_src} must not include impl/packaging/")
  endif()
  if(_src_txt MATCHES "impl/modeling/")
    message(FATAL_ERROR "O2 connector hpp gate: ${_src} must not include impl/modeling/")
  endif()
endforeach()

message(STATUS "cytnx packaging gate version ${CYTNX_VERSION_STRING}")
message(STATUS "OpenBLAS via Pixi pkg-config; host /usr toolchain is not SSOT")
