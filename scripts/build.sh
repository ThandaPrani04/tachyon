#!/usr/bin/env bash
# Configure and build one CMake preset.
# Usage: scripts/build.sh [preset=debug]
set -euo pipefail
cd "$(dirname "$0")/.."
PRESET=${1:-debug}
cmake --preset "$PRESET"
cmake --build --preset "$PRESET" -j"$(nproc)"
