#!/usr/bin/env bash
# Prints pictures into the build log as base64, so they can be looked at afterwards.
for f in "$@"; do
    [ -f "$f" ] || continue
    name="$(basename "$f")"
    base64 -i "$f" | tr -d '\n' | fold -w 4000 | sed "s/^/IMG:$name:/"
    echo
done
