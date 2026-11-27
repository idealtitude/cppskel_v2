#!/usr/bin/env bash
set -euo pipefail

# Go to the root of the project whatever is the calling directory
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
APP_NAME="app"

SRC_MD="$PROJECT_ROOT/docs/documentation.md"
OUT_MAN="$PROJECT_ROOT/docs/$APP_NAME.1"

if ! command -v pandoc &> /dev/null; then
    echo "Error : 'pandoc' is not installed." >&2
    exit 1
fi

pandoc "$SRC_MD" -s -t man -o "$OUT_MAN"
echo "Manpage generated successfully : $OUT_MAN"
