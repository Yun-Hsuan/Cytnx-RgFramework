#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../../.." && pwd)"
if rg -n '#include\s*[<"]mkl|#include\s*[<"]cublas' \
  "$ROOT/impl/kernel_backend/vendor_dense_host" ; then
  echo "FAIL: openblas tree includes mkl/cublas"
  exit 1
fi
if rg -n '#include\s*[<"]cblas|#include\s*[<"]openblas|#include\s*[<"]lapacke' \
  "$ROOT/impl/kernel_backend/vendor_host_matrix" ; then
  echo "FAIL: mkl stub includes openblas headers"
  exit 1
fi
if rg -n '#include\s*[<"]cblas|#include\s*[<"]mkl|#include\s*[<"]openblas|#include\s*[<"]lapacke' \
  "$ROOT/impl/kernel_backend/vendor_device_matrix" ; then
  echo "FAIL: cublas stub includes openblas/mkl headers"
  exit 1
fi
echo VENDOR_ISOLATION_OK
