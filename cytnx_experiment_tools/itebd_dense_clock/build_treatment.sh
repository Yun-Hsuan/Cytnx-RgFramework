#!/bin/bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
TREAT="/home/cloud/workspace/Cytnx-RgFramework/cytnx_treatment_rg"
MANIFEST="$TREAT/impl/packaging/env_recipe_define/pixi.toml"
PREFIX="$TREAT/impl/packaging/env_recipe_define/.pixi/envs/default"
LIB="$TREAT/build/openblas-cpu/impl/packaging/build_graph_compose"
if [[ "${CONDA_PREFIX:-}" != "$PREFIX" ]]; then
  exec pixi run --manifest-path "$MANIFEST" -- bash "$ROOT/build_treatment.sh"
fi
c++ -O3 -std=gnu++20 -pthread \
  -isystem "$CONDA_PREFIX/include" \
  -I"$TREAT" \
  "$ROOT/treatment/itebd_tfim_main.cpp" \
  -o "$ROOT/out/treatment_itebd" \
  -Wl,-rpath,"$CONDA_PREFIX/lib" \
  -L"$CONDA_PREFIX/lib" \
  -Wl,--start-group \
  "$LIB/libcytnx_presentation.a" \
  "$LIB/libcytnx_conn_presentation_modeling.a" \
  "$LIB/libcytnx_modeling.a" \
  "$LIB/libcytnx_conn_modeling_planner.a" \
  "$LIB/libcytnx_planner.a" \
  "$LIB/libcytnx_conn_planner_memory.a" \
  "$LIB/libcytnx_conn_modeling_backend.a" \
  "$LIB/libcytnx_kernel_backend.a" \
  "$LIB/libcytnx_conn_presentation_memory.a" \
  "$LIB/libcytnx_memory_layout.a" \
  -Wl,--end-group \
  -lopenblas -llapacke -lgomp -lpthread
