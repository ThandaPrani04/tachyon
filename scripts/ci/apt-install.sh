#!/usr/bin/env bash
# Install apt packages on a CI runner, retrying when the package mirror has a
# hiccup. Ubuntu mirrors sometimes fail for a minute while they sync, and
# apt-get then exits with code 100 even though nothing is wrong with our code.
# Usage: scripts/ci/apt-install.sh pkg1 pkg2 ...
set -euo pipefail
for attempt in 1 2 3 4; do
    if sudo apt-get -o Acquire::Retries=3 update -q &&
        sudo apt-get -o Acquire::Retries=3 install -y -q --no-install-recommends "$@"; then
        exit 0
    fi
    echo "apt-get failed (attempt $attempt), retrying in $((attempt * 15)) s..." >&2
    sleep $((attempt * 15))
done
echo "apt-get still failing after 4 attempts" >&2
exit 1
