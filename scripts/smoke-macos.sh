#!/usr/bin/env bash
# Checks the finished app: no networking in the binary, starts, stays running, opens no connections.
set -uo pipefail
APP="$1"
BIN="$APP/Contents/MacOS/KuroCat"
fail=0

echo "== linked libraries"
otool -L "$BIN" | sort -u
if nm -u -arch arm64 "$BIN" | grep -E 'NSURLSession|NSURLConnection|NSURLRequest|CFSocket|CFStream|CFHTTP|nw_connection|_socket$|_connect$|getaddrinfo|NSTask|posix_spawn|_system$|_popen$|NSAppleScript|WKWebView'; then
    echo "FAIL networking or process-launching symbols"; fail=1
else
    echo "PASS no networking or process-launching symbols"
fi
if strings -a "$BIN" | grep -iE 'workbuddy|version\.json|URLSession|osascript'; then echo "FAIL updater strings"; fail=1; else echo "PASS no updater strings"; fi

open -n "$APP"
sleep 8
PID="$(pgrep -f "$BIN" | head -1)"
if [ -z "$PID" ]; then echo "FAIL app did not stay running"; exit 1; fi
echo "PASS app is running (pid $PID)"
if lsof -nP -i -a -p "$PID" 2>/dev/null | tail -n +2 | grep .; then echo "FAIL network connections"; fail=1; else echo "PASS no network connections"; fi
screencapture -x /tmp/kurocat-desktop.png 2>/dev/null && sips -Z 1000 -s format jpeg /tmp/kurocat-desktop.png --out /tmp/kurocat-desktop.jpg >/dev/null 2>&1
bash "$(dirname "$0")/print-image.sh" /tmp/kurocat-desktop.jpg
sleep 12
if kill -0 "$PID" 2>/dev/null; then echo "PASS still running after 20 s"; else echo "FAIL app quit"; fail=1; fi
if lsof -nP -i -a -p "$PID" 2>/dev/null | tail -n +2 | grep .; then echo "FAIL network connections"; fail=1; else echo "PASS still no network connections"; fi
ps -o rss=,%cpu= -p "$PID"
kill "$PID" 2>/dev/null
ls ~/Library/Logs/DiagnosticReports 2>/dev/null | grep -i kurocat && fail=1
exit $fail
