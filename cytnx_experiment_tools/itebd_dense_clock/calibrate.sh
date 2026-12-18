#!/bin/bash
# Settle the machine before one clock process. Does not start the clock.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
SUBJECT="${1:?subject}"
CHI="${2:?chi}"
OUT="$ROOT/out/cal_${SUBJECT}_chi${CHI}.txt"
LOAD_LIMIT="0.50"
WAIT_MAX_S=420
SLEEP_S=15

load1() {
  awk '{print $1}' /proc/loadavg
}

mem_available_kib() {
  awk '/^MemAvailable:/{print $2}' /proc/meminfo
}

utc="$(date -u +%Y-%m-%dT%H:%M:%SZ)"
load_before="$(load1)"
waited=0
ok=yes
while awk -v cur="$(load1)" -v lim="$LOAD_LIMIT" 'BEGIN{exit !(cur+0 >= lim+0)}'; do
  if (( waited >= WAIT_MAX_S )); then
    ok=no
    break
  fi
  sleep 2
  waited=$((waited + 2))
done
sync
sleep "$SLEEP_S"
load_after="$(load1)"
mem_kib="$(mem_available_kib)"

cat >"$OUT" <<EOF
subject=$SUBJECT
chi=$CHI
utc=$utc
load1_before=$load_before
load1_after=$load_after
waited_s=$waited
settle_sleep_s=$SLEEP_S
load_limit=$LOAD_LIMIT
mem_available_kib=$mem_kib
calibration_ok=$ok
EOF

if [[ "$ok" != yes ]]; then
  echo "calibration did not reach load1 < $LOAD_LIMIT within ${WAIT_MAX_S}s" >&2
  exit 1
fi
