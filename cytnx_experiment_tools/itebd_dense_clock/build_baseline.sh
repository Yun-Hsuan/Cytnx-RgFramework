#!/bin/bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
SNAP="/home/cloud/workspace/Cytnx-RgFramework/cytnx_baseline_snapshot"
if [[ "${CONDA_PREFIX:-}" != /home/cloud/.cache/cytnx-baseline-pixi/* ]]; then
  exec pixi run --manifest-path "$SNAP/pixi.toml" -- bash "$ROOT/build_baseline.sh"
fi
c++ -O3 -std=gnu++20 \
  -I"$SNAP/include" \
  -isystem "$CONDA_PREFIX/include" \
  "$ROOT/baseline/itebd_tfim_main.cpp" \
  -o "$ROOT/out/baseline_itebd" \
  "$SNAP/build/openblas-cpu/libcytnx.a" \
  "$SNAP/build/openblas-cpu/hptt/libhptt.a" \
  -L"$CONDA_PREFIX/lib" -Wl,-rpath,"$CONDA_PREFIX/lib" \
  -lopenblas -larpack -lgomp -lpthread
