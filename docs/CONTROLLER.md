# Controller support: start here

Goal: make Fallout 2 Community Edition playable with a gamepad, without a mouse or keyboard.

Status (2026-12-12): PR #879 is merged, with two fixes on top. It builds and passed the off-screen tests
below. **Not yet played with a real controller.**

## Why this is a source fork and not a data mod

The engine source had no gamepad code at all at the starting commit (no `SDL_GameController` or joystick
use in `src/`). Reading a controller needs engine changes, so the work lives in a copy of the engine.

## Where the code comes from

- `upstream` = https://github.com/fallout2-ce/fallout2-ce, starting commit `6f5831ad`. This is the actively
  developed fork. The original alexbatalov/fallout2-ce repo was last pushed in February 2025.
- `origin` = this private repo. GitHub cannot make a private fork of a public repo, so this is a
  standalone repo with upstream's history.
- Pushing to `upstream` is disabled in the original local checkout, to avoid accidents.
- GitHub Actions is turned off for this repo, because upstream's build and release workflows came along
  with the code.

Getting upstream changes: `git fetch upstream && git merge upstream/main`

## What this is built on: upstream PR #879

https://github.com/fallout2-ce/fallout2-ce/pull/879 by jaca772, merged with its original commits and
author (head `56159326`). Decision (2026-12-12): build on it and not write our own, since it covers most of
the goal. If upstream merges or updates it, expect to reconcile.

- `src/gamepad.cc`: controller reading, virtual cursor, sticks, buttons, target snapping.
- `src/gamepad_combat_assist.cc`: target and loot lists, called shots, melee approach.
- `[gamepad]` in `fallout2.cfg`: all settings, documented in `files/fallout2.cfg`.

An older attempt, alexbatalov/fallout2-ce PR #515, was closed. It mixed controller support into an
original Xbox port.

## Our changes on top

1. **Cursor drawn in the top-left corner** (in the merge commit, `src/dinput.cc`). After the PR was written,
   upstream began drawing the cursor between game updates, from `mouseDeviceSamplePosition()`. In fullscreen
   that returned mouse *movement*, which was then used as a *position* while the controller owned the cursor.
   It now returns the controller's cursor. Git reported no conflict for this function, so check it again
   after upstream merges.
2. **Right stick scrolled menus backwards** (`src/gamepad.cc`). Stick down is positive, but a positive wheel
   value means scroll up.

Both were confirmed by running a build without them: the fault appears, and goes away with the fix.

## Tested off-screen with a simulated controller

Rig: `tools/controller-test/README.md`.

Worked: cursor on both sticks, camera panning, A to walk, X inventory, Y character sheet, LB Skilldex, Back
Pip-Boy, B to close, stick scrolling, RS to start and end combat, LT target lock, A to attack, LT+RT+A called
shot, B to cancel it, skipping the opening movies, `walk` stick mode.

Not tested: a real controller, Steam Input, cycling between several targets, loot snapping (LT+LB), reload,
swapping hands, the hold-A action menu, barter, dialogue, the world map, touchpads, long play.

## Known gaps

- No on-screen keyboard, so naming a character or a save needs a keyboard.
- `world_left_stick=walk` (not the default): on small maps you can walk past the visible edge, out of sight.
  Seen outside the Temple of Trials. The camera stops at the map edge but the character does not.
- Melee auto-approach only works with enough AP to walk and also attack (from the PR author).

## Rules

- Never commit game data (`.dat` files, music, saves). Only engine source belongs here.
- Keep `LICENSE.md` and the modification notice in `README.md`. The license (Sustainable Use License)
  allows free, non-commercial distribution only and requires both.
