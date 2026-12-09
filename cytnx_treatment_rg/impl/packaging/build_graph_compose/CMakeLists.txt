# Packaging plane build graph (DRAFT Slice-2). Pixi toolchain only.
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
  "${CYTNX_ROOT}/impl/kernel_backend/vendor_openblas/kernel_dense_blas/kernel_dense_blas.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/vendor_openblas/kernel_dense_lapack/kernel_dense_lapack.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/vendor_host_native/kernel_host_native/kernel_host_native.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.cpp"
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
)
target_include_directories(cytnx_modeling PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_modeling
  PUBLIC cytnx_ssot
  PRIVATE
    cytnx_conn_modeling_planner
    cytnx_conn_modeling_backend
)

enable_testing()
find_package(GTest REQUIRED)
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

add_executable(kernel_dense_lapack_test
  "${CYTNX_ROOT}/test/kernel_backend/vendor_openblas/kernel_dense_lapack/kernel_dense_lapack_test.cpp"
)
target_include_directories(kernel_dense_lapack_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(kernel_dense_lapack_test PRIVATE cytnx_kernel_backend GTest::gtest GTest::gtest_main)
add_test(NAME kernel_dense_lapack_test COMMAND kernel_dense_lapack_test)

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
