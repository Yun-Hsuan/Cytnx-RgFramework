# Resolve OpenBLAS (+ LAPACKE) from the active Pixi env (not host /usr).
# Usage: include() from build_graph_compose; applies PRIVATE to cytnx_kernel_backend.

function(cytnx_resolve_openblas target_name)
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(CYTNX_OPENBLAS REQUIRED openblas)
  target_include_directories(${target_name} PRIVATE ${CYTNX_OPENBLAS_INCLUDE_DIRS})
  target_link_directories(${target_name} PRIVATE ${CYTNX_OPENBLAS_LIBRARY_DIRS})
  target_link_libraries(${target_name} PRIVATE ${CYTNX_OPENBLAS_LIBRARIES})
  # liblapacke ships beside OpenBLAS in the Pixi recipe; no lapacke.pc required.
  find_library(CYTNX_LAPACKE NAMES lapacke
    HINTS ${CYTNX_OPENBLAS_LIBRARY_DIRS} ENV CONDA_PREFIX
    PATH_SUFFIXES lib)
  if(CYTNX_LAPACKE)
    target_link_libraries(${target_name} PRIVATE ${CYTNX_LAPACKE})
  endif()
  target_compile_definitions(${target_name} PRIVATE CYTNX_VENDOR_OPENBLAS=1)
endfunction()
