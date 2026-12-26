#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p Comet.app/Contents/MacOS
xcrun clang -arch arm64 -mmacosx-version-min=11.0 -O2 -fobjc-arc -framework Cocoa main.m -o Comet.app/Contents/MacOS/Comet
codesign --force --sign - Comet.app
open Comet.app
