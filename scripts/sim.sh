#!/usr/bin/env bash
# Builds the browser simulator to build/sim/out (docs/ui.md, Simulator).
# Usage: scripts/sim.sh          build
#        scripts/sim.sh serve    build, then serve on http://localhost:8480
set -euo pipefail

cd "$(dirname "$0")/.."
REPO=$(pwd)
B=build/sim
LVGL_REF=release/v9.5 # same as lib_deps in platformio.ini
mkdir -p "$B/gen" "$B/out"

if [[ ! -f "$B/lvgl/lvgl.h" ]]; then
  git clone --quiet --depth 1 --branch "$LVGL_REF" https://github.com/lvgl/lvgl.git "$B/lvgl"
fi

python3 scripts/sim_subjects.py lib/ui/globals.xml "$B/gen/sim_subjects.c"

emcmake cmake -S sim -B "$B/cmake" -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DLVGL_DIR="$REPO/$B/lvgl" -DSIM_GEN_DIR="$REPO/$B/gen" >"$B/cmake.log"
cmake --build "$B/cmake"

cp "$B/cmake/vescgauge.js" "$B/cmake/vescgauge.wasm" sim/index.html "$B/out/"
echo "built: $B/out/index.html"

if [[ "${1:-}" == "serve" ]]; then
  echo "serving http://localhost:8480"
  exec python3 -m http.server 8480 --bind 127.0.0.1 --directory "$B/out"
fi
