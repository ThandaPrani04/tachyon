#!/usr/bin/env bash
# Build the release preset and run every benchmark, saving JSON to bench-results/.
# Usage: scripts/bench.sh            (all benchmarks)
#        scripts/bench.sh bench_spsc (just one)
# Pick two CPUs on different physical cores with TACHYON_CPU_A / TACHYON_CPU_B.
set -euo pipefail
cd "$(dirname "$0")/.."
scripts/build.sh release >/dev/null
BIN=build/release/bench
OUT=bench-results
mkdir -p "$OUT"
for exe in "$BIN"/bench_* "$BIN"/latency_*; do
    name=$(basename "$exe")
    [[ -x $exe && ( $# -eq 0 || " $* " == *" $name "* ) ]] || continue
    echo "== $name"
    if [[ $name == bench_* ]]; then
        "$exe" --benchmark_out="$OUT/$name.json" --benchmark_out_format=json
    else
        "$exe" 1000000 "$OUT/$name.json"
    fi
done
