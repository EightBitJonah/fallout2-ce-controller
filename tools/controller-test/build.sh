#!/bin/sh
# Build in Ubuntu 22.04, like upstream's CI, so the result runs on SteamOS.
# Its CMake is too old for CMakePresets.json, so the settings are passed directly.
exec podman run --rm --userns=keep-id -v "$HOME/src/fallout2-ce-controller:/src" -w /src localhost/fallout2-ce-build sh -ec '
cmake -S . -B out/build/linux-x64-release -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DFALLOUT_VENDORED=OFF
cmake --build out/build/linux-x64-release --target fallout2-ce ce-dat-tool
mkdir -p out/dist
rm -f out/dist/ce.dat
out/build/linux-x64-release/ce-dat-tool create files/ce.dat out/dist/ce.dat'
