#!/usr/bin/env bash
# Source guard (the build server runs this file by name): no networking, no launching other programs, no Chinese text.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
if grep -nE 'URLSession|URLRequest|NSURLConnection|NWConnection|CFSocket|Process\(\)|NSTask|NSAppleScript|osascript|WKWebView|(Data|String|NSData|NSString|NSDictionary|NSArray|NSImage|NSSound|XMLParser|InputStream)\((contentsOf|byReferencing|url):|CGDataProvider\(url|CGImageSourceCreateWithURL' "$ROOT"/Sources/*.swift "$ROOT"/macos/*.cpp; then
    echo "FAIL networking or process launching in the source"; exit 1
fi
python3 - "$ROOT" <<'PY'
import pathlib, re, sys
bad = [f'{f.name}:{i}' for f in pathlib.Path(sys.argv[1], 'Sources').glob('*.swift') for i, l in enumerate(f.read_text('utf-8').splitlines(), 1) if re.search('[⺀-鿿＀-￯]', l)]
sys.exit('FAIL Chinese text: ' + ', '.join(bad) if bad else 0)
PY
echo "PASS source guard"
