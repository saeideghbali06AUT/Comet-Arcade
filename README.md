# Comet Arcade

Ten offline games in a native MacBook Pro Touch Bar item. The desktop library mirrors the same session and works on Macs without a Touch Bar. Requires Apple Silicon and macOS 11 or later.

## Build and install

Install Apple's Command Line Tools once with `xcode-select --install`. Then run the following in the source directory.

```sh
bash Build.command
mkdir -p ~/Applications
ditto "dist/Comet Arcade.app" "$HOME/Applications/Comet Arcade.app"
open "$HOME/Applications/Comet Arcade.app"
```

The script runs tests, compiles with Apple Clang, signs locally, verifies the bundle and writes `dist/Comet-Arcade-arm64.zip`. To install a downloaded ZIP instead, run the following.

```sh
mkdir -p ~/Applications
ditto -x -k ~/Downloads/Comet-Arcade-arm64.zip ~/Applications
open "$HOME/Applications/Comet Arcade.app"
```

This build is ad hoc signed and has no Apple notarization. If Gatekeeper prevents opening the download, build locally from reviewed source. Quit Comet Run before starting Arcade. Both use the same run.comet.touch preferences domain and the original best key.

## Play

Keep the window active. Select App Controls in Touch Bar settings if the strip only shows system buttons. Use the end arrows to browse, then tap a title. During play the three buttons at the right open the library, pause or resume, and restart. Tap the field to resume or retry. Switching games ends the current round.

Click a card to play or use the arrow keys and Return. The desktop strip accepts the same taps and drags as the hardware. P or Escape toggles pause, R restarts, M opens the library, A toggles launcher animation and Command-Q quits. Losing focus pauses a round.

| Game | Controls and scoring |
|---|---|
| Comet Run | Left half or Down slides for 0.65 s. Right half, Up or Space jumps. Clear rocks and drones for points. Dawn, day, sunset and meteors start at 7, 10, 25 and 30 in each 40-point cycle. |
| Neon Rally | Tap or drag vertically, or use Up and Down. Return for one point and beat the AI for three. |
| Sky Hopper | Tap or press Space to flap. Fly between ice gates and avoid both edges. |
| Pixel Serpent | Tap quarters from left to right for left, down, up, right, or use arrows. Eat fruit and avoid walls and your tail. |
| Cosmic Defense | Drag vertically or use Up and Down to move and aim. The ship fires automatically. Tap or press Space for an extra shot. Stop every wave before it reaches the left edge. |
| Brick Blast | Move vertically by touch or Up and Down. Return off center to change angle. Each brick scores one point. |
| Target Rush | Tap moving rings before the bar runs out. Three expirations end the round. |
| Mole Mayhem | Tap the occupied burrow. Three misses or expirations end the round. In both tapping games, Left and Right move a white sight and Space fires. |
| Rhythm Dash | Tap or press Space just before a spike. The flashing line marks the visual beat. |
| Pixel Quest | Tap or press Space to jump gaps and crabs. Score once on landing on each new island. |

See [architecture and game development](ARCHITECTURE.md) and [testing](TESTING.md). The older ZIPs in the repository contain legacy Comet Run builds.
