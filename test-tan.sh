#!/bin/sh
# Trường Mây: tự chơi thử trên PC; ảnh chụp ở build/tan/shots
set -e; cd "$(dirname "$0")"; mkdir -p build/tan/shots
GAME=tan python3 tools/art.py
gcc -g -O1 -fsanitize=address,undefined -w -Ibuild/tan -Isrc -Itests tests/tan_host.c tests/tan_data.s -o build/tan/host
./build/tan/host
