#!/usr/bin/env bash
# Format all C++ files with clang-format.
# Usage: scripts/format.sh          (rewrite files)
#        scripts/format.sh --check  (only report, exit 1 if anything is off; used by CI)
set -euo pipefail
cd "$(dirname "$0")/.."
CLANG_FORMAT=${CLANG_FORMAT:-clang-format}
mapfile -t files < <(git ls-files '*.hpp' '*.cpp')
[[ ${#files[@]} -eq 0 ]] && exit 0
if [[ ${1:-} == --check ]]; then
    "$CLANG_FORMAT" --dry-run --Werror "${files[@]}"
    echo "format OK (${#files[@]} files)"
else
    "$CLANG_FORMAT" -i "${files[@]}"
fi
