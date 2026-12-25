#!/bin/sh
# Compiles the C++ game to WebAssembly. Needs: pip install ziglang pillow
set -e
cd "$(dirname "$0")/.."
python3 -m ziglang c++ -target wasm32-wasi -std=c++17 -O2 -fno-exceptions -mexec-model=reactor \
  -Iweb/shim -Isrc web/web_main.cpp src/Game.cpp src/Player.cpp src/Enemy.cpp src/Boss.cpp \
  src/Level.cpp src/ParallaxBG.cpp src/UI.cpp -Wl,--strip-all -o web/public/game.wasm
python3 web/pack_assets.py
