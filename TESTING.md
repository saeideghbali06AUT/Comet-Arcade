# Verification

Run `bash Test.command` on Linux or macOS. The unchanged test.c exercises runner collision boundaries, slides, sky changes and a long simulated run. checks.c tests new game mechanics, scoring, difficulty, the launcher at 30 widths, toolbar actions, score reloads using a test store, pause invariants, restart and 20,000 simulated frames per title. On macOS, defaults.m also writes and reads all ten keys across two processes using a separate command-line test domain.

For memory and undefined behavior checks run the following.

```sh
cc -g -fsanitize=address,undefined checks.c -lm -o /tmp/comet-checks
/tmp/comet-checks
```

On an Apple Silicon Mac run the following to verify packaging and inspect a native offscreen render.

```sh
bash Build.command
xcrun clang -fobjc-arc -framework Cocoa RenderTest.m -o /tmp/comet-render
/tmp/comet-render
open dist/Preview.png
codesign --verify --strict --verbose=2 "dist/Comet Arcade.app"
unzip -t dist/Comet-Arcade-arm64.zip
```

## Physical acceptance checklist

- Record an existing Comet Run best. Start Arcade and check that the first card shows that value. Improve a score, quit and relaunch.
- With App Controls visible, browse both directions, launch each title, pause, resume, lose, retry and return using only the hardware. Repeat with the Control Strip hidden and visible.
- Compare vertical drags and direct hit positions with the desktop mirror. Check the runner's left and right halves, first drone and sky transitions. Verify that a drag into a toolbar button does not activate it.
- Switch apps and check that play freezes until resumed. Profile a long session and repeated title switches in Instruments. Check frame cadence, idle CPU and allocations on an M1 MacBook Pro.

Offscreen rendering and simulated input cannot establish physical touch accuracy, performance or compatibility with every Touch Bar configuration.
