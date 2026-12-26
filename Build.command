#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
bash Test.command
mkdir -p dist
app="dist/Comet Arcade.app"
mkdir -p "$app/Contents/MacOS" "$app/Contents/Resources"
cp Comet.app/Contents/Info.plist "$app/Contents/"
cp Comet.app/Contents/Resources/Comet.icns "$app/Contents/Resources/"
xcrun clang -arch arm64 -mmacosx-version-min=11.0 -O2 -fobjc-arc -framework Cocoa main.m -o "$app/Contents/MacOS/Comet"
codesign --force --sign - "$app"
codesign --verify --strict --verbose=2 "$app"
ditto -c -k --keepParent "$app" dist/Comet-Arcade-arm64.zip
echo "Built $app and dist/Comet-Arcade-arm64.zip"
