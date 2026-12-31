#!/usr/bin/env bash
# Build the Windows installer (NSIS) and a portable zip for AICL 0.2.14.
# Prerequisites (in <repo>/dist/): AICL-IDE.exe (ide/build_ide.sh) and
# aicl.exe (core build). Examples/docs are bundled when present.
# Outputs: dist/AICL-Setup-0.2.14.exe and dist/AICL-0.2.14-portable.zip
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_DIR="$(cd "$SCRIPT_DIR/../.." && pwd)"
DIST_DIR="$REPO_DIR/dist"
VERSION="0.2.14"

missing=0
for exe in AICL-IDE.exe aicl.exe; do
    if [ ! -f "$DIST_DIR/$exe" ]; then
        echo "ERROR: missing $DIST_DIR/$exe" >&2
        missing=1
    fi
done
if [ "$missing" -ne 0 ]; then
    echo "Build the IDE first:  bash ide/build_ide.sh" >&2
    echo "And build the core aicl.exe into dist/ before packaging." >&2
    exit 1
fi

# ---------------------------------------------------------- portable zip
if ! command -v zip >/dev/null 2>&1; then
    echo "ERROR: 'zip' not found; cannot create the portable package." >&2
    echo "Install it, e.g.:  sudo apt-get install -y zip" >&2
    exit 1
fi
STAGE="$DIST_DIR/portable/AICL-$VERSION"
rm -rf "$DIST_DIR/portable"
mkdir -p "$STAGE"
cp "$DIST_DIR/AICL-IDE.exe" "$DIST_DIR/aicl.exe" "$REPO_DIR/assets/aicl.ico" "$STAGE/"
[ -d "$REPO_DIR/examples" ] && cp -r "$REPO_DIR/examples" "$STAGE/"
[ -d "$REPO_DIR/docs" ] && cp -r "$REPO_DIR/docs" "$STAGE/"
for f in README.md SPEC.md LICENSE; do
    [ -f "$REPO_DIR/$f" ] && cp "$REPO_DIR/$f" "$STAGE/"
done
cat > "$STAGE/PORTABLE-README.txt" <<'EOF'
AICL 0.2.14 portable package
===========================
Run AICL-IDE.exe to open the IDE, or use aicl.exe from a terminal:
  aicl run hello.aijs      (or hello.aicl — the two formats are identical)
  aicl check hello.aijs
  aicl pack hello.aijs -o hello.exe
Basic programming needs no API key. AI backends are configured in the IDE
(Run > Model configuration); keys are read from environment variables only.
EOF
( cd "$DIST_DIR/portable" && zip -qr "$DIST_DIR/AICL-$VERSION-portable.zip" "AICL-$VERSION" )
echo "Portable zip: $DIST_DIR/AICL-$VERSION-portable.zip ($(stat -c%s "$DIST_DIR/AICL-$VERSION-portable.zip") bytes)"

# ---------------------------------------------------------- NSIS installer
if ! command -v makensis >/dev/null 2>&1; then
    echo "ERROR: makensis (NSIS) not found; installer NOT built." >&2
    echo "The portable zip above was created successfully." >&2
    echo "Install NSIS, e.g. on Debian/Ubuntu:  sudo apt-get install -y nsis" >&2
    exit 1
fi
echo "NSIS: $(makensis -VERSION 2>/dev/null || makensis /VERSION 2>/dev/null || echo unknown)"
( cd "$SCRIPT_DIR" && makensis installer.nsi )
echo "Installer: $DIST_DIR/AICL-Setup-$VERSION.exe ($(stat -c%s "$DIST_DIR/AICL-Setup-$VERSION.exe") bytes)"
