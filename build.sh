#!/bin/bash
# AICL build: Linux native by default; TARGET=windows for MinGW cross-compile.
set -e
cd "$(dirname "$0")"
mkdir -p dist
SRC="src/util.cpp src/lexer.cpp src/parser.cpp src/compiler.cpp src/vm.cpp src/stdlib.cpp src/ai.cpp src/main.cpp"
if [ "$TARGET" = "windows" ]; then
  CXX="${CXX:-x86_64-w64-mingw32-g++-posix}"  # posix thread model: std::thread
  command -v "$CXX" >/dev/null || { echo "missing MinGW: $CXX" >&2; exit 1; }
  x86_64-w64-mingw32-windres aicl.rc -O coff -o dist/aicl_res.o
  "$CXX" -O2 -std=c++20 -static -o dist/aicl.exe $SRC dist/aicl_res.o -lws2_32
  echo "built dist/aicl.exe"
elif [ "$TARGET" = "windows32" ]; then
  CXX="${CXX:-i686-w64-mingw32-g++-posix}"
  command -v "$CXX" >/dev/null || { echo "missing MinGW: $CXX" >&2; exit 1; }
  i686-w64-mingw32-windres aicl.rc -O coff -o dist/aicl_res32.o
  "$CXX" -O2 -std=c++20 -static -o dist/aicl32.exe $SRC dist/aicl_res32.o -lws2_32
  echo "built dist/aicl32.exe"
else
  CXX="${CXX:-g++}"
  "$CXX" -O2 -std=c++20 -pthread -o dist/aicl $SRC
  echo "built dist/aicl"
fi
