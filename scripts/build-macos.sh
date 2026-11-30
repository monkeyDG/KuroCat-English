#!/usr/bin/env bash
# Builds KuroCat.app for Apple Silicon and Intel. Needs the Xcode command line tools.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
APP="$ROOT/KuroCat.app"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

rm -rf "$APP"
mkdir -p "$APP/Contents/MacOS" "$APP/Contents/Resources"
cp "$ROOT/Resources/Info.plist" "$APP/Contents/Info.plist"
cp "$ROOT/Resources/AppIcon.icns" "$APP/Contents/Resources/AppIcon.icns"

for arch in arm64 x86_64; do
    clang++ -std=c++17 -O2 -target "$arch-apple-macos11.0" -I"$ROOT/macos/shim" -c "$ROOT/macos/Outfits.cpp" -o "$TMP/outfits-$arch.o"
    swiftc -swift-version 5 -Osize -target "$arch-apple-macos11.0" -import-objc-header "$ROOT/macos/Outfits.h" \
        -framework AppKit -framework CoreGraphics -framework QuartzCore -framework IOKit -framework CoreAudio -framework ApplicationServices \
        "$ROOT"/Sources/*.swift "$TMP/outfits-$arch.o" -lc++ -o "$TMP/KuroCat-$arch"
done
lipo -create "$TMP/KuroCat-arm64" "$TMP/KuroCat-x86_64" -output "$APP/Contents/MacOS/KuroCat"
strip -x "$APP/Contents/MacOS/KuroCat"

# Not a paid Apple certificate: macOS asks the user to allow the app the first time.
codesign --force --sign - --identifier io.github.monkeydg.kurocat "$APP"
codesign --verify --strict "$APP"
lipo -info "$APP/Contents/MacOS/KuroCat"

# On the build server, also start the app and make sure it stays off the network.
if [ -n "${CI:-}" ]; then bash "$ROOT/scripts/smoke-macos.sh" "$APP"; fi
