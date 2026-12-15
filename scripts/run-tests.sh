#!/usr/bin/env bash
# scripts/run-tests.sh - build game va build + chay toan bo tests/test_*.cpp.
# Chay o thu muc goc repo (Git Bash tren Windows):  bash scripts/run-tests.sh
# Tra ve exit code khac 0 neu build loi hoac co test sai (CI dung exit code nay).
set -u

CXXFLAGS="-std=c++11 -Wall -Wextra -Werror -Isrc"
OUT=build
mkdir -p "$OUT"
rc=0

echo "== Build game"
g++ $CXXFLAGS src/*.cpp -o "$OUT/tetris.exe" || exit 1

# Moi test tu co main() nen link voi moi file src tru main.cpp.
# TETRIS_FAKE_PLATFORM: test lop Game dung ban phim/dong ho gia (tests/FakePlatform.h).
SRC=$(ls src/*.cpp | grep -v 'src/main.cpp')
for t in tests/test_*.cpp; do
    name=$(basename "$t" .cpp)
    echo "== $name"
    if ! g++ $CXXFLAGS -DTETRIS_FAKE_PLATFORM "$t" $SRC -o "$OUT/$name.exe"; then
        echo "BUILD LOI: $name"; rc=1; continue
    fi
    "$OUT/$name.exe" || rc=1
done

[ $rc -eq 0 ] && echo "== TAT CA DAT" || echo "== CO LOI"
exit $rc
