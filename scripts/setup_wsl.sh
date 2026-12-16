#!/usr/bin/env bash
# Install everything needed to build Tachyon on Ubuntu 24.04+ (WSL2 or bare metal).
# Note: on WSL2 the CPUs are virtual, so benchmark numbers will be slower and
# noisier than the ones reported in docs/benchmarks.md (measured on bare metal).
set -euo pipefail
sudo apt-get update
sudo apt-get install -y \
    build-essential g++ clang clang-format clang-tidy \
    cmake ninja-build git pkg-config \
    libgtest-dev libbenchmark-dev liburing-dev \
    linux-tools-common
echo
g++ --version | head -1
cmake --version | head -1
echo "Done. Build with: scripts/test.sh debug"
