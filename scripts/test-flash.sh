#!/usr/bin/env bash
# Run from any directory after initializing the MicroPython submodule.
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
lfs=drivers/micropython/lib/littlefs
opts=(-O2 -Wall -I"$lfs" -DLFS2_NO_MALLOC -DLFS2_NO_ASSERT -DLFS2_NAME_MAX=63
      -DLFS2_NO_DEBUG -DLFS2_NO_WARN -DLFS2_NO_ERROR)
for module in lfs2 lfs2_util; do
    "${CC:-cc}" -std=c11 "${opts[@]}" -c "$lfs/$module.c" -o "$tmp/$module.o"
done
for board in 0 1; do
    "${CXX:-c++}" -std=c++17 "${opts[@]}" -DPICOCALC_PICO2="$board" -Isrc \
        tests/flash/volume.cpp src/platform/flash_store.cpp src/ui/language.cpp "$tmp"/*.o -o "$tmp/test"
    "$tmp/test"
    "$tmp/test" language
    "$tmp/test" foreign
    for writes in 0 1 4 17 42 100 200 300; do
        "$tmp/test" "$writes"
    done
    echo "PASS foreign volume and 8 write-failure positions"
done
