# Packaging plane build graph (DRAFT Slice-2). Pixi toolchain only.
cmake_minimum_required(VERSION 3.31)
project(cytnx_treatment_rg LANGUAGES CXX)

include("${CMAKE_CURRENT_LIST_DIR}/../version_manifest_sync/version.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/../vendor_blas_resolve/vendor_blas_resolve.cmake")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CYTNX_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")

add_library(cytnx_ssot INTERFACE)
target_include_directories(cytnx_ssot INTERFACE "${CYTNX_ROOT}")

add_library(cytnx_memory_layout
  "${CYTNX_ROOT}/impl/memory_layout/memory_layout_compose/memory_layout_compose.cpp"
)
target_include_directories(cytnx_memory_layout PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_memory_layout PUBLIC cytnx_ssot)

add_library(cytnx_kernel_backend
  "${CYTNX_ROOT}/impl/kernel_backend/kernel_dense_blas/kernel_dense_blas.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/kernel_host_native/kernel_host_native.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/plan_schedule_bind/plan_schedule_bind.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/op_fastpath_execute/op_fastpath_execute.cpp"
  "${CYTNX_ROOT}/impl/kernel_backend/backend_dispatch_compose/backend_dispatch_compose.cpp"
)
target_include_directories(cytnx_kernel_backend PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_kernel_backend PUBLIC cytnx_ssot)
cytnx_resolve_openblas(cytnx_kernel_backend)

add_library(cytnx_planner
  "${CYTNX_ROOT}/impl/planner/planner_pipeline_compose/planner_pipeline_compose.cpp"
)
target_include_directories(cytnx_planner PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_planner PUBLIC cytnx_ssot)
# Fail-closed: do not link cytnx_memory_layout or cytnx_kernel_backend into planner.

add_library(cytnx_connectors INTERFACE)
target_include_directories(cytnx_connectors INTERFACE "${CYTNX_ROOT}")
target_link_libraries(cytnx_connectors INTERFACE cytnx_planner cytnx_memory_layout cytnx_kernel_backend)

add_library(cytnx_modeling
  "${CYTNX_ROOT}/impl/modeling/array_matrix_multiply/array_matrix_multiply.cpp"
)
target_include_directories(cytnx_modeling PUBLIC "${CYTNX_ROOT}")
target_link_libraries(cytnx_modeling PUBLIC cytnx_ssot cytnx_connectors)
# Fail-closed: modeling must not link planner/memory/kernel directly.

enable_testing()
find_package(GTest REQUIRED)
add_executable(array_matrix_multiply_test
  "${CYTNX_ROOT}/test/modeling/array_matrix_multiply/array_matrix_multiply_test.cpp"
)
target_include_directories(array_matrix_multiply_test PRIVATE "${CYTNX_ROOT}")
target_link_libraries(array_matrix_multiply_test PRIVATE cytnx_modeling GTest::gtest GTest::gtest_main)
add_test(NAME array_matrix_multiply_test COMMAND array_matrix_multiply_test)

message(STATUS "cytnx packaging gate version ${CYTNX_VERSION_STRING}")
message(STATUS "OpenBLAS via Pixi pkg-config; host /usr toolchain is not SSOT")
