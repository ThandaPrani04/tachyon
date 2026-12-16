#!/usr/bin/env bash
# Build a preset, then run its tests.
# Usage: scripts/test.sh [preset=debug]
set -euo pipefail
cd "$(dirname "$0")/.."
PRESET=${1:-debug}
scripts/build.sh "$PRESET"
ctest --preset "$PRESET"
