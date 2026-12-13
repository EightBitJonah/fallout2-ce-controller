#!/bin/sh
# usage: pad.sh "b 0 1" "sleep 0.1" "b 0 0" "shot name" ...
H=$HOME/.cache/fallout2-controller
for c in "$@"; do case "$c" in
 sleep*) $c;;
 press*) set -- $c; echo "b $2 1" >$H/fifo; sleep 0.12; echo "b $2 0" >$H/fifo; sleep 0.25;;
 shot*) podman exec fo2test sh -c "DISPLAY=:9 import -window root /h/${c#shot }.png";;
 x*) podman exec fo2test sh -c "DISPLAY=:9 xdotool ${c#x }";;
 *) echo "$c" >$H/fifo;; esac; done
