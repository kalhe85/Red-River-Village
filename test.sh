#!/bin/sh
# Tự chơi thử trên PC (không cần giả lập); ảnh chụp nằm ở build/shots
set -e; cd "$(dirname "$0")"; mkdir -p build/shots
python3 tools/art.py
gcc -g -O1 -fsanitize=address,undefined -w -Ibuild -Isrc -Itests tests/host.c tests/data.s -o build/host
./build/host
