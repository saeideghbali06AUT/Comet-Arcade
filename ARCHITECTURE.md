# Architecture

The application uses one Objective-C translation unit with static C modules. Include order in main.m supplies storage, the engine, drawing helpers, title definitions and then the views. The portable test harness substitutes a score store and drawing macros. No frameworks beyond Cocoa are required at runtime.

* Engine.h owns one bounded Session. Each Title supplies initialization, update, input and rendering. All titles share pauseGame, resumeGame, restart and cleanup because their state is entirely value-owned. Cleanup clears the active descriptor and storage. A new session reloads the persisted best from Scores.h. No game owns a view or timer.
* main.m coordinates AppKit on the main thread. A single common-mode timer targets 60 Hz during play. Monotonic intervals are capped at 100 ms after stalls and subdivided into steps of at most 8 ms. The cap favors playability over catching up after sleep. A finite sequence of icon redraws runs on menu entry and navigation.
* TouchBar.h supplies one compressible principal item. Direct NSTouch positions use locationInView for began and moved phases. Input.h maps both surfaces into game coordinates. Drag events cannot trigger toolbar actions. Launcher.h shares slot math between drawing and hit testing.
* Desktop.h clips the playfield separately from score and controls. New games draw in a 500 by 30 coordinate space with the origin at bottom left. Comet Run keeps its original physical point scale and embedded scoreboard. The preview mirrors available width with a 700-point fallback and 360-point logical minimum.
* Drawing.h caches colors and draws pixel masks. The original game.h remains the runner physics source. games/Run.h supplies the original scene and lifecycle adapter.

## Add a game

1. Add a header under games and define a constant Title with a unique defaults key, control hint, color and eight-byte bitmap. The low byte is the bottom row. Prefix static functions to avoid collisions.
2. Initialize the zeroed Session in the initializer. Use s.a for bounded entity storage, update in seconds, increment s.score on successful events and set s.mode to Lost on failure. Use s.time for animation. Keep rendering free of state changes.
3. Accept Tap and Drag with normalized coordinates and provide equivalent keyboard actions. Use Drawing.h primitives or guard Cocoa-only drawing as in Run.h.
4. Include the header and append its address in Catalog.h. The Touch Bar uses Count automatically. Expand the two-row desktop layout and preview sheet if adding an eleventh title.
5. Add deterministic boundary cases in checks.c and run Test.command. The catalog loop exercises switching, restart, pause and storage automatically.
