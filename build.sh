#!/bin/sh
# Cần: python3 (pillow, numpy), clang, lld, llvm-objcopy, font DejaVu
set -e; cd "$(dirname "$0")"; mkdir -p build release
python3 tools/art.py
F="-ffreestanding -fno-builtin -fomit-frame-pointer -Wall -Wno-misleading-indentation -Wno-unused -Ibuild -Isrc -fno-unwind-tables -fno-asynchronous-unwind-tables"
A9="-target armv5te-none-eabi -mcpu=arm946e-s -mfloat-abi=soft -marm"; A7="-target armv4t-none-eabi -mcpu=arm7tdmi -mfloat-abi=soft -marm"
for s in game nds9 rt; do clang $A9 $F -O2 -c src/$s.c -o build/9$s.o; done
clang $A9 -c src/crt9.s -o build/9crt.o
for s in nds7 rt; do clang $A7 $F -Os -c src/$s.c -o build/7$s.o; done
clang $A7 -c src/crt7.s -o build/7crt.o
ld.lld -T src/ld9.ld -Map build/arm9.map build/9crt.o build/9nds9.o build/9game.o build/9rt.o -o build/arm9.elf
ld.lld -T src/ld7.ld build/7crt.o build/7nds7.o build/7rt.o -o build/arm7.elf
for c in 9 7; do llvm-objcopy -O binary build/arm$c.elf build/arm$c.bin; done
python3 tools/mknds.py release/lang-ven-de.nds
