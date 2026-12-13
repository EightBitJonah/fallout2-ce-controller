# Controller test rig

Runs the game off-screen in a container with a simulated controller, so controller changes can be
tested without a TV, a gamepad, or touching real saves.

Everything lives in `~/.cache/fallout2-controller` (called H below):

1. Copy this folder's files into H, with `Containerfile` in `H/image/`, then
   `podman build -t fallout2-ce-build H/image`.
2. Copy an installed game folder to `H/run`. Use a copy: tests load and may write saves.
3. `sh build.sh` builds the game into `out/` (Ubuntu 22.04, like upstream's CI).
4. In the container, compile the simulated controller:
   `gcc -shared -fPIC -o vpad.so vpad.c $(sdl2-config --cflags) -ldl`
5. `sh start.sh --dev-load-game=10` starts the game. Wait about 18 s for the save to load.
6. `sh pad.sh "a 0 32767" "sleep 0.5" "a 0 0" "press 0" "shot name"` drives it. Screenshots go to H.

Axes: 0/1 left stick, 2/3 right stick, 4 LT, 5 RT (released = -32768).
Buttons: 0 A, 1 B, 2 X, 3 Y, 4 Back, 6 Start, 7 LS, 8 RS, 9 LB, 10 RB, 11-14 D-pad up/down/left/right.

`teleport_to_enemy.py` is a gdb script that puts the player next to the nearest living critter:
`gdb -batch -p PID -ex 'set $go=1' -x teleport_to_enemy.py`

Why a window manager is in the container: without one the game never gets focus, and it hides the
cursor and ignores input.
