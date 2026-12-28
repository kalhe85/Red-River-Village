#!/bin/sh
# Trường Mây: tạo release/truong-may.nds. Cần các công cụ như build.sh (BlocksDS ở /opt/wonderful)
set -e; cd "$(dirname "$0")"; mkdir -p build/tan release
# NOART=1: bỏ bước vẽ hình (khi dựng trong Docker không có python; hình đã vẽ sẵn bằng test-tan.sh và tools/icon.py)
[ -n "$NOART" ] || { GAME=tan python3 tools/art.py; GAME=tan python3 tools/icon.py; }
WF=${WONDERFUL_TOOLCHAIN:-/opt/wonderful}; B=${BLOCKSDS:-$WF/thirdparty/blocksds/core}; export BLOCKSDS=$B WONDERFUL_TOOLCHAIN=$WF
CC=$WF/toolchain/gcc-arm-none-eabi/bin/arm-none-eabi-gcc
I="-I$B/libs/libnds/include -Ibuild/tan -Isrc -D__NDS__ -D__BLOCKSDS__"
W="-Wall -Wno-misleading-indentation -Wno-unused -Wno-char-subscripts -Wno-parentheses"
A9="-mcpu=arm946e-s+nofp -specs=$B/sys/crts/ds_arm9.specs -DARM9"; A7="-mcpu=arm7tdmi -mthumb -specs=$B/sys/crts/ds_arm7.specs -DARM7"
$CC $A9 $I $W -marm -O2 -ffunction-sections -fdata-sections -c src/tan/game.c -o build/tan/9game.o
$CC $A9 $I $W -mthumb -O2 -ffunction-sections -fdata-sections '-DSAVE="truong-may.sav"' '-DTMP="truong-may.tmp"' -c src/ds9.c -o build/tan/9ds9.o
$CC $A9 -c src/tan/data9.s -o build/tan/9data.o
$CC $A9 -Wl,--gc-sections -Wl,-Map,build/tan/arm9.map build/tan/9ds9.o build/tan/9game.o build/tan/9data.o -L$B/libs/libnds/lib -Wl,--start-group -lnds9 -lc -Wl,--end-group -o build/tan/arm9.elf
$CC $A7 $I $W -O2 -ffunction-sections -fdata-sections -DTAN -c src/ds7.c -o build/tan/7ds7.o
$CC $A7 -Wl,--gc-sections build/tan/7ds7.o -L$B/libs/libnds/lib -Wl,--start-group -lnds7 -lc -Wl,--end-group -o build/tan/arm7.elf
$B/tools/ndstool/ndstool -c release/truong-may.nds -7 build/tan/arm7.elf -9 build/tan/arm9.elf \
  -b build/tan/icon.gif "Trường Mây;Học trò núi Tản;kalhe85" >/dev/null
echo "release/truong-may.nds $(wc -c < release/truong-may.nds) byte"
