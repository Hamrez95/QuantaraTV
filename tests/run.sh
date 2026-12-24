#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
bash tests/static_checks.sh
for file in src/*.pine; do
  pine-transpiler validate "$file"
  for mode in default fixture radar fx macro; do
    if [[ "$mode" == fixture ]]; then
      node tests/smoke.cjs "$file" "$mode" | python3 tests/roundtrip.py
    else
      node tests/smoke.cjs "$file" "$mode"
    fi
  done
done
