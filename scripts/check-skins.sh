#!/usr/bin/env bash
# Mac tests (the build server runs this file by name). Compares against the original v1.5.2 renderer.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DIR="$(mktemp -d)"
WEB=
trap 'kill $WEB 2>/dev/null || true; rm -rf "$DIR"' EXIT
mkdir -p "$DIR/out"
git -C "$ROOT" show ce1b3a0:Sources/CatRenderer.swift | sed -e 's/enum CatRenderer {/enum OriginalRenderer {/' -e 's/CatHitZone/OriginalCatHitZone/g' > "$DIR/OriginalRenderer.swift"
clang++ -std=c++17 -O1 -Wall -I"$ROOT/macos/shim" -c "$ROOT/macos/Outfits.cpp" -o "$DIR/outfits.o"
SOURCES=()
for f in "$ROOT"/Sources/*.swift; do case "$(basename "$f")" in main.swift|CatPhysics.swift) ;; *) SOURCES+=("$f") ;; esac; done
# The poses are set directly, so the test uses a copy of the physics with its read-only values made writable.
sed 's/private(set) var/var/' "$ROOT/Sources/CatPhysics.swift" > "$DIR/CatPhysics.swift"
SOURCES+=("$DIR/CatPhysics.swift")
swiftc -swift-version 5 -import-objc-header "$ROOT/macos/Outfits.h" -module-cache-path "$DIR/cache" \
    -framework AppKit -framework CoreGraphics -framework QuartzCore -framework IOKit -framework CoreAudio -framework ApplicationServices \
    "${SOURCES[@]}" "$DIR/OriginalRenderer.swift" "$ROOT/tests/mac/main.swift" "$DIR/outfits.o" -lc++ -o "$DIR/check"
mkdir "$DIR/web"
python3 -u -m http.server 8764 --bind 127.0.0.1 --directory "$DIR/web" >"$DIR/out/web.log" 2>&1 & WEB=$!
sleep 2
status=0
"$DIR/check" "$DIR/out" "$ROOT" || status=$?
if [ -n "${CI:-}" ]; then bash "$ROOT/scripts/print-image.sh" "$DIR"/out/*.jpg; fi
exit $status
