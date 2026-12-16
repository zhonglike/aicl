#!/usr/bin/env bash
# Build AICL IDE (Windows x64) by cross-compiling from Linux with MinGW-w64.
# Output: <repo>/dist/AICL-IDE.exe  (static, no runtime DLL dependencies)
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
DIST_DIR="$REPO_DIR/dist"
CXX="${AICL_MINGW_CXX:-x86_64-w64-mingw32-g++}"

if ! command -v "$CXX" >/dev/null 2>&1; then
    echo "ERROR: MinGW-w64 cross compiler not found: $CXX" >&2
    echo "Install it first, e.g. on Debian/Ubuntu:" >&2
    echo "  sudo apt-get install -y g++-mingw-w64-x86-64" >&2
    echo "Or set AICL_MINGW_CXX to your MinGW g++ path." >&2
    exit 1
fi

mkdir -p "$DIST_DIR"
echo "Compiler: $($CXX --version | head -1)"
WINDRES="${AICL_WINDRES:-$(echo "$CXX" | sed 's/g++.*/windres/')}"
"$WINDRES" "$SCRIPT_DIR/aicl.rc" -O coff -o "$DIST_DIR/aicl_ide_res.o"
"$CXX" -O2 -std=c++20 -static -mwindows -municode \
    -Wall -Wextra -Wno-unused-parameter \
    "$SCRIPT_DIR/aicl_ide.cpp" "$DIST_DIR/aicl_ide_res.o" \
    -o "$DIST_DIR/AICL-IDE.exe" \
    -lcomctl32 -lgdi32 -lcomdlg32 -lshell32 -luser32 -lkernel32

echo "Built: $DIST_DIR/AICL-IDE.exe ($(stat -c%s "$DIST_DIR/AICL-IDE.exe") bytes)"
file "$DIST_DIR/AICL-IDE.exe" || true
