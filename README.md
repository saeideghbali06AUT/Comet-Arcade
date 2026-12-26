# Comet Run

A pixel-art dinosaur runner for the MacBook Pro Touch Bar, built with Objective-C and AppKit.

## Build and play

On Apple Silicon with macOS 11 or later, install Apple's Command Line Tools with `xcode-select --install` if needed. Download and extract the project, then run `bash Build.command` in the project folder. The script builds, locally signs and opens Comet.app.

Tap the Touch Bar or press Space to start, jump or retry. Press P to pause or resume. Keep the game window active for Touch Bar controls.

Run the physics tests with `cc test.c -o /tmp/comet-test && /tmp/comet-test`. Physical Touch Bar behavior has not been verified.

## Touch Bar and sky events

The track stretches to the space macOS offers beside the Control Strip. Each 40-point cycle starts at night. Dawn arrives at 7, daylight at 10, sunset at 25 and a meteor shower at 30. Meteors are scenery and cannot hurt the runner.
