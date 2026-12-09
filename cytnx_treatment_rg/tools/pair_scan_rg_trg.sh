#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
orphans=0
while IFS= read -r rg; do
  trg="${rg%.rg}.trg"
  if [[ ! -f "$trg" ]]; then
    echo "ORPHAN_RG: $rg"
    orphans=$((orphans+1))
  fi
done < <(find proto -name '*.rg' | sort)
while IFS= read -r trg; do
  rg="${trg%.trg}.rg"
  if [[ ! -f "$rg" ]]; then
    echo "ORPHAN_TRG: $trg"
    orphans=$((orphans+1))
  fi
done < <(find proto -name '*.trg' | sort)
echo "pair_scan_orphans=$orphans"
exit "$orphans"
