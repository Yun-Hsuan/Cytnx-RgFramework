#!/bin/bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
OMP="$(awk -F= '/^omp_num_threads=/{print $2}' "$ROOT/out/env.txt")"
export OMP_NUM_THREADS="$OMP"

{
  echo "utc=$(date -u +%Y-%m-%dT%H:%M:%SZ)"
  echo "uname=$(uname -srm)"
  awk -F: '/^model name/{gsub(/^ /,"",$2); print "cpu_model="$2; exit}' /proc/cpuinfo
  awk '/^processor/{n=$3} END{print "logical_cpus=" n+1}' /proc/cpuinfo
  awk '/^MemTotal:/{print "mem_total_kib="$2}' /proc/meminfo
  echo "omp_num_threads=$OMP"
} >"$ROOT/out/host.txt"

run_one() {
  local subject="$1"
  local chi="$2"
  "$ROOT/calibrate.sh" "$subject" "$chi"
  local bin="$ROOT/out/${subject}_itebd"
  local out="$ROOT/out/${subject}_chi${chi}.txt"
  local code="$ROOT/out/${subject}_chi${chi}.exit"
  set +e
  "$bin" "$chi" >"$out"
  echo $? >"$code"
  set -e
}

for chi in 20 40 120 360; do
  run_one baseline "$chi"
  run_one treatment "$chi"
done
python3 "$ROOT/compare.py"
