#!/bin/bash
# Windows: ZIG=/path/to/zig.exe bash build.sh   ->  windows/KuroCat.exe
# Mac:     bash build.sh                        ->  KuroCat.app
set -e
cd "$(dirname "$0")"
if [ "$(uname)" = Darwin ]; then exec bash scripts/build-macos.sh; fi
cd windows
"$ZIG" rc resource.rc resource.res
"$ZIG" c++ -target x86_64-windows-gnu -std=c++17 -O2 -s -municode -mwindows -DUNICODE -D_UNICODE -DNOMINMAX -D_WIN32_WINNT=0x0601 -DWINVER=0x0601 -Wno-everything src/main.cpp resource.res -o KuroCat.exe -luser32 -lgdi32 -lgdiplus -lshell32 -ladvapi32 -lwtsapi32 -lole32
