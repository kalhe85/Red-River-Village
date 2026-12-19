#!/bin/sh
# Cần: python3 (pillow, numpy), font DejaVu, BlocksDS (wonderful toolchain ở /opt/wonderful, xem README)
set -e; cd "$(dirname "$0")"; mkdir -p build release
python3 tools/art.py; python3 tools/icon.py
WF=${WONDERFUL_TOOLCHAIN:-/opt/wonderful}; B=${BLOCKSDS:-$WF/thirdparty/blocksds/core}; export BLOCKSDS=$B WONDERFUL_TOOLCHAIN=$WF
CC=$WF/toolchain/gcc-arm-none-eabi/bin/arm-none-eabi-gcc
I="-I$B/libs/libnds/include -Ibuild -Isrc -D__NDS__ -D__BLOCKSDS__"
W="-Wall -Wno-misleading-indentation -Wno-unused -Wno-char-subscripts -Wno-parentheses"
A9="-mcpu=arm946e-s+nofp -specs=$B/sys/crts/ds_arm9.specs -DARM9"; A7="-mcpu=arm7tdmi -mthumb -specs=$B/sys/crts/ds_arm7.specs -DARM7"
$CC $A9 $I $W -marm -O2 -ffunction-sections -fdata-sections -c src/game.c -o build/9game.o
$CC $A9 $I $W -mthumb -O2 -ffunction-sections -fdata-sections -c src/ds9.c -o build/9ds9.o
$CC $A9 -c src/data9.s -o build/9data.o
$CC $A9 -Wl,--gc-sections -Wl,-Map,build/arm9.map build/9ds9.o build/9game.o build/9data.o -L$B/libs/libnds/lib -Wl,--start-group -lnds9 -lc -Wl,--end-group -o build/arm9.elf
$CC $A7 $I $W -O2 -ffunction-sections -fdata-sections -c src/ds7.c -o build/7ds7.o
$CC $A7 -Wl,--gc-sections build/7ds7.o -L$B/libs/libnds/lib -Wl,--start-group -lnds7 -lc -Wl,--end-group -o build/arm7.elf
$B/tools/ndstool/ndstool -c release/lang-ven-de.nds -7 build/arm7.elf -9 build/arm9.elf \
  -b build/icon.gif "Làng Ven Đê;Red River Village;kalhe85" >/dev/null
echo "release/lang-ven-de.nds $(wc -c < release/lang-ven-de.nds) byte"
