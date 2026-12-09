# Resolve OpenBLAS from the active Pixi env (not host /usr).
# Usage: include() from build_graph_compose; applies PRIVATE to cytnx_kernel_backend.

function(cytnx_resolve_openblas target_name)
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(CYTNX_OPENBLAS REQUIRED openblas)
  target_include_directories(${target_name} PRIVATE ${CYTNX_OPENBLAS_INCLUDE_DIRS})
  target_link_directories(${target_name} PRIVATE ${CYTNX_OPENBLAS_LIBRARY_DIRS})
  target_link_libraries(${target_name} PRIVATE ${CYTNX_OPENBLAS_LIBRARIES})
  target_compile_definitions(${target_name} PRIVATE CYTNX_VENDOR_OPENBLAS=1)
endfunction()
