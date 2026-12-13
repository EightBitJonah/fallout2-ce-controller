#!/bin/sh
# usage: start.sh [game args]; runs the game headless in the container "fo2test"
H=$HOME/.cache/fallout2-controller
podman rm -f fo2test >/dev/null 2>&1
rm -f $H/fifo; mkfifo $H/fifo
podman run -d --name fo2test --userns=keep-id --network=none --cap-add=SYS_PTRACE -e VPAD_FIFO=/h/fifo -e SDL_AUDIODRIVER=dummy -e HOME=/tmp \
 -v $H:/h -v $HOME/src/fallout2-ce-controller/out:/out:ro -w /h/run localhost/fallout2-ce-build \
 sh -c 'Xvfb :9 -screen 0 1920x1080x24 >/dev/null 2>&1 & sleep 2; export DISPLAY=:9; openbox >/dev/null 2>&1 & sleep 3; export DISPLAY=:9; cp /out/build/linux-x64-release/fallout2-ce /out/dist/ce.dat /h/run/; LD_PRELOAD=/h/vpad.so ./fallout2-ce "$@" >/h/game.log 2>&1; echo "exit $?" >>/h/game.log' sh "$@"
