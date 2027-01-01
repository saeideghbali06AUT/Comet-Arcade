#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -f "$tmp/runner" "$tmp/arcade" "$tmp/CometArcadeScoresTest"; rmdir "$tmp"' EXIT
cc test.c -o "$tmp/runner"
"$tmp/runner"
cc -std=c11 checks.c -lm -o "$tmp/arcade"
"$tmp/arcade"
if [[ $(uname) == Darwin ]]; then
 xcrun clang -fobjc-arc -framework Foundation defaults.m -o "$tmp/CometArcadeScoresTest"
 "$tmp/CometArcadeScoresTest" write
 "$tmp/CometArcadeScoresTest" read
fi
