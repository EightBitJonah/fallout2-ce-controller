# Controller support: start here

Goal: make Fallout 2 Community Edition playable with a gamepad, without a mouse or keyboard.

Status (2026-12-12): repo created. **No controller code has been written or merged yet**, and nothing
has been built from this checkout.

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

## Existing work: upstream PR #879

https://github.com/fallout2-ce/fallout2-ce/pull/879 by jaca772 is open and unreviewed, and already adds
SDL2 controller support (about 2,000 lines). Read it before writing anything new.

Its description claims: stick cursor, direct walking, camera panning, target cycling and called shots,
loot snapping, one-button reload, action menu on the D-pad, touchpad, and button mapping in a
`[gamepad]` section of `fallout2.cfg`. None of this has been tested here.

Gaps its author lists:

- No on-screen keyboard (naming a character or save needs a keyboard).
- Melee auto-approach only works with enough AP to walk and also attack.
- Camera centering needs work on small maps.

Head commit when checked: `56159326`. A trial merge into `6f5831ad` conflicts in `src/main.cc` and `src/dinput.cc`.
Fetch it with: `git fetch upstream pull/879/head:refs/remotes/upstream/pr-879`

An older attempt, alexbatalov/fallout2-ce PR #515, was closed. It mixed controller support into an
original Xbox port.

## Open decision

Build on PR #879 (keeping its commits and author credit), or write our own input layer. Recommendation:
build on #879 and fill its gaps, since it covers most of the goal already.

## Rules

- Never commit game data (`.dat` files, music, saves). Only engine source belongs here.
- Keep `LICENSE.md` and the modification notice in `README.md`. The license (Sustainable Use License)
  allows free, non-commercial distribution only and requires both.
